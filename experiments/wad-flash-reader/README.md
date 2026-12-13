# Doom WAD file backend prototype

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

Implements rp2040-doom's `wad_file_class_t` interface using the tested copy-based flash cache. Configure with a reader callback and the size of a normal uncompressed IWAD, then register `dp10_wad_file_class` in the engine's file-class selection. `mapped` is NULL so the generic WAD code must use file reads and its normal lump cache. This does not support WHD/WHX direct-pointer paths, does not register itself with the engine, and is not yet linked into a game or a hardware SPI reader. One file can be open at a time. The caller must keep its path string and read context alive until close, and must not reconfigure while an open handle is in use. A failed read returns 0 even if earlier portions of the destination were filled. No heap or flash writes.

At pinned rp2040-doom revision 29a453c, a host test sampled a local 3,401,949-byte E1M1-only IWAD at 342 offsets including unaligned cross-line reads and the final partial read, comparing the backend to the original file. It also checks single-open behavior and bounds. It passed with address and undefined-behavior sanitizers. The backend also compiles with the CK803S toolchain. It has not yet loaded the title screen or a level and does not prove the generic engine fits RAM.

`w_file_dp10.c` supplies the engine file dispatcher for this one-WAD setup. A host integration test links upstream `w_wad.c` with it and uses real `W_AddFile`, `W_GetNumForName`, `W_LumpLength`, and `W_ReadLump` against the E1M1 subset. It successfully opened all 1176 directory entries, found E1M1, and read the 68168-byte TITLEPIC. Test stubs provide host allocation and error handling; this is not yet linked to the game or radio and the large title lump has not been decoded or displayed.

Example from workspace root (set `DOOM_SOURCE` to pinned source):

```
cc -std=c11 -D_GNU_SOURCE -ffunction-sections -fdata-sections -Iport/dp10-doom/experiments/engine-audit/compat -I"$DOOM_SOURCE/src" -I"$DOOM_SOURCE/src/doom" port/dp10-doom/experiments/wad-flash-reader/{engine_test.c,wad_flash.c,w_file_dp10.c} port/dp10-doom/experiments/flash-cache/flash_cache.c "$DOOM_SOURCE/src/w_wad.c" -Wl,--gc-sections -o /tmp/dp10-wad-engine-test
/tmp/dp10-wad-engine-test /path/to/e1m1.wad
```
