# More levels and saves: DP10 feasibility

## Hardware result

The owner confirmed that the flash-to-RAM game returns to the earlier RAM-build performance, keypad lights work, and E1M1 can be completed. Sound still costs several frames per second. The first playable image contains E1M1 only and does not save.

## Shareware episode

An offline conversion of the locally held Doom 1.9 shareware IWAD using the pinned DMC100-Doom converter's `E1` profile produced all nine E1M1–E1M9 maps in a 2,953,856-byte `DOOM.DAT`. The upstream host FAT image builder successfully placed that file and a 65,536-byte blank `SAVE.DAT` in one 4,194,304-byte image. This is evidence that all nine shareware maps and four 16 KiB save slots fit the existing 4 MiB logical data region, not evidence they play correctly on the radio. The E1 profile uses different data compression and UI/image choices from our E1M1 profile; visual changes should be expected.

The generated per-map plans report up to 10,436 bytes of level arena with the converter's default memory model. Some plans limit the number of simultaneously awake monsters on high skills; the hardware-specific RAM layout, map transitions, save size and each level must be tested. The E1 pack's generated engine tables are tied to the original full shareware IWAD, so a matching application must be built alongside it. The generated artifacts remain private.

## Full commercial game

The local IWAD is shareware and only contains episode 1. The other Doom episodes require the player's own appropriately licensed game data. This engine/converter currently specifies E1 maps and has a single-episode menu and E1-specific assumptions, so supporting additional episodes needs converter, frontend, asset and RAM-planning work; merely copying a registered WAD is not enough. The physical 16 MiB Q128 has capacity beyond the existing 4 MiB logical game region, but the current NOR adapter and FAT layout are bounded to 4 MiB. Some other regions have been used by experiments and may contain radio settings or calibration. The size and fit of the complete commercial game have not been measured.

## Saves

The compact engine has an implementation for four slots in a 64 KiB `SAVE.DAT`; each slot uses four 4 KiB sectors, writes its header last and checks the data CRC. Our DP10 integration currently stubs out save/load and rejects flash erase/program, so saving does not work in the current game. Integrating saves needs: (1) link and initialize the upstream save code; (2) discover or pre-create a correctly allocated SAVE.DAT; (3) implement Q128 erase and page program strictly bounded to the allocated save sectors, with timeouts and readback; (4) check RAM/slot size on every level; and (5) test save, power-cycle, restore, overwrite and interrupted writes. Game data and radio calibration must not be writable through the save path.

A matching DP10 E1 application and a scoped two-image installer are now prepared in `experiments/e1-experiment/`. The host engine started every map in low detail for at least 25 tics; a forced E1M1 exit and intermission advanced to E1M2. The application also changes the title menu to a black screen with a ten-second idle return. These changes are not yet radio-tested and saves remain disabled.
