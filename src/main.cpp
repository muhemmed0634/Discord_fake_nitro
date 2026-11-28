/*
 * ╔══════════════════════════════════════════════════════════════╗
 * ║        DC NITRO GIFT LINK GENERATOR  v3.0.0                 ║
 * ║    Standard Discord Gift Format  •  No API Check  •  C++17   ║
 * ║              Cross-Platform (Linux & Windows)                ║
 * ╚══════════════════════════════════════════════════════════════╝
 *
 *  Generates Discord Nitro gift links conforming to the official
 *  Discord Nitro gift link standard:
 *    - Prefix : https://discord.gift/  (or https://discord.com/gifts/)
 *    - Code   : 16 chars (Standard) or 24 chars (Promo), Base62 [A-Za-z0-9]
 *
 *  Pure local C++17 generator — zero external dependencies, no network/API checks.
 */

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <regex>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

#ifdef _WIN32
#   include <windows.h>
#   ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#       define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#   endif
#else
#   include <sys/ioctl.h>
#   include <unistd.h>
#endif

namespace fs = std::filesystem;

// ───────────────────────── ANSI / Color helpers ─────────────────────────

namespace Color {

#ifdef _WIN32
    static bool s_enabled = false;
    inline void init() {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            if (SetConsoleMode(h, mode)) s_enabled = true;
        }
        SetConsoleOutputCP(CP_UTF8);
    }
    inline bool enabled() { return s_enabled; }
#else
    inline void init() {}
    inline bool enabled() { return isatty(STDOUT_FILENO) != 0; }
#endif

    inline std::string esc(const char* code) {
        return enabled() ? std::string(code) : std::string();
    }

    inline std::string reset()   { return esc("\033[0m");  }
    inline std::string bold()    { return esc("\033[1m");  }
    inline std::string dim()     { return esc("\033[2m");  }
    inline std::string red()     { return esc("\033[91m"); }
    inline std::string green()   { return esc("\033[92m"); }
    inline std::string yellow()  { return esc("\033[93m"); }
    inline std::string cyan()    { return esc("\033[96m"); }
    inline std::string magenta() { return esc("\033[95m"); }
    inline std::string white()   { return esc("\033[97m"); }
}

// ───────────────────────── Terminal width ─────────────────────────

static int terminal_width() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
        return std::max(40, csbi.srWindow.Right - csbi.srWindow.Left + 1);
    return 80;
#else
    struct winsize w{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0)
        return w.ws_col;
    return 80;
#endif
}

// ───────────────────────── Banner ─────────────────────────

static void print_banner() {
    int tw = terminal_width();
    std::string line(std::min(tw - 4, 62), '=');

    std::cout << "\n"
              << Color::cyan() << Color::bold()
              << "  " << line << "\n"
              << "    DC NITRO GIFT LINK GENERATOR  v3.0.0\n"
              << "    Discord Gift Link Standard  |  Pure C++17\n"
              << "    Cross-Platform (Linux & Windows)  |  No API Check\n"
              << "  " << line << "\n"
              << Color::reset() << "\n";
}

// ─────────────────── Formatting helpers ────────────────────

static std::string format_number(uint64_t n) {
    std::string s = std::to_string(n);
    int insert_pos = static_cast<int>(s.length()) - 3;
    while (insert_pos > 0) {
        s.insert(insert_pos, ",");
        insert_pos -= 3;
    }
    return s;
}

static std::string format_size(uint64_t bytes) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2);
    if (bytes >= 1024ULL * 1024ULL * 1024ULL)
        os << (bytes / (1024.0 * 1024.0 * 1024.0)) << " GB";
    else if (bytes >= 1024ULL * 1024ULL)
        os << (bytes / (1024.0 * 1024.0)) << " MB";
    else if (bytes >= 1024ULL)
        os << (bytes / 1024.0) << " KB";
    else
        os << bytes << " B";
    return os.str();
}

// ─────────────────── Discord Standard Generator ────────────────────

/*
 *  Discord Nitro Gift Link Standards:
 *    - Standard URL prefix : https://discord.gift/
 *    - Alternate URL prefix: https://discord.com/gifts/
 *    - Alphabet            : Base62 [a-zA-Z0-9] (62 characters)
 *    - Code lengths        : 16 chars (Standard Nitro Gift)
 *                            24 chars (Promotional Nitro Gift)
 *                            Valid range: 16..24 characters
 */
