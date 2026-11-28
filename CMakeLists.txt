cmake_minimum_required(VERSION 3.14)
project(dc_nitro_checker VERSION 3.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- Source ---
add_executable(nitro_checker src/main.cpp)

target_include_directories(nitro_checker PRIVATE ${CMAKE_SOURCE_DIR}/include)

# --- Platform specifics ---
if(WIN32)
    target_compile_definitions(nitro_checker PRIVATE _WIN32_WINNT=0x0601 NOMINMAX)
endif()

if(MINGW)
    target_link_options(nitro_checker PRIVATE -static -static-libgcc -static-libstdc++)
endif()

if(MSVC)
    target_compile_options(nitro_checker PRIVATE /W4 /O2)
else()
    target_compile_options(nitro_checker PRIVATE -Wall -Wextra -O3)
endif()

# --- Install ---
install(TARGETS nitro_checker RUNTIME DESTINATION bin)
