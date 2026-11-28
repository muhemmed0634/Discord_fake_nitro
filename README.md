# DC Nitro Gift Link Generator (C++17)

**Linux ve Windows** terminallerinde çalışan, harici bağımlılığı olmayan ve **API/ağ kontrolü yapmadan** Discord Nitro gift link standartlarına uygun link üreten C++17 aracıdır.

## Özellikler

- **Saf C++17:** Harici kütüphane (`libcurl`, Python vb.) gerektirmez.
- **Discord Nitro Gift Link Standardı:**
  - Ön ek: `https://discord.gift/` veya `https://discord.com/gifts/`
  - Karakter seti: Base62 (`a-z`, `A-Z`, `0-9`)
  - Uzunluk: `16` karakter (Standart Nitro Gift) veya `24` karakter (Promosyon Gift), `16–24` arası ayarlanabilir.
- **Yüksek Hızlı Tamponlu Yazım:** 4 MB dosya tamponu ve toplu üretim ile anlık ilerleme çubuğu (`link/sn`, dosya boyutu).
- **Offline Format Doğrulama (`--validate`):** Mevcut `.txt` dosyasındaki satırların Discord gift link standardına uyup uymadığını ağ isteği atmadan kontrol eder.
- **İnteraktif Mod:** Parametre vermeden çalıştırıldığında soruları sorarak kolayca üretim yapar.
- **Çapraz Platform:** Linux ve Windows üzerinde sorunsuz derlenir ve çalışır.

## Derleme (Build)

### Linux
```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
```

### Linux'tan Windows'a (Cross-Compile)
```bash
mkdir -p build_win && cd build_win
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/mingw-w64-x86_64.cmake -DCMAKE_BUILD_TYPE=Release
make -j4
```

### Windows (MSVC / MinGW)
Doğrudan `build_windows.bat` dosyasını çalıştırabilir veya CMake ile derleyebilirsiniz:
```powershell
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

Veya CMake olmadan doğrudan `g++` ile:
```bash
g++ -std=c++17 -O3 src/main.cpp -o nitro_checker
```

## Kullanım

Detaylı kullanım rehberi için [USAGE.md](USAGE.md) dosyasına göz atabilirsiniz.

```bash
# İnteraktif mod
./nitro_checker

# gift.txt içine 100 adet standart (16 karakter) link üret
./nitro_checker -n 100

# 1.000.000 adet 24 karakterli promo link üret
./nitro_checker -n 1000000 -l 24 -o links.txt

# discord.com/gifts/ formatıyla ve tekrarsız olarak 5.000 link üret
./nitro_checker -n 5000 -d com -u -o promo_links.txt

# Offline format doğrulama (API kontrolü yapmaz)
./nitro_checker --validate gift.txt
```

### Seçenekler

| Parametre | Açıklama | Varsayılan |
|-----------|----------|------------|
| `-n, --count <N>` | Üretilecek link sayısı | `100` |
| `-g, --generate <N>` | `--count` için alternatif | `100` |
| `-l, --length <N>` | Kod uzunluğu (`16`–`24`) | `16` |
| `-d, --domain <tip>` | `gift` (`discord.gift/`) veya `com` (`discord.com/gifts/`) | `gift` |
| `-o, --output <dosya>` | Çıktı `.txt` dosya yolu | `gift.txt` |
| `-u, --unique` | Üretilen kodların benzersiz olmasını sağlar | Kapalı |
| `-v, --validate <txt>` | Offline format standardı kontrolü (API isteği atmaz) | — |
| `-h, --help` | Yardım menüsünü gösterir | — |
