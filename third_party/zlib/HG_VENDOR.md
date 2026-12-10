# zlib in Heavy Gear

- Upstream: https://github.com/madler/zlib (zlib.net), release **1.3.2**, archive
  `https://github.com/madler/zlib/releases/download/v1.3.2/zlib-1.3.2.tar.gz`,
  SHA-256 `bb329a0a2cd0274d05519d61c667c062e06990d72e125ee2dfa8de64f0119d16`.
- Licence: `LICENSE` (the zlib licence; blast.c / blast.h carry the same terms in their headers). `README` and
  `contrib/blast/README` are upstream's.
- Kept, unchanged: the decompression files `zlib.h`, `zconf.h`, `zutil.h/.c`, `adler32.c`, `crc32.h/.c`,
  `inflate.h/.c`, `inftrees.h/.c`, `inffast.h/.c`, `inffixed.h`, `uncompr.c`, and `contrib/blast/blast.h/.c`
  (Mark Adler's decoder for PKWARE's Data Compression Library "implode" format); and, the compression files `deflate.h/.c`, `trees.h/.c` and `compress.c`, taken from
  the same 1.3.2 archive (hash checked against the one above).
- They are compiled straight into the program (src/launcher/CMakeLists.txt). The decompression side is used by
  `src/sim/util/unpack.c`, which reads the game archive HEAVYG.PRJ in place of the game's zlib.dll / pkware.dll,
  and by the shell's CHARINFO.HG1 reader; `compress` by the shell's
  CHARINFO.HG1 writer (src/shell/hgapp.cpp WritePilots, as 1.2's hgshell.dll did with its built-in zlib).
- To update: replace these files from a newer release, rebuild, re-run `tools/verify/unpack_native.c` (every packed
  entry of HEAVYG.PRJ against the original DLLs).
