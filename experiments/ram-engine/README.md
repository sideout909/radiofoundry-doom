# Experimental full Doom engine in RAM

First integration attempt: load the compact Doom engine, DP10 startup, display, input, fast clock and read-only NOR drivers directly into RAM through the boot ROM, then run against the verified E1M1 data image already at Q128 0x800000. No program or data flash is written by the runner or game; save and sound are disabled. Power-cycle to exit and return to installed firmware.

**This is untested on hardware and may fail or reset.** The code is 120,828 bytes, much larger than previous RAM diagnostics. Its tentative layout places code/data at 0x10000..0x2d7fc, with BSS and frame storage below 0x37550, level arena below 0x46000, and a 16 KiB stack ending at 0x4a000. Stock firmware startup was observed clearing RAM through 0x4a71f, but this does not prove ROM-loader support, every region's reliable behavior, the game memory-lifetime assumptions, sufficient stack, or safe execution. The normal firmware's full program flash is not touched. The game may hang or show a blank screen; retain the serial log.

Run from the workspace root with the radio off: `python3 port/dp10-doom/experiments/ram-engine/run.py --port /dev/ttyUSB2`, then switch it on when prompted. Upload takes longer than prior tests; do not press controls while uploading. The runner watches for an engine error or startup marker for 60 seconds; receiving the marker only confirms the board initializer returned, not that the title or game works. After it finishes, try Back to open the menu, D-pad to navigate, Select to choose/use and PTT to fire; power-cycle to exit.

The checked binary is locally generated and excluded from Git. Build with `DMC_SOURCE=/path/to/dmc100-doom DMC_GEN=/path/to/generated CSKY_PREFIX=/path/to/csky-elf bash experiments/dmc-engine/build-ram-engine.sh` from the project root; the enclosing workspace's pinned RadioFoundry clock source is also required. The runner validates the exact reviewed binary length and SHA-256.

First hardware attempt: upload completed, board initialization returned, then the engine stopped with `invalid NOR read`. The current diagnostic revision reports the rejected offset, length and reason before stopping, to identify the cause. It is not yet a working game.

Second diagnostic attempt identified a null destination on the first record-cache fill. The candidate startup now places and initializes the record cache and disables flat slots before entering the engine, matching upstream startup ordering. This revision remains untested on hardware.

Hardware result (2026-12-12): after record-cache initialization was added, the ROM loader uploaded the full engine, serial reported `BOARD READY; STARTING ENGINE`, and the owner reported that it was working. The serial log does not separately establish which screen or how much of E1M1 was played; control, level and frame-rate validation remain to be recorded.

The latest revision centers the 320×200 title, credits and other non-level pages within the panel, leaving equal black borders. In-level view and HUD retain their 320×240 scaling. This revision has host mapping tests but awaits hardware confirmation.

Hardware result: the owner reported the centered page layout looked much better. This confirms the visual improvement to the title/pages; it does not independently confirm level gameplay or control behavior.

Gameplay result (2026-12-12): the owner confirmed that the menu worked and a higher difficulty started E1M1 on the radio. The first attempt on “I'm too young to die” returned to the title; cause and reproducibility are not yet known. No sound is implemented. Controls, frame rate, stability and other difficulty choices still need systematic checks.
