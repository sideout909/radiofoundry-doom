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

After verification, power-cycle. Test menu legibility and idle behavior, then finish E1M1 and advance through intermission to E1M2. A normal rollback to the previous single-level build uses the same command with `rollback`. Both program and game data must match the E1 pair for rollback to begin. Hardware result (December 13, 2026): the owner confirmed the build ran and the transition into E1M2 worked. Attempting to save reported an unusable save file, as expected for this build; the subsequent [save-enabled build](../save-experiment/) was installed, and the owner reached E1M3 without crashes and restored an E1M3 save after rebooting and starting a new game.

The locally prepared files can be reconstructed from the previously prepared and checked menu program and data images with the `prepare` action. Avoid publishing WADs, derived pack files or program backups.

## Rebuilding and preparing

This owner-specific installer pins the exact application, game-data images and prior full-program hash. The private backup directory and WAD are not included in the public repository. Reproduction requires the pinned DMC100-Doom checkout, a matching shareware IWAD, the C-SKY toolchain and the enclosing DP10 clock sources. Convert with the engine's `tools.conv` using `--packs E1 all`, build the FAT image with `tests/host/mknor.py` and a 65,536-byte all-`0xff` save file, then build the flash-to-RAM application with `DMC_GEN` pointing to those generated headers and `HYBRID_OUTPUT` set to this experiment's `build/` directory. The exact commands and memory assumptions should be checked against the pinned engine revision.

The `prepare` action requires `--source` pointing to the previously verified menu-build backup directory, `--old-data` to the verified E1M1 image, `--new-data` to the new E1 image, and `--directory` naming a new private directory. It validates hashes and saves all four before/after images before installation. A different device, toolchain or game-data conversion will require a separately reviewed build and installer constants.
