@echo off
setlocal EnableDelayedExpansion

echo.
echo ==============================================================
echo   DC Nitro Gift Link Generator - Windows Build Script
echo ==============================================================
echo.

:try_build
:: 1. Try CMake if available
where cmake >nul 2>nul
if %errorlevel% equ 0 (
    echo [*] CMake found. Trying CMake build...
    if not exist build_win mkdir build_win
    pushd build_win
    cmake .. -DCMAKE_BUILD_TYPE=Release
    if !errorlevel! equ 0 (
        cmake --build . --config Release
        if !errorlevel! equ 0 (
            popd
            echo.
            echo [+] Build succeeded! Output is inside build_win\
            goto :success
        )
    )
    popd
    rmdir /s /q build_win 2>nul
    echo [!] CMake could not find a working C++ compiler. Trying direct compilers...
)

:: 2. Try MinGW g++ directly
where g++ >nul 2>nul
if %errorlevel% equ 0 (
    echo [*] Found g++. Compiling standalone nitro_checker.exe...
    g++ -std=c++17 -O3 -D_WIN32_WINNT=0x0601 -DNOMINMAX -static -static-libgcc -static-libstdc++ src\main.cpp -o nitro_checker.exe
    if !errorlevel! equ 0 goto :success
)

:: 3. Try Clang++
where clang++ >nul 2>nul
if %errorlevel% equ 0 (
    echo [*] Found clang++. Compiling nitro_checker.exe...
    clang++ -std=c++17 -O3 -D_WIN32_WINNT=0x0601 -DNOMINMAX src\main.cpp -o nitro_checker.exe
    if !errorlevel! equ 0 goto :success
)

:: 4. Try MSVC cl.exe
where cl >nul 2>nul
if %errorlevel% equ 0 (
    echo [*] Found MSVC cl.exe. Compiling nitro_checker.exe...
    cl /std:c++17 /O2 /EHsc /D_WIN32_WINNT=0x0601 /DNOMINMAX src\main.cpp /Fe:nitro_checker.exe
    if !errorlevel! equ 0 goto :success
)

:: 5. No compiler found
echo.
echo [ERROR] No C++ compiler found on this Windows PC!
echo         (Checked: cmake, g++, clang++, cl)
echo.

where winget >nul 2>nul
if %errorlevel% equ 0 (
    set /p INSTALL_GCC="Do you want to install MinGW-w64 (g++) automatically via winget? [Y/N]: "
    if /I "!INSTALL_GCC!"=="Y" (
        echo.
        echo [*] Installing WinLibs MinGW-w64...
        winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT --accept-source-agreements --accept-package-agreements
        echo.
        echo [!] Installation finished. Please CLOSE and RE-OPEN this terminal
        echo     (so PATH updates), then run build_windows.bat again.
        pause
        exit /b 0
    )
)

echo.
echo To build on Windows, either:
echo   1. Install MinGW-w64 (https://winlibs.com/) or Visual Studio Build Tools
echo   2. Or ask for the pre-compiled standalone nitro_checker.exe
echo.
pause
exit /b 1

:success
echo.
echo [+] Done! You can now run nitro_checker.exe
echo.
pause
endlocal
