# Doom on the Ruyage DP10

A work-in-progress port of the original Doom experience to the Ruyage DP10 handheld radio. The goal is to show the original title screen, play the first level on the radio's full-color display, and use the D-pad and PTT as game controls.

**Status: experimental RAM-loaded gameplay.** The menu and E1M1 have started on the radio; controls, stability, and performance still need testing. A new experimental sound-effects and FPS-meter build is awaiting hardware testing.

## What works

- The 160×128 display shows the original Doom shareware title image, streamed from the radio's 16 MB data-flash chip.
- The D-pad and PTT work while the screen is updating. PTT is used as an input in the test; the test does not request transmission.
- A full-screen synthetic animation rendered at 80×64 and scaled to the display measured approximately 24 fps with the faster clock configuration. Doom performance remains to be measured.
- The compact Doom engine has started the original shareware E1M1 on the radio from RAM. One initial attempt on the easiest skill returned to the title and needs investigation.

See [the hardware experiments](experiments/) for source, build instructions, results and limits. The tests are separate from the installed radio firmware and most load through the boot ROM into RAM. The title-streaming test requires a separately prepared image on data flash.

## Engine direction

The project started from a DP10 branch of [RadioFoundry](https://github.com/sideout909/RadioFoundry). We are investigating [DMC100-Doom](third_party/dmc100-doom), a Doom port built for a microcontroller with little RAM and SPI flash that is not memory-mapped. Its converter produced a 1.38 MB E1M1 pack from the Doom 1.9 shareware WAD, and its host build rendered the level. Connecting that engine to the DP10's C-SKY processor, display, controls and data flash remains in progress.

## Game data

Doom's engine source and game assets have separate licenses. This repository does not include the original Doom WAD or generated game assets. Supply a legally obtained Doom shareware 1.9 WAD locally when building experiments that need it; check the applicable terms before distributing generated assets. Freedoom is an alternative with different levels and artwork.

## Radio data and recovery

The 16 MB data-flash chip also holds radio data, potentially including calibration. The title test has already written a small region of that chip; a private backup of the overwritten sectors and earlier full backups are kept outside this repository. Keep backups, codeplugs, stock firmware and extracted codec material private. The experiments document what they write and what has actually been tested.

## Building

The current hardware experiments use a C-SKY CK803S cross-toolchain and Python with `pyserial`. See each experiment's README for dependencies and commands. The engine submodule can be fetched with:

```sh
git submodule update --init --recursive
```

The radio-specific game build and installer do not exist yet. Don't flash an experiment unless its README identifies it as a reviewed hardware test for your device.

## License and credits

This repository is based on RadioFoundry; the Doom engine and components carry their own licenses. See the upstream repositories and individual source headers for license and attribution details. Game assets are not covered by the engine's source license.
