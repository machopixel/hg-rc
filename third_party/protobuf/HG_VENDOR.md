# protobuf in Heavy Gear

- Upstream: https://github.com/protocolbuffers/protobuf, release **v21.12** (C++ version 3.21.12), archive `https://github.com/protocolbuffers/protobuf/releases/download/v21.12/protobuf-cpp-3.21.12.tar.gz`,
  4 842 303 bytes, SHA-256 `4eab9b524aa5913c6fffb20b2a8abf5ef7f95a80bc0701f3a6dbb4c607f73460` (upstream publishes no
  checksum or signature for its release files).
- Why 21.12: it is the newest protobuf without Abseil (22.0 and later need Abseil, a large extra library), and
  GameNetworkingSockets accepts any protobuf from 2.6.1 on.
- Licence: `LICENSE` (BSD 3-clause, Google). `README.md` is upstream's.
- Kept, unchanged: the runtime's sources under `src/google/protobuf`: the `.cc` files of `libprotobuf-lite` and
  `libprotobuf` (the lists in upstream's `cmake/libprotobuf-lite.cmake` and `cmake/libprotobuf.cmake`), and every
  non-test header (`.h`, `.inc`) beside them, of `compiler/` only `importer.h/.cc` and `parser.h/.cc` (part of the
  full runtime). Left out: protoc and the code generators, tests, the other languages, upstream's build files.
  GameNetworkingSockets' messages use `optimize_for = SPEED`, so the full runtime is needed, not only the lite one.
- Built by `third_party/net.cmake` as the static library `hg_protobuf`, with upstream's MSVC options (its warning
  list, `/utf-8`, `/bigobj`) and `GOOGLE_PROTOBUF_NO_RTTI=1` (upstream's `protobuf_DISABLE_RTTI` setting), because
  GameNetworkingSockets is built without RTTI.
- protoc is not part of the build. GameNetworkingSockets' `.pb.cc / .pb.h` were generated once with protoc 3.21.12,
  built from this same archive (its own CMake, `-A Win32 -Dprotobuf_BUILD_TESTS=OFF -Dprotobuf_WITH_ZLIB=OFF`, target
  `protoc`), and are vendored in `third_party/gns/hg_generated` (the command is in `third_party/gns/HG_VENDOR.md`).
- To update: replace these files from a newer 21.x-compatible release (Abseil from 22.0 on), rebuild protoc from that
  release, regenerate `third_party/gns/hg_generated`, rebuild, run `gns_selftest`.
