# RadioFoundry Doom

A work-in-progress Doom port for RadioFoundry radios, starting with the Ruyage DP10. It shows the original shareware title screen and runs the first level using the radio display, D-pad and PTT. The engine and game-data pipeline are shared; board-specific display, input, audio, clock and storage adapters live under `port/dp10/`. Other radios will need their own adapters and hardware testing.

**Status: playable on the Ruyage DP10 from RAM and internal flash.** The owner confirmed that both builds run; the first internal-flash (XIP) build was noticeably slower than the RAM build. The RAM build reached an observed 7–14 FPS with sound off; no XIP FPS figure has been recorded yet.

## What works

- The 160×128 display shows the original Doom shareware title image, streamed from the radio's 16 MB data-flash chip.
- The D-pad and PTT work while the screen is updating. PTT is used as an input in the test; the test does not request transmission.
- A full-screen synthetic animation rendered at 80×64 and scaled to the display measured approximately 24 fps with the faster clock configuration. This synthetic figure is not a Doom gameplay measurement.
- The compact Doom engine runs the original shareware E1M1 on the radio from RAM and from an internal-flash application. One initial attempt on the easiest skill returned to the title and needs investigation.
- The experimental build has a RadioFoundry startup splash, an FPS meter, an estimated battery-voltage display and optional simple sound effects; sound starts off.

See [the hardware experiments](experiments/) for source, build instructions, results and limits. RAM tests load through the boot ROM without replacing the installed application; the XIP experiment installs Doom in program flash. Game assets are prepared locally and stored separately on data flash.

## Engine direction

The project started from a DP10 branch of [RadioFoundry](https://github.com/sideout909/RadioFoundry). We are investigating [DMC100-Doom](third_party/dmc100-doom), a Doom port built for a microcontroller with little RAM and SPI flash that is not memory-mapped. Its converter produced a 1.38 MB E1M1 pack from the Doom 1.9 shareware WAD, and its host build rendered the level. Connecting that engine to the DP10's C-SKY processor, display, controls and data flash remains in progress.

## Game data

Doom's engine source and game assets have separate licenses. This repository does not include the original Doom WAD or generated game assets. Supply a legally obtained Doom shareware 1.9 WAD locally when building experiments that need it; check the applicable terms before distributing generated assets. Freedoom is an alternative with different levels and artwork.

## Radio data and recovery

The 16 MB data-flash chip also holds radio data, potentially including calibration. The experiments write reserved test regions of that chip; private backups of overwritten sectors and earlier full backups are kept outside this repository. Keep backups, codeplugs, stock firmware and extracted codec material private. The experiments document what they write and what has actually been tested.

## Building

The current hardware experiments use a C-SKY CK803S cross-toolchain and Python with `pyserial`. See each experiment's README for dependencies and commands. The engine submodule can be fetched with:

```sh
git submodule update --init --recursive
```

The first experimental internal-flash installer and rollback procedure are documented in [the DP10 XIP experiment](experiments/xip-engine/). They are specific to the DP10 and require the locally generated engine and private backups.

## License and credits

This repository is based on RadioFoundry; the Doom engine and components carry their own licenses. See the upstream repositories and individual source headers for license and attribution details. Game assets are not covered by the engine's source license.

A new [flash-to-RAM experiment](experiments/hybrid-engine/) boots from internal flash and copies the game to SRAM before starting; it also enables the DP10 keypad LEDs. It is built and awaiting its first hardware test.

An experimental [nine-level shareware episode build](experiments/e1-experiment/) has passed host map-start and E1M1-to-E1M2 transition checks and awaits radio testing. Saving remains disabled.
