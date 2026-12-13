# Experimental full Doom engine in RAM

First integration attempt: load the compact Doom engine, DP10 startup, display, input, fast clock and read-only NOR drivers directly into RAM through the boot ROM, then run against the verified E1M1 data image already at Q128 0x800000. No program or data flash is written by the runner or game; saving is disabled; experimental PC-speaker-style sound effects and a gameplay FPS meter are enabled. Power-cycle to exit and return to installed firmware.

**This is untested on hardware and may fail or reset.** The code is 123,472 bytes, much larger than previous RAM diagnostics. Its tentative layout places code/data at 0x10000..0x2e250, with BSS and frame storage below 0x380a0, level arena below 0x46000, and a 16 KiB stack ending at 0x4a000. Stock firmware startup was observed clearing RAM through 0x4a71f, but this does not prove ROM-loader support, every region's reliable behavior, the game memory-lifetime assumptions, sufficient stack, or safe execution. The normal firmware's full program flash is not touched. The game may hang or show a blank screen; retain the serial log.

Run from the workspace root with the radio off: `python3 port/dp10-doom/experiments/ram-engine/run.py --port /dev/ttyUSB2`, then switch it on when prompted. Upload takes longer than prior tests; do not press controls while uploading. The runner watches for an engine error or startup marker for 60 seconds; receiving the marker only confirms the board initializer returned, not that the title or game works. After it finishes, try Back to open the menu, D-pad to navigate, Select to choose/use and PTT to fire; power-cycle to exit.

The checked binary is locally generated and excluded from Git. Build with `DMC_SOURCE=/path/to/dmc100-doom DMC_GEN=/path/to/generated CSKY_PREFIX=/path/to/csky-elf bash experiments/dmc-engine/build-ram-engine.sh` from the project root; the enclosing workspace's pinned RadioFoundry clock source is also required. The runner validates the exact reviewed binary length and SHA-256.

First hardware attempt: upload completed, board initialization returned, then the engine stopped with `invalid NOR read`. The current diagnostic revision reports the rejected offset, length and reason before stopping, to identify the cause. It is not yet a working game.

Second diagnostic attempt identified a null destination on the first record-cache fill. The candidate startup now places and initializes the record cache and disables flat slots before entering the engine, matching upstream startup ordering. This revision remains untested on hardware.

Hardware result (2026-12-12): after record-cache initialization was added, the ROM loader uploaded the full engine, serial reported `BOARD READY; STARTING ENGINE`, and the owner reported that it was working. The serial log does not separately establish which screen or how much of E1M1 was played; control, level and frame-rate validation remain to be recorded.

The latest revision centers the 320×200 title, credits and other non-level pages within the panel, leaving equal black borders. In-level view and HUD retain their 320×240 scaling. This revision has host mapping tests but awaits hardware confirmation.

Hardware result: the owner reported the centered page layout looked much better. This confirms the visual improvement to the title/pages; it does not independently confirm level gameplay or control behavior.

Gameplay result (2026-12-12): the owner confirmed that the menu worked and a higher difficulty started E1M1 on the radio. The first attempt on “I'm too young to die” returned to the title; cause and reproducibility are not yet known. At that time sound was disabled. The owner later described gameplay as 100% playable; controls and other difficulty choices still need systematic checks.

The current test adds a top-right FPS readout during gameplay and experimental PC-speaker-style sound effects synthesized to the DMR speaker PCM path. The power/volume knob is sampled through ADC1 and scales samples from mute at 0 to the observed high range at 511. It is not original digitized Doom audio or music. FIFO service is polled and can reduce smoothness. Sound initialization, level, ADC1 gain and FPS output have not yet been tested on hardware. Start with the knob low. The accessory/programming plug has previously muted the internal speaker: after upload and startup, unplug it if needed to listen.

The current FPS meter displays two larger digits alone in the upper-right corner. The earlier tiny `FPS` label could be mistaken for a leading digit. It remains an estimate based on the assumed timer frequency.

Hardware follow-up: the owner measured approximately 5–12 FPS in the simple-sound build and 3–5 FPS in the digitized-sound experiment. The current RAM build returns to the simple effects. Options > Sound now cycles OFF, LOW and HIGH; OFF avoids starting effects and LOW halves the PCM gain before the physical volume knob scaling. That revision reset the choice to HIGH on power-cycle; the newer build defaults to OFF. Playback and the menu change require hardware confirmation. The separate sampled pack remains on Q128 but is not read by this build.

Current startup default: sound OFF; LOW and HIGH enable simple effects at different volumes. The choice resets after power-cycle. Gameplay also displays an estimated ADC2 battery voltage in the upper-left corner; this voltage conversion is based on the prior DP10 calibration and has not yet been independently checked in this Doom build.
