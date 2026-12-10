cmake_minimum_required(VERSION 3.21)
project(hg_rc C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    # Static CRT, like the original, so the exe has no runtime DLL to ship.
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    add_compile_options(/W4)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
    # Same floating-point results on every platform: SSE2 doubles;
    # /fp:precise without /fp:contract (no fused multiply-add); never /fp:fast.
    add_compile_options(/fp:precise)
else()
    add_compile_options(-Wall -Wextra)
    # The same as MSVC's settings above: SSE2 doubles, no fused multiply-add, and never
    # -ffast-math.
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(AMD64|amd64|x86_64)$")
        add_compile_options(-msse2 -mfpmath=sse)
    endif()
    add_compile_options(-ffp-contract=off)
endif()

# AddressSanitizer build for play tests: every read or write past the end of a variable, array or
# heap block in our C stops the game at that line, with the variable named (the report goes to the console / debug
# output). About twice as slow; the normal build is unchanged. Configure a separate build folder with -DHG_ASAN=ON.
# MSVC: the run needs the ASan runtime DLL (clang_rt.asan_dynamic-x86_64.dll from the MSVC tools' bin\Hostx64\x64
# folder) next to HG.exe.
option(HG_ASAN "Build with AddressSanitizer (play-test builds only)" OFF)
if(HG_ASAN)
    if(MSVC)
        add_compile_options(/fsanitize=address /Zi)
        add_link_options(/DEBUG /INCREMENTAL:NO)
    else()
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
        add_link_options(-fsanitize=address)
    endif()
endif()

# SDL3 is the platform layer (window, input and audio). It is built
# from source into the exe, so the game folder gets no extra DLL. The first
# configure downloads it, which needs internet once.
include(FetchContent)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.2.30/SDL3-3.2.30.zip
    URL_HASH SHA256=bb56270841f378478eefe20072c8a6ad54fe9508d904fb2550ea4bd206ece0f3
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(SDL3)
include(third_party/movie.cmake)   # dav1d, nestegg, opus (written; tested with gcc on NDEATH.webm)
include(third_party/net.cmake)     # GameNetworkingSockets + libsodium + protobuf (HG.exe links hg_gns: src/net/hgnet.cpp)

add_subdirectory(src/launcher)