static std::mt19937_64 make_seeded_rng() {
    std::random_device rd;
    std::array<uint32_t, 8> seed_data{};
    for (auto& v : seed_data)
        v = rd();
    std::seed_seq seq(seed_data.begin(), seed_data.end());
    return std::mt19937_64(seq);
}

static void generate_links_to_file(uint64_t count,
                                   int code_len,
                                   const std::string& prefix,
                                   const std::string& output_path,
                                   bool ensure_unique)
{
    static constexpr char kCharset[] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    static constexpr int kCharsetLen = sizeof(kCharset) - 1; // 62

    // Avoid excessive RAM usage if user asks for millions of unique codes
    if (ensure_unique && count > 5'000'000ULL) {
        std::cout << Color::yellow() << "  [!] " << Color::reset()
                  << "Unique tracking disabled for >5,000,000 links to preserve RAM.\n";
        ensure_unique = false;
    }

    std::ofstream out(output_path, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        std::cerr << Color::red() << Color::bold()
                  << "  [ERROR] " << Color::reset()
                  << "Cannot open output file: " << output_path << "\n\n";
        return;
    }

    // Large stream buffer (4 MB) for maximum write throughput
    std::vector<char> file_buf(4 * 1024 * 1024);
    out.rdbuf()->pubsetbuf(file_buf.data(), static_cast<std::streamsize>(file_buf.size()));

    std::cout << Color::cyan() << "  [*] " << Color::reset()
              << "Target file  : " << Color::bold() << output_path << Color::reset() << "\n"
              << Color::cyan() << "  [*] " << Color::reset()
              << "Link format  : " << Color::dim() << prefix << std::string(code_len, 'X')
              << " (" << code_len << " chars, Base62)" << Color::reset() << "\n"
              << Color::cyan() << "  [*] " << Color::reset()
              << "Total links  : " << Color::bold() << format_number(count) << Color::reset() << "\n\n";

    std::mt19937_64 rng = make_seeded_rng();
    std::uniform_int_distribution<int> dist(0, kCharsetLen - 1);

    std::unordered_set<std::string> seen;
    if (ensure_unique)
        seen.reserve(static_cast<size_t>(count));

    const uint64_t batch_size = 50'000ULL;
    const size_t line_len = prefix.size() + static_cast<size_t>(code_len) + 1;

    std::string chunk;
    chunk.reserve(static_cast<size_t>(std::min(count, batch_size)) * line_len);

    std::vector<std::string> preview_links;
    preview_links.reserve(5);

    auto start = std::chrono::steady_clock::now();
    auto last_ui = start;
    uint64_t written = 0;

    std::string code(static_cast<size_t>(code_len), 'a');

    while (written < count) {
        uint64_t current_batch = std::min(batch_size, count - written);
        chunk.clear();

        for (uint64_t i = 0; i < current_batch; ++i) {
            do {
                for (int j = 0; j < code_len; ++j)
                    code[static_cast<size_t>(j)] = kCharset[dist(rng)];
            } while (ensure_unique && !seen.insert(code).second);

            chunk.append(prefix);
            chunk.append(code);
            chunk.push_back('\n');

            if (preview_links.size() < 5)
                preview_links.push_back(prefix + code);
        }

        out.write(chunk.data(), static_cast<std::streamsize>(chunk.size()));
        if (!out) {
            std::cerr << "\n" << Color::red() << Color::bold()
                      << "  [ERROR] " << Color::reset()
                      << "Disk write error while writing to: " << output_path << "\n\n";
            return;
        }

        written += current_batch;

        auto now = std::chrono::steady_clock::now();
        double since_ui = std::chrono::duration<double>(now - last_ui).count();
        if (since_ui >= 0.08 || written == count) {
            last_ui = now;
            double elapsed = std::chrono::duration<double>(now - start).count();
            double ratio = count > 0 ? static_cast<double>(written) / static_cast<double>(count) : 1.0;
            int pct = static_cast<int>(ratio * 100.0);

            int tw = terminal_width();
            int bar_w = std::clamp(tw - 58, 12, 32);
            int filled = static_cast<int>(bar_w * ratio);

            std::ostringstream os;
            os << "\r  [";
            for (int b = 0; b < bar_w; ++b)
                os << (b < filled ? (Color::green() + "#") : (Color::dim() + "-"));
            os << Color::reset() << "] "
               << Color::bold() << std::setw(3) << pct << "%" << Color::reset()
               << "  " << format_number(written) << "/" << format_number(count);

            if (elapsed > 0.15 && written > 0) {
                double speed = static_cast<double>(written) / elapsed;
                os << Color::dim() << "  |  " << format_number(static_cast<uint64_t>(speed))
                   << " link/s" << Color::reset();
            }
            os << "    ";
            std::cout << os.str() << std::flush;
        }
    }

    out.flush();
    out.close();

    auto end = std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(end - start).count();

    uint64_t bytes = 0;
    std::error_code ec;
    bytes = fs::file_size(output_path, ec);

    std::cout << "\n\n"
              << Color::green() << Color::bold()
              << "  [+] Completed!" << Color::reset() << "\n"
              << "      Generated : " << Color::bold() << format_number(written) << Color::reset() << " link(s)\n"
              << "      File      : " << Color::bold() << output_path << Color::reset() << "\n"
              << "      Size      : " << format_size(bytes) << "\n"
              << "      Time      : " << std::fixed << std::setprecision(3) << elapsed << " s\n\n";

    if (!preview_links.empty()) {
        std::cout << Color::dim() << "  Preview (first " << preview_links.size() << " links):\n";
        for (const auto& link : preview_links)
            std::cout << "      " << link << "\n";
        std::cout << Color::reset() << "\n";
    }
}

