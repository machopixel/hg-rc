# The movie libraries, built from the sources in third_party into HG.EXE:
#   dav1d 1.5.1 (AV1 video): its C files only, 8-bit pictures only, no assembly; the config.h its meson build would
#     write is written here;
#   nestegg (WebM files): its one C file;
#   opus 1.5.2 (sound): through its own CMake build, its programs and tests off.
# Included from the top CMakeLists.txt. The libraries get none of the game's warning options.

set(HG_TP ${CMAKE_SOURCE_DIR}/third_party)

# ---- dav1d ----
set(HG_DAV1D ${HG_TP}/dav1d)
set(HG_DAV1D_GEN ${CMAKE_BINARY_DIR}/dav1d_gen)
if(WIN32)
    set(HG_DAV1D_SYSTEM "
#define _WIN32_WINNT 0x0601
#define UNICODE 1
#define _UNICODE 1
#define __USE_MINGW_ANSI_STDIO 1
#define _CRT_DECLARE_NONSTDC_NAMES 1
#define fseeko _fseeki64
#define ftello _ftelli64
#define HAVE_IO_H 1
#define HAVE_UNISTD_H 0
#define HAVE_POSIX_MEMALIGN 0
#define HAVE_CLOCK_GETTIME 0
")
else()
    set(HG_DAV1D_SYSTEM "
#define HAVE_IO_H 0
#define HAVE_UNISTD_H 1
#define HAVE_POSIX_MEMALIGN 1
#define HAVE_CLOCK_GETTIME 1
")
endif()
file(WRITE ${HG_DAV1D_GEN}/config.h.new "/* written by third_party/movie.cmake in place of dav1d's meson build */
#define ARCH_AARCH64 0
#define ARCH_ARM 0
#define ARCH_LOONGARCH 0
#define ARCH_LOONGARCH32 0
#define ARCH_LOONGARCH64 0
#define ARCH_PPC64LE 0
#define ARCH_RISCV 0
#define ARCH_RV32 0
#define ARCH_RV64 0
#define ARCH_X86 0
#define ARCH_X86_32 0
#define ARCH_X86_64 0
#define CONFIG_16BPC 0
#define CONFIG_8BPC 1
#define CONFIG_LOG 0
#define CONFIG_MACOS_KPERF 0
#define ENDIANNESS_BIG 0
#define HAVE_ALIGNED_ALLOC 0
#define HAVE_ASM 0
#define HAVE_C11_GENERIC 1
#define HAVE_DLSYM 0
#define HAVE_ELF_AUX_INFO 0
#define HAVE_GETAUXVAL 0
#define HAVE_MEMALIGN 0
#define HAVE_PTHREAD_GETAFFINITY_NP 0
#define HAVE_PTHREAD_NP_H 0
#define HAVE_PTHREAD_SETAFFINITY_NP 0
#define HAVE_PTHREAD_SETNAME_NP 0
#define HAVE_PTHREAD_SET_NAME_NP 0
#define HAVE_SYS_TYPES_H 1
#define TRIM_DSP_FUNCTIONS 0
${HG_DAV1D_SYSTEM}")
configure_file(${HG_DAV1D_GEN}/config.h.new ${HG_DAV1D_GEN}/config.h COPYONLY)
file(WRITE ${HG_DAV1D_GEN}/vcs_version.h.new "/* auto-generated, do not edit */\n#define DAV1D_VERSION \"1.5.1\"\n")
configure_file(${HG_DAV1D_GEN}/vcs_version.h.new ${HG_DAV1D_GEN}/vcs_version.h COPYONLY)

set(HG_DAV1D_SOURCES)
foreach(f cdf cpu ctx data decode dequant_tables getbits intra_edge itx_1d lf_mask lib log mem msac obu pal picture
          qm ref refmvs scan tables thread_task warpmv wedge
          cdef_apply_tmpl cdef_tmpl fg_apply_tmpl filmgrain_tmpl ipred_prepare_tmpl ipred_tmpl itx_tmpl lf_apply_tmpl
          loopfilter_tmpl looprestoration_tmpl lr_apply_tmpl mc_tmpl recon_tmpl)
    list(APPEND HG_DAV1D_SOURCES ${HG_DAV1D}/src/${f}.c)
endforeach()
if(WIN32)
    list(APPEND HG_DAV1D_SOURCES ${HG_DAV1D}/src/win32/thread.c)   # dav1d's pthread layer on Windows
endif()
add_library(hg_dav1d STATIC ${HG_DAV1D_SOURCES})
# the template files are built once, at 8 bits (meson builds them once per bit depth)
target_compile_definitions(hg_dav1d PRIVATE BITDEPTH=8)
target_include_directories(hg_dav1d PRIVATE ${HG_DAV1D_GEN} ${HG_DAV1D} ${HG_DAV1D}/include ${HG_DAV1D}/src
                           PUBLIC ${HG_DAV1D}/include)
if(MSVC)
    # MSVC's C has no <stdatomic.h>: dav1d's own replacement; its meson build's warning options
    target_include_directories(hg_dav1d PRIVATE ${HG_DAV1D}/include/compat/msvc)
    target_compile_options(hg_dav1d PRIVATE /W3 /wd4028 /wd4090 /wd4996)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(hg_dav1d PRIVATE Threads::Threads)
    target_compile_definitions(hg_dav1d PRIVATE _GNU_SOURCE)
    target_compile_options(hg_dav1d PRIVATE -w)
endif()

# ---- nestegg ----
add_library(hg_nestegg STATIC ${HG_TP}/nestegg/src/nestegg.c)
target_include_directories(hg_nestegg PUBLIC ${HG_TP}/nestegg/include)
if(MSVC)
    target_compile_options(hg_nestegg PRIVATE /W3 /wd4996)
else()
    target_compile_options(hg_nestegg PRIVATE -w)
endif()

# ---- opus ----
set(OPUS_BUILD_PROGRAMS OFF CACHE BOOL "" FORCE)
set(OPUS_BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(OPUS_BUILD_SHARED_LIBRARY OFF CACHE BOOL "" FORCE)
set(OPUS_INSTALL_PKG_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
set(OPUS_INSTALL_CMAKE_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
# the game's static C runtime (MSVC: opus otherwise picks the DLL runtime and HG.EXE does not link)
set(OPUS_STATIC_RUNTIME ON CACHE BOOL "" FORCE)
add_subdirectory(${HG_TP}/opus ${CMAKE_BINARY_DIR}/opus EXCLUDE_FROM_ALL)
