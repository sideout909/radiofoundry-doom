# DMC100-Doom candidate

Engine source is pinned as a submodule at commit `0cdc78eb66cdddacc43112d5f79c258c4a5440b7`. This candidate targets 32 KB RAM and non-memory-mapped SPI flash, making it more directly relevant to DP10 than the earlier RP2040-specific route. Its ARM overlays, hardware platform, display, NOR storage, timing and input still require a C-SKY/DP10 port; no radio game image exists.

Using a local Doom 1.9 shareware WAD, `make -j4 BUILD=build/dp10 IWAD=/tmp/dp10-doom1.wad CONV_PACKS=E1M1 packs` generated an E1M1 pack of 1,375,744 bytes. `make -j4 BUILD=build/dp10 IWAD=/tmp/dp10-doom1.wad CONV_PACKS=E1M1 build/dp10/host/dmcdoom` built the host game; its NOR test-image generator and host engine rendered E1M1 for 100 ticks. A saved host frame was visually checked. Game data and generated artifacts are local and not committed.

All 55 `engine/*.c` files cross-compiled individually with the CK803S GCC toolchain, generated shareware headers, and the candidate's include paths; this is not a complete build or a link and does not cover hardware-specific port code, overlays, runtime memory or gameplay. The trig module also compiled. The next milestone is a single-core C-SKY platform and a linked memory map; then connect DP10 display, PTT/keypad and the NOR read implementation. Keep the original Doom title/start flow and aim for a short E1M1 session.
