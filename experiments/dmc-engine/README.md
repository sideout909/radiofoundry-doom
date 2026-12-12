# DMC100-Doom candidate

Engine source is pinned as a submodule at commit `0cdc78eb66cdddacc43112d5f79c258c4a5440b7`. This candidate targets 32 KB RAM and non-memory-mapped SPI flash, making it more directly relevant to DP10 than the earlier RP2040-specific route. Its ARM overlays, hardware platform, display, NOR storage, timing and input still require a C-SKY/DP10 port; no radio game image exists.

Using a local Doom 1.9 shareware WAD, `make -j4 BUILD=build/dp10 IWAD=/tmp/dp10-doom1.wad CONV_PACKS=E1M1 packs` generated an E1M1 pack of 1,375,744 bytes. `make -j4 BUILD=build/dp10 IWAD=/tmp/dp10-doom1.wad CONV_PACKS=E1M1 build/dp10/host/dmcdoom` built the host game; its NOR test-image generator and host engine rendered E1M1 for 100 ticks. A saved host frame was visually checked. Game data and generated artifacts are local and not committed.

All 55 `engine/*.c` files cross-compiled individually with the CK803S GCC toolchain, generated shareware headers, and the candidate's include paths; this is not a complete build or a link and does not cover hardware-specific port code, overlays, runtime memory or gameplay. The trig module also compiled. The next milestone is a single-core C-SKY platform and a linked memory map; then connect DP10 display, PTT/keypad and the NOR read implementation. Keep the original Doom title/start flow and aim for a short E1M1 session.

`check-csky.sh` now compiles and combines 78 core, data, renderer, object-store and generated-table translation units into one relocatable C-SKY object. With the E1M1-generated data and local GCC, `size` reports 124,431 text, 810 data, and 12,707 BSS bytes. These are partial, unlinked section totals, not a final memory budget: front end, platform, strip-frame workspace, stack, allocator, runtime and linker garbage collection are absent. Its unresolved symbols identify the next work: display pump, NOR reads, time/input, frontend and overlays, memory-region symbols, and runtime functions.

To reproduce, initialize the submodule, generate E1M1 tables using a locally obtained IWAD per the upstream converter, then run `DMC_SOURCE=/path/to/dmc100-doom DMC_GEN=/path/to/generated CSKY_PREFIX=/path/to/csky-elf bash experiments/dmc-engine/check-csky.sh`. It requires the generated tables, not committed game assets. This is still not a radio executable.

## C-SKY size-only link

`check-csky.sh` also links the combined object with the upstream no-op size-build platform, libc and display pump plus libgcc. At this toolchain/version, the garbage-collected ELF reports 117,604 bytes text/rodata, 248 data and 13,300 BSS. It is explicitly **not runnable**: its platform and allocator are stubs, the linker frame symbols may overlap live allocations, no startup, actual DP10 drivers, assets, frontend or real memory arena are linked, and no code execution or hardware safety is established. `size-only.ld` is an estimate aid, not a firmware layout. Do not flash it.
