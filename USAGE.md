# DC Nitro Gift Link Generator — Kullanım Kılavuzu

Linux ve Windows terminalinde çalışan, harici bağımlılığı olmayan, **API kontrolü yapmadan** Discord Nitro gift link standartlarına uygun link üreten C++17 aracıdır.

---

## 1. Hızlı Başlangıç

### Windows (`nitro_checker.exe`)
Hazır `.exe` dosyası [build_win/nitro_checker.exe](build_win/nitro_checker.exe) içindedir (ek kütüphane gerektirmez).

1. **Çift Tıklama (İnteraktif Mod — En Kolay):**
   - `nitro_checker.exe` dosyasına çift tıklayın.
   - Sırasıyla adet (`100`), kod uzunluğu (`16` veya `24`), domain (`gift` veya `com`) ve dosya adını (`gift.txt`) girip `Enter` tuşuna basın (varsayılanlar için boş bırakıp `Enter`'a basabilirsiniz).
   - Çıktı dosyası `.exe` ile aynı klasörde oluşturulur (Not: çift tıklamada işlem bitince pencere hızlı kapanabileceği için sonuçları görmek adına CMD/PowerShell önerilir).

2. **CMD veya PowerShell Üzerinden (Önerilen):**
   - `nitro_checker.exe` dosyasının bulunduğu klasöre girin.
   - Adres çubuğuna `cmd` veya `powershell` yazıp `Enter`'a basın (veya `Shift + Sağ Tık` → *PowerShell / Terminal penceresini burada aç*).
   - Komutu çalıştırın:
     ```powershell
     .\nitro_checker.exe -n 100
     ```
     *(CMD kullanıyorsanız doğrudan `nitro_checker.exe -n 100` da yazabilirsiniz.)*

### Linux (`nitro_checker`)
```bash
./build/nitro_checker          # İnteraktif mod
./build/nitro_checker -n 100   # 100 link üret ve gift.txt'ye yaz
```

---

## 2. Parametreler (CLI Seçenekleri)

| Parametre | Açıklama | Varsayılan |
|-----------|----------|------------|
| `-n`, `--count <N>` | Üretilecek link sayısı (`-g`, `--generate` ile aynı) | `100` |
| `-l`, `--length <N>` | Kod uzunluğu (`16` = standart, `24` = promo, aralık: `16–24`) | `16` |
| `-d`, `--domain <tip>` | `gift` (`https://discord.gift/`) veya `com` (`https://discord.com/gifts/`) | `gift` |
| `-o`, `--output <dosya>` | Çıktı `.txt` dosya yolu | `gift.txt` |
| `-u`, `--unique` | Üretilen kodların tekrarsız olmasını garanti eder | Kapalı |
| `-v`, `--validate <txt>` | Mevcut `.txt` dosyasını **offline** olarak Discord link standardına göre kontrol eder | — |
| `-h`, `--help` | Yardım menüsünü gösterir | — |

> **Kısayol:** Bayrak yazmadan doğrudan sayı da verebilirsiniz: `./nitro_checker 500` → `gift.txt` içine 500 link yazar.

---

## 3. Kullanım Örnekleri

```bash
# Standart 16 karakterli 100 link üret (gift.txt)
./nitro_checker -n 100

# 24 karakterli promo formatında, benzersiz 5.000 link üret
./nitro_checker -n 5000 -l 24 -u -o promo_links.txt

# discord.com/gifts/ formatıyla 1.000.000 link üret
./nitro_checker -n 1000000 -d com -o million.txt

# Bir txt dosyasındaki linklerin formatını offline doğrula (ağ isteği atmaz)
./nitro_checker --validate gift.txt
```

Windows PowerShell / CMD'de `./nitro_checker` yerine `nitro_checker.exe` yazmanız yeterlidir.

---

## 4. Üretilen Link Standardı ve Önemli Notlar

- **Karakter Seti:** Base62 (`a-z`, `A-Z`, `0-9` — 62 karakter)
- **URL Formatı:** `https://discord.gift/<16-24 karakter>` veya `https://discord.com/gifts/<16-24 karakter>`
- **Bellek Koruması (`-u`):** RAM taşmasını önlemek için `5.000.000` üzeri adetlerde `--unique` otomatik devre dışı bırakılır. (İnteraktif modda `500.000` ve altı için benzersizlik varsayılan olarak açıktır.)
- **Offline Doğrulama (`--validate`):** Discord API'sine bağlanmaz; yalnızca satırların Discord gift link formatına (`http/https`, geçerli domain ve 16–24 Base62 kod) uyup uymadığını kontrol eder. Format hatası yoksa çıkış kodu `0`, varsa `2` döner.

---

## 5. Derleme (Build)

- **Linux:**
  ```bash
  mkdir -p build && cd build
  cmake .. -DCMAKE_BUILD_TYPE=Release && make -j4
  ```
- **Linux'tan Windows'a (Cross-Compile):**
  ```bash
  mkdir -p build_win && cd build_win
  cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/mingw-w64-x86_64.cmake -DCMAKE_BUILD_TYPE=Release && make -j4
  ```
- **Doğrudan Windows Üzerinde:** `build_windows.bat` dosyasını çalıştırın (derleyici yoksa `winget` üzerinden MinGW-w64 kurulumu önerir).
