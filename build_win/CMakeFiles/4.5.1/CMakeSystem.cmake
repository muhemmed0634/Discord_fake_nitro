set(CMAKE_HOST_SYSTEM "Linux-7.3.6-1-cachyos")
set(CMAKE_HOST_SYSTEM_NAME "Linux")
set(CMAKE_HOST_SYSTEM_VERSION "7.3.6-1-cachyos")
set(CMAKE_HOST_SYSTEM_PROCESSOR "x86_64")

set(_CMAKE_INPUT_TOOLCHAIN_FILE [==[../cmake/mingw-w64-x86_64.cmake]==])
set(_CMAKE_SYSTEM_TOOLCHAIN_FILE "/home/cachy/Documents/dc_nitro_checker/cmake/mingw-w64-x86_64.cmake")
include("${_CMAKE_SYSTEM_TOOLCHAIN_FILE}")

set(CMAKE_SYSTEM "Windows")
set(CMAKE_SYSTEM_NAME "Windows")
set(CMAKE_SYSTEM_VERSION "")
set(CMAKE_SYSTEM_PROCESSOR "x86_64")

set(CMAKE_CROSSCOMPILING "TRUE")

set(CMAKE_SYSTEM_LOADED 1)
