# libsodium in Heavy Gear

- Upstream: https://libsodium.org (https://github.com/jedisct1/libsodium), release **1.0.22**, archive `https://download.libsodium.org/libsodium/releases/libsodium-1.0.22.tar.gz` (the same file as
  `https://github.com/jedisct1/libsodium/releases/download/1.0.22-RELEASE/libsodium-1.0.22.tar.gz`, byte for byte),
  2 008 529 bytes, SHA-256 `adbdd8f16149e81ac6078a03aca6fc03b592b89ef7b5ed83841c086191be3349`.
  Its minisign signature (`libsodium-1.0.22.tar.gz.minisig`) verifies with upstream's published key
  `RWQf6LRCGA9i53mlYecO4IzT51TGPpvWucNSCh1CBM0QTaLn73Y7GFO3` (the libsodium documentation, "Integrity checking";
  checked with an independent Ed25519 / BLAKE2b verifier, file and trusted-comment signatures both good).
- Licence: `LICENSE` (ISC). `README.markdown` is upstream's.
- Kept, unchanged: every `.c` and `.h` file under `src/libsodium` (the 141 C files are exactly the ones its MSVC
  project `builds/msvc/vs2022/libsodium/libsodium.vcxproj` compiles), and `builds/msvc/version.h` (the version header
  its MSVC project copies into the include folder before building; net.cmake copies it into the build folder).
  Left out: the x86-64 assembly (`.S`, not used by the MSVC project), autotools / zig / MSVC project files, tests.
- Built by `third_party/net.cmake` as the static library `hg_sodium` with its MSVC project's settings for a static
  library: `SODIUM_STATIC`, `NATIVE_LITTLE_ENDIAN`, `_CRT_SECURE_NO_WARNINGS`, `UNICODE`, warnings 4146 / 4244 off.
  The SIMD versions (SSE2 to AVX, AES-NI) are chosen at run time from the CPU. Used by GameNetworkingSockets
  (`third_party/gns`) for AES-256-GCM, SHA-256 / HMAC-SHA-256, X25519 and Ed25519. Note: libsodium's AES-256-GCM needs
  a CPU with AES-NI (every x86 CPU since about 2010-2011).
- To update: replace these files from a newer release (all of `src/libsodium`'s `.c` / `.h`, and
  `builds/msvc/version.h`), check the signature, rebuild, run `gns_selftest`.
