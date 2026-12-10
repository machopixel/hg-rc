# The network transport libraries, built from the sources in third_party:
#   protobuf 3.21.12 (21.12, the last release without Abseil): the runtime only (libprotobuf-lite + libprotobuf files);
#     no protoc in this build: GNS's three .proto files were compiled once with protoc 3.21.12 and the generated
#     .pb.cc / .pb.h are vendored in third_party/gns/hg_generated (third_party/protobuf/HG_VENDOR.md);
#   libsodium 1.0.22: its C files, configured the way its own MSVC project builds the static library;
#   GameNetworkingSockets 1.6.1: its client library with USE_CRYPTO=libsodium (crypto_libsodium + crypto_25519_libsodium
#     + its SHA-1 from sha1-wpa) and the native ICE client, the source list of its src/CMakeLists.txt written here.
# Included from the top CMakeLists.txt. Static libraries with the game's C runtime (CMAKE_MSVC_RUNTIME_LIBRARY, /MT);
# HG.exe links hg_gns (it brings the other two) for the network helpers, src/net/hgnet.cpp.
# The libraries get none of the game's warning options (upstream's own warning settings instead).
# MSVC only for now: the gcc / clang configuration (libsodium's HAVE_* defines, pthreads) is not written yet.

if(NOT MSVC)
    message(STATUS "net.cmake: GameNetworkingSockets / libsodium / protobuf are configured for MSVC only; skipped")
    return()
endif()

set(HG_TP ${CMAKE_SOURCE_DIR}/third_party)

# ---- protobuf (runtime) ----
set(HG_PB ${HG_TP}/protobuf/src/google/protobuf)
set(HG_PB_SOURCES)
foreach(f any_lite arena arenastring arenaz_sampler extension_set generated_enum_util generated_message_tctable_lite
          generated_message_util implicit_weak_message inlined_string_field io/coded_stream io/io_win32 io/strtod
          io/zero_copy_stream io/zero_copy_stream_impl io/zero_copy_stream_impl_lite map message_lite parse_context
          repeated_field repeated_ptr_field stubs/bytestream stubs/common stubs/int128 stubs/status stubs/statusor
          stubs/stringpiece stubs/stringprintf stubs/structurally_valid stubs/strutil stubs/time wire_format_lite
          any any.pb api.pb compiler/importer compiler/parser descriptor descriptor.pb descriptor_database duration.pb
          dynamic_message empty.pb extension_set_heavy field_mask.pb generated_message_bases
          generated_message_reflection generated_message_tctable_full io/gzip_stream io/printer io/tokenizer map_field
          message reflection_ops service source_context.pb struct.pb stubs/substitute text_format timestamp.pb type.pb
          unknown_field_set util/delimited_message_util util/field_comparator util/field_mask_util
          util/internal/datapiece util/internal/default_value_objectwriter util/internal/error_listener
          util/internal/field_mask_utility util/internal/json_escaping util/internal/json_objectwriter
          util/internal/json_stream_parser util/internal/object_writer util/internal/proto_writer
          util/internal/protostream_objectsource util/internal/protostream_objectwriter util/internal/type_info
          util/internal/utility util/json_util util/message_differencer util/time_util util/type_resolver_util
          wire_format wrappers.pb)
    list(APPEND HG_PB_SOURCES ${HG_PB}/${f}.cc)
endforeach()
add_library(hg_protobuf STATIC ${HG_PB_SOURCES})
target_include_directories(hg_protobuf PUBLIC ${HG_TP}/protobuf/src)
# GNS builds without RTTI (GOOGLE_PROTOBUF_NO_RTTI, /GR-); the runtime is built the same way (protobuf's own
# protobuf_DISABLE_RTTI setting), so every file sees the same protobuf headers
target_compile_definitions(hg_protobuf PUBLIC GOOGLE_PROTOBUF_NO_RTTI=1 PRIVATE GOOGLE_PROTOBUF_CMAKE_BUILD)
# protobuf's own CMake options for MSVC (its warning list, /utf-8, /bigobj)
target_compile_options(hg_protobuf PRIVATE /W3 /utf-8 /bigobj
    /wd4065 /wd4244 /wd4251 /wd4267 /wd4305 /wd4307 /wd4309 /wd4334 /wd4355 /wd4506 /wd4800 /wd4996)