// ─────────────────── Offline Format Standard Validator ────────────────────

/*
 *  Checks locally (NO network / NO API requests) whether lines in a .txt
 *  file follow official Discord Nitro gift link standards:
 *    - https://discord.gift/<16-24 Base62>
 *    - https://discord.com/gifts/<16-24 Base62>
 *    - https://discordapp.com/gifts/<16-24 Base62>
 */
static int validate_format_file(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        std::cerr << Color::red() << Color::bold()
                  << "  [ERROR] " << Color::reset()
                  << "Cannot open file: " << path << "\n\n";
        return 1;
    }

    static const std::regex strict_re(
        R"(^https?://(?:discord\.gift|(?:discord|discordapp)\.com/gifts)/([A-Za-z0-9]{16,24})$)",
        std::regex::optimize
    );

    uint64_t total_lines = 0;
    uint64_t standard_ok = 0;
    uint64_t non_standard = 0;
    std::string line;

    while (std::getline(in, line)) {
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        if (line.empty()) continue;
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        ++total_lines;

        std::smatch m;
        if (std::regex_match(line, m, strict_re)) {
            ++standard_ok;
        } else {
            ++non_standard;
            if (non_standard <= 10) {
                std::cout << "  " << Color::red() << "[BAD FORMAT] " << Color::reset()
                          << line << "\n";
            }
        }
    }

    std::cout << "\n"
              << Color::cyan() << Color::bold() << "  Offline Format Validation (No API Check)\n"
              << Color::reset()
              << "  ----------------------------------------\n"
              << "  File         : " << path << "\n"
              << "  Non-empty    : " << format_number(total_lines) << "\n"
              << "  Standard OK  : " << Color::green() << format_number(standard_ok) << Color::reset() << "\n"
              << "  Invalid Fmt  : " << Color::red() << format_number(non_standard) << Color::reset() << "\n\n";

    return non_standard == 0 ? 0 : 2;
}

// ───────────────────────── Usage ─────────────────────────

static void usage(const char* prog) {
    std::cout << Color::bold() << "  Usage:\n" << Color::reset()
              << "    " << prog << "                          Interactive generator mode\n"
              << "    " << prog << " -n <count> [options]     Generate Discord Nitro gift links\n"
              << "    " << prog << " --validate <file.txt>    Validate link format locally (offline)\n\n"
              << "  Options:\n"
              << "    -n, --count <N>       Number of links to generate (default: 100)\n"
              << "    -g, --generate <N>    Alias for --count\n"
              << "    -l, --length <N>      Code length: 16 (standard) to 24 (promo), default: 16\n"
              << "    -d, --domain <type>   'gift' -> https://discord.gift/ (default)\n"
              << "                          'com'  -> https://discord.com/gifts/\n"
              << "    -o, --output <file>   Output .txt file path (default: gift.txt)\n"
              << "    -u, --unique          Guarantee unique codes in output\n"
              << "    -v, --validate <txt>  Check file against Discord gift link format (no API check)\n"
              << "    -h, --help            Show this help\n\n"
              << "  Examples:\n"
              << Color::dim()
              << "    # Generate 100 standard Nitro gift links into gift.txt\n" << Color::reset()
              << "    " << prog << " -n 100\n\n"
              << Color::dim()
              << "    # Generate 1,000,000 links (24-char promo standard) into links.txt\n" << Color::reset()
              << "    " << prog << " -n 1000000 -l 24 -o links.txt\n\n"
              << Color::dim()
              << "    # Validate link formats in an existing txt file (offline)\n" << Color::reset()
              << "    " << prog << " --validate links.txt\n\n";
}

