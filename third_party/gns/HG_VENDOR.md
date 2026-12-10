# GameNetworkingSockets in Heavy Gear

- Upstream: https://github.com/ValveSoftware/GameNetworkingSockets, release **v1.6.1**, archive
  `https://github.com/ValveSoftware/GameNetworkingSockets/archive/refs/tags/v1.6.1.tar.gz` (GitHub's archive of the
  tag; the release has no files of its own and upstream publishes no checksum or signature for it),
  11 101 220 bytes, SHA-256 `4091ddcb5285134d5d0e97385ae4792b828e5b103c8ae2c79652dc7d177366d9`.
- Licence: `LICENSE` (BSD 3-clause, Valve). `src/external/sha1-wpa` is from wpa_supplicant (BSD licence, its terms in
  `src/external/sha1-wpa/README`). `README.md`, `README_P2P.md` and `BUILDING.md` are upstream's.
- Kept, unchanged: `include/steam/*` (the API), and from `src/` what the static client library needs with
  `USE_CRYPTO=libsodium`: `public/` (minbase, tier0, tier1, vstdlib headers), `tier0/`, `tier1/`, `vstdlib/`,
  `steamnetworkingsockets/` (without `certtool/`), `external/sha1-wpa/`, and from `common/` the files `crypto.cpp/.h`,
  `crypto_25519.h`, `crypto_constants.h`, `crypto_libsodium.cpp`, `crypto_25519_libsodium.cpp`,
  `crypto_sha1_wpa.cpp`, `crypto_textencode.cpp`, `keypair.cpp/.h`, `percentile_generator.h`, `steamid.cpp/.h` and the
  three `.proto` files. Left out: the OpenSSL / BCrypt / ed25519-donna / curve25519-donna crypto back ends, the
  WebRTC wrapper (`external/steamwebrtc`), the cert tool, tests, examples, upstream's CMake and vcpkg files.
- Added: `hg_generated/*.pb.cc / *.pb.h`, the output of **protoc 3.21.12** (built from the protobuf archive in
  `third_party/protobuf/HG_VENDOR.md`) for the three `.proto` files. Generated with, in `src/common`:
  `protoc --proto_path=. --cpp_out=../../hg_generated steamnetworkingsockets_messages_certs.proto
  steamnetworkingsockets_messages.proto steamnetworkingsockets_messages_udp.proto`. They must come from the same
  protobuf version as the runtime in `third_party/protobuf` (the generated headers refuse other versions).
- Built by `third_party/net.cmake` (our own source list, copied from upstream's `src/CMakeLists.txt`) as the static
  library `hg_gns`, which brings `hg_protobuf` and `hg_sodium` with it. Not linked into HG.exe yet;
  `tools/net/gns_selftest.cpp` (target `gns_selftest`) checks it over loopback.
- To update: replace these files from a newer release (same list), regenerate `hg_generated` with the protoc of the
  vendored protobuf, compare upstream's `src/CMakeLists.txt` source lists and defines with `third_party/net.cmake`,
  rebuild, run `gns_selftest`.
