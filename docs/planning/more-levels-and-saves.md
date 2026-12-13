# More levels and saves: DP10 feasibility

## Hardware result

The owner confirmed that the flash-to-RAM game returns to the earlier RAM-build performance, keypad lights work, and E1M1 can be completed. Sound still costs several frames per second. The first playable image contains E1M1 only and does not save.

## Shareware episode

An offline conversion of the locally held Doom 1.9 shareware IWAD using the pinned DMC100-Doom converter's `E1` profile produced all nine E1M1–E1M9 maps in a 2,953,856-byte `DOOM.DAT`. The upstream host FAT image builder successfully placed that file and a 65,536-byte blank `SAVE.DAT` in one 4,194,304-byte image. This is evidence that all nine shareware maps and four 16 KiB save slots fit the existing 4 MiB logical data region, not evidence they play correctly on the radio. The E1 profile uses different data compression and UI/image choices from our E1M1 profile; visual changes should be expected.

The generated per-map plans report up to 10,436 bytes of level arena with the converter's default memory model. Some plans limit the number of simultaneously awake monsters on high skills; the hardware-specific RAM layout, map transitions, save size and each level must be tested. The E1 pack's generated engine tables are tied to the original full shareware IWAD, so a matching application must be built alongside it. The generated artifacts remain private.

## Full commercial game

The local IWAD is shareware and only contains episode 1. The other Doom episodes require the player's own appropriately licensed game data. This engine/converter currently specifies E1 maps and has a single-episode menu and E1-specific assumptions, so supporting additional episodes needs converter, frontend, asset and RAM-planning work; merely copying a registered WAD is not enough. The physical 16 MiB Q128 has capacity beyond the existing 4 MiB logical game region, but the current NOR adapter and FAT layout are bounded to 4 MiB. Some other regions have been used by experiments and may contain radio settings or calibration. The size and fit of the complete commercial game have not been measured.

## Saves

The compact engine supports four slots in a 64 KiB `SAVE.DAT`. The save-enabled DP10 build links that code and limits flash writes to the preallocated file's verified physical range. On December 13, 2026, the owner reached E1M3 without crashes, saved, rebooted, started a new game and successfully restored the E1M3 save. Interrupted writes, all slots and every level still need hardware testing. See [the save experiment](../../experiments/save-experiment/) for the implementation, host checks and recovery notes.