// ───────────────────────── Interactive mode ─────────────────────────

static int run_interactive() {
    uint64_t count = 100;
    int code_len = 16;
    std::string output_path = "gift.txt";
    std::string domain_choice = "gift";

    std::cout << Color::magenta() << Color::bold()
              << "  [Interactive Generator Mode — No API Check]\n" << Color::reset() << "\n";

    std::cout << "  How many links to generate? [100]: ";
    std::string line;
    if (std::getline(std::cin, line) && !line.empty()) {
        try {
            unsigned long long val = std::stoull(line);
            if (val > 0) count = val;
        } catch (...) {
            std::cout << Color::yellow() << "  Invalid number, using default 100.\n" << Color::reset();
        }
    }

    std::cout << "  Code length (16 = standard, 24 = promo) [16]: ";
    if (std::getline(std::cin, line) && !line.empty()) {
        try {
            code_len = std::clamp(std::stoi(line), 16, 24);
        } catch (...) {
            code_len = 16;
        }
    }

    std::cout << "  Domain ('gift' = discord.gift, 'com' = discord.com/gifts) [gift]: ";
    if (std::getline(std::cin, line) && !line.empty()) {
        if (line == "com" || line == "discord.com")
            domain_choice = "com";
    }

    std::cout << "  Output filename [gift.txt]: ";
    if (std::getline(std::cin, line) && !line.empty()) {
        output_path = line;
    }

    std::cout << "\n";
    std::string prefix = (domain_choice == "com")
                             ? "https://discord.com/gifts/"
                             : "https://discord.gift/";

    generate_links_to_file(count, code_len, prefix, output_path, count <= 500'000ULL);
    return 0;
}

// ───────────────────────── Main ─────────────────────────

int main(int argc, char* argv[]) {
    Color::init();
    print_banner();

    if (argc < 2) {
        return run_interactive();
    }

    uint64_t count = 100;
    bool has_count = false;
    int code_len = 16;
    std::string output_path = "gift.txt";
    std::string prefix = "https://discord.gift/";
    bool ensure_unique = false;
    std::string validate_file;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            usage(argv[0]);
            return 0;
        } else if ((arg == "-n" || arg == "--count" || arg == "-g" || arg == "--generate") && i + 1 < argc) {
            try {
                count = std::max<uint64_t>(1, std::stoull(argv[++i]));
                has_count = true;
            } catch (...) {
                std::cerr << Color::red() << "  [ERROR] Invalid count value.\n\n" << Color::reset();
                return 1;
            }
        } else if ((arg == "-l" || arg == "--length") && i + 1 < argc) {
            code_len = std::clamp(std::atoi(argv[++i]), 16, 24);
        } else if ((arg == "-o" || arg == "--output") && i + 1 < argc) {
            output_path = argv[++i];
        } else if ((arg == "-d" || arg == "--domain") && i + 1 < argc) {
            std::string d = argv[++i];
            if (d == "com" || d == "discord.com")
                prefix = "https://discord.com/gifts/";
            else
                prefix = "https://discord.gift/";
        } else if (arg == "-u" || arg == "--unique") {
            ensure_unique = true;
        } else if ((arg == "-v" || arg == "--validate") && i + 1 < argc) {
            validate_file = argv[++i];
        } else if (arg[0] != '-' && !has_count && validate_file.empty()) {
            // If user passes a numeric positional argument: ./nitro_checker 1000
            bool all_digits = std::all_of(arg.begin(), arg.end(), [](unsigned char c) {
                return std::isdigit(c) != 0;
            });
            if (all_digits) {
                count = std::max<uint64_t>(1, std::stoull(arg));
                has_count = true;
            } else {
                // Assume output path if it ends with .txt or custom name
                output_path = arg;
            }
        } else {
            std::cerr << Color::red() << "  [ERROR] Unknown or incomplete argument: " << arg << "\n\n" << Color::reset();
            usage(argv[0]);
            return 1;
        }
    }

    if (!validate_file.empty()) {
        return validate_format_file(validate_file);
    }

    generate_links_to_file(count, code_len, prefix, output_path, ensure_unique);
    return 0;
}
