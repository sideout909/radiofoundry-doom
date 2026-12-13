# DP10 complete shareware episode experiment

This experimental flash-to-RAM game and data pair includes E1M1–E1M9 from the locally supplied Doom 1.9 shareware WAD. The title menu draws on a full black screen; after ten seconds without a supported key press on that menu it closes and returns to TITLEPIC. The existing keypad light, FPS and battery displays, and optional simple effects remain. The packed image contains an empty 64 KiB save file, but the DP10 save functions and flash writer are still disabled: **saving is not available in this build**.

The host converter produced a 2,953,856-byte episode pack. The FAT test image contains the pack and four empty 16 KiB save slots within the existing 4 MiB game region. A host engine built with the matching generated tables started all nine maps in low detail for at least 25 tics. A forced E1M1 exit followed by two fire presses progressed through the intermission into E1M2. This is not a full playthrough and does not verify radio SRAM, display, map progression, sound, or reliability. The converter's E1 profile uses smaller UI assets and can limit simultaneous awake monsters on some high-skill maps; presentation and gameplay can differ from the E1M1-only pack.

The reviewed application is 125,788 bytes, SHA-256 `ae34561a9abfec222ae842c20b4bdd4a9e0bbdb3451216dffdf5d0bbc2786315`. Its matching 4 MiB data image is SHA-256 `7e5b5e2114e4daf8da28eee2ef295aab5105745311ae71b1021bc473431b1d79`. They are locally generated; the WAD and game-data image are private and not in this repository.

With the radio off, install the preprepared private pair:

```sh
python3 port/dp10-doom/experiments/e1-experiment/install.py install --port /dev/ttyUSB2 \
  --directory port/private_install_test/dp10-doom-e1-install-20261212
```

The tool validates the reviewed files and saved old/new pairs, then checks the full current program and existing 4 MiB game region against their known images by sector CRC. If either differs, it stops before writing. It writes only changed sectors in Q128 `0x800000..0xbfffff`, checks them and the complete data region by CRC, writes the matching application at `0xc000..0x2afff`, and checks the complete program and game region again. The bootloader, codec slot and Q128 outside that range are not written. Approximately 740 data sectors differ; this can take a while. The previous 4 MiB game image and complete program are already stored in the private pair. If interrupted after writing begins, keep the radio powered and retain output and backups; ordinary rollback requires a complete matching preflight state.

After verification, power-cycle. Test menu legibility and idle behavior, then finish E1M1 and advance through intermission to E1M2. A normal rollback to the previous single-level build uses the same command with `rollback`. Both program and game data must match the E1 pair for rollback to begin. This install and the nine-level game are not yet tested on the radio.

The locally prepared files can be reconstructed from the previously prepared and checked menu program and data images with the `prepare` action. Avoid publishing WADs, derived pack files or program backups.