# ---- libsodium ----
# The files its MSVC project (builds/msvc/vs2022/libsodium/libsodium.vcxproj) compiles: every C file under
# src/libsodium (third_party keeps exactly those 141). The x86 SIMD versions (SSE2 / SSSE3 / SSE4.1 / AVX / AES-NI) are
# picked at run time from the CPU; the x86-64 assembly (.S) is left out, as in the MSVC project.
set(HG_SODIUM ${HG_TP}/libsodium)
file(GLOB_RECURSE HG_SODIUM_SOURCES ${HG_SODIUM}/src/libsodium/*.c)
# version.h: its MSVC project copies builds/msvc/version.h into the include folder before building; here it goes into
# the build folder instead, so third_party stays unchanged
set(HG_SODIUM_GEN ${CMAKE_BINARY_DIR}/sodium_gen)
configure_file(${HG_SODIUM}/builds/msvc/version.h ${HG_SODIUM_GEN}/sodium/version.h COPYONLY)
add_library(hg_sodium STATIC ${HG_SODIUM_SOURCES})
target_include_directories(hg_sodium PUBLIC ${HG_SODIUM_GEN} ${HG_SODIUM}/src/libsodium/include
                           PRIVATE ${HG_SODIUM_GEN}/sodium ${HG_SODIUM}/src/libsodium/include/sodium)
target_compile_definitions(hg_sodium PUBLIC SODIUM_STATIC
                           PRIVATE NATIVE_LITTLE_ENDIAN _CRT_SECURE_NO_WARNINGS UNICODE _UNICODE)
target_compile_options(hg_sodium PRIVATE /W3 /wd4146 /wd4244)
target_link_libraries(hg_sodium PUBLIC advapi32)   # randombytes: RtlGenRandom

# ---- GameNetworkingSockets ----
set(HG_GNS ${HG_TP}/gns)
set(HG_GNS_SOURCES
    # GNS_COMMON_SRCS
    ${HG_GNS}/src/common/steamid.cpp
    ${HG_GNS}/src/steamnetworkingsockets/steamnetworkingsockets_certs.cpp
    ${HG_GNS}/src/steamnetworkingsockets/steamnetworkingsockets_certstore.cpp
    ${HG_GNS}/src/steamnetworkingsockets/steamnetworkingsockets_shared.cpp
    ${HG_GNS}/src/tier0/dbg.cpp
    ${HG_GNS}/src/tier0/platformtime.cpp
    ${HG_GNS}/src/tier0/valve_tracelogging.cpp
    ${HG_GNS}/src/tier1/netadr.cpp
    ${HG_GNS}/src/tier1/utlbuffer.cpp
    ${HG_GNS}/src/tier1/utlmemory.cpp
    ${HG_GNS}/src/tier1/ipv6text.c
    ${HG_GNS}/src/vstdlib/strtools.cpp
    # GNS_CLIENTLIB_SRCS
    ${HG_GNS}/src/steamnetworkingsockets/steamnetworkingsockets_stats.cpp
    ${HG_GNS}/src/steamnetworkingsockets/steamnetworkingsockets_thinker.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/csteamnetworkingsockets.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/csteamnetworkingmessages.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_flat.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_connections.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_socketthread.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_lowlevel_misc.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_spew.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_taskqueue.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_ice_client.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_p2p.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_p2p_ice.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_p2p_webrtc.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_snp.cpp
    ${HG_GNS}/src/steamnetworkingsockets/clientlib/steamnetworkingsockets_udp.cpp
    # GNS_CRYPTO_SRCS, USE_CRYPTO=libsodium
    ${HG_GNS}/src/common/crypto.cpp
    ${HG_GNS}/src/common/crypto_textencode.cpp
    ${HG_GNS}/src/common/keypair.cpp
    ${HG_GNS}/src/common/crypto_libsodium.cpp
    ${HG_GNS}/src/common/crypto_25519_libsodium.cpp
    ${HG_GNS}/src/common/crypto_sha1_wpa.cpp
    ${HG_GNS}/src/external/sha1-wpa/sha1-internal.c
    ${HG_GNS}/src/external/sha1-wpa/sha1.c
    # the protoc 3.21.12 output for src/common/*.proto
    ${HG_GNS}/hg_generated/steamnetworkingsockets_messages_certs.pb.cc
    ${HG_GNS}/hg_generated/steamnetworkingsockets_messages.pb.cc
    ${HG_GNS}/hg_generated/steamnetworkingsockets_messages_udp.pb.cc)
add_library(hg_gns STATIC ${HG_GNS_SOURCES})
target_include_directories(hg_gns PUBLIC ${HG_GNS}/include
                           PRIVATE ${HG_GNS}/src ${HG_GNS}/src/common ${HG_GNS}/src/public ${HG_GNS}/hg_generated)
# STEAMNETWORKINGSOCKETS_STATIC_LINK for the library too (upstream sets it for users only, so its static library
# marks the API dllexport and an exe linking it would export the API); FOREXPORT routes GNS's asserts to its spew
# handler (tier0/dbg.cpp). The crypto defines are upstream's for USE_CRYPTO=libsodium, ICE is upstream's default (on).
target_compile_definitions(hg_gns
    PUBLIC STEAMNETWORKINGSOCKETS_STATIC_LINK
    PRIVATE VALVE_CRYPTO_ENABLE_25519 _CRT_NONSTDC_NO_WARNINGS   # upstream's add_definitions
            STEAMNETWORKINGSOCKETS_FOREXPORT ENABLE_OPENSSLCONNECTION
            VALVE_CRYPTO_LIBSODIUM VALVE_CRYPTO_25519_LIBSODIUM VALVE_CRYPTO_SHA1_WPA
            STEAMNETWORKINGSOCKETS_ENABLE_ICE)
# upstream's MSVC options: no C++ exceptions, no RTTI outside Debug (assert_cast uses dynamic_cast there), and its
# list of protobuf / standard library warnings it does not want to see
target_compile_options(hg_gns PRIVATE /W3 $<$<COMPILE_LANGUAGE:CXX>:/EHs-c-> $<IF:$<CONFIG:Debug>,/GR,/GR->
    /wd4146 /wd4530 /wd4244 /wd4251 /wd4267)
target_link_libraries(hg_gns PUBLIC hg_protobuf hg_sodium ws2_32 crypt32 winmm iphlpapi)

