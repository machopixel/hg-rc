# Third-party code

The libraries below are built from source into HG.exe. Each keeps its own licence; the GPL in `LICENSE` covers only
the code written for this port. Versions are the ones stated in the library's folder or in the CMake files.

| Library | Version | Used for | Licence | Licence file |
| --- | --- | --- | --- | --- |
| dav1d | 1.5.1 | AV1 video of the movies | BSD 2-clause | `third_party/dav1d/COPYING` |
| GameNetworkingSockets | 1.6.1 | network transport | BSD 3-clause; `src/external/sha1-wpa` (from wpa_supplicant) under a BSD licence | `third_party/gns/LICENSE`, `third_party/gns/src/external/sha1-wpa/README` |
| libsodium | 1.0.22 | cryptography for GameNetworkingSockets | ISC | `third_party/libsodium/LICENSE` |
| nestegg | not stated in its folder | WebM container of the movies | ISC | `third_party/nestegg/LICENSE` |
| OpenLibm | 0.8.8 | maths functions | MIT, ISC, BSD 2-clause and FDLIBM / public-domain parts | `third_party/openlibm/LICENSE.md` |
| Opus | 1.5.2 | sound of the movies | BSD 3-clause | `third_party/opus/COPYING` |
| Protocol Buffers | 21.12 (C++ 3.21.12) | runtime for GameNetworkingSockets | BSD 3-clause | `third_party/protobuf/LICENSE` |
| stb_vorbis | 1.22 | Ogg Vorbis music | MIT or public domain, at your choice | no separate file: the terms are at the end of `third_party/stb/stb_vorbis.c` |
| Vulkan-Headers | 1.4.368 | headers for the Vulkan renderer | Apache-2.0 OR MIT | no separate file: the SPDX line at the top of each header in `third_party/vulkan/include` |
| zlib, with contrib/blast | 1.3.2 | reading the game's packed files | zlib licence | `third_party/zlib/LICENSE` (blast.c / blast.h carry the same terms in their headers) |
| SDL3 | 3.2.30 | window, input, sound | zlib licence | not in this repository: CMake downloads SDL3 on the first configure; `LICENSE.txt` in its source folder (`build/_deps/sdl3-src`) |

Where a library was cut down to the files the game needs, the `HG_VENDOR.md` in its folder says what was kept and
where it came from. `third_party/movie.cmake` and `third_party/net.cmake` are this project's own build files.

The network helpers in `src/net` were written after reading the published source of Activision's ANET library
(https://github.com/InBetweenNames/anet); none of its code is included.
