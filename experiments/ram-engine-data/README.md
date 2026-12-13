# RAM compact-engine data-loader test

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

Runs the compact Doom engine's actual `img_init` and FAT12/extent reader from RAM through the DP10 SPI adapter. It checks the installed E1M1 data at Q128 base 0x800000, including the game header CRC and the WAD-specific build ID, and expects one map. It does not load the level, render Doom, verify every asset, or write flash. The complete data image was separately checked by full readback during installation.

Run `python3 experiments/ram-engine-data/run.py --port /dev/ttyUSB2` with the radio off, then switch it on at the prompt. Power-cycle to return to installed firmware. The test uses the previously exercised fast-clock initializer and disables candidate PA controls. It subsequently passed on hardware, as recorded below. Its generated `dmcdat.h`/`info.h` must correspond to the installed shareware data; build via `bash experiments/ram-engine-data/build.sh` after preparing the compact engine submodule and E1M1 generated headers. The build defaults to `/tmp/dp10-dmc-doom/build/dp10/gen`; override with `DMC_GEN`. It also needs the enclosing workspace's pinned RadioFoundry reference and C-SKY toolchain. The runner checks an exact binary hash.

Hardware result (2026-12-12): the engine's `img_init` completed on the DP10 and reported `ENGINE DATA PASS bytes: 1375744 maps: 1`. The panel stayed black as expected: this probe initializes it but draws no image. This confirms the FAT/extent path, header and generated WAD ID for the installed image; it does not prove full asset access, level loading, rendering or gameplay.
