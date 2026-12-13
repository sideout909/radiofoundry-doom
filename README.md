# RadioFoundry Doom

**Doom on a handheld radio.** A work-in-progress port for [RadioFoundry](https://github.com/sideout909/RadioFoundry) devices, starting with the Ruyage DP10.

![Illustration of a Ruyage DP10 radio displaying simulated retro shooter gameplay](docs/assets/dp10-doom-hero.png)

*Illustration based on the DP10 flasher artwork; the screen shows simulated gameplay.*

## It runs!

The DP10 boots Doom from internal flash into RAM, displays the original shareware title, and plays levels from the first episode using the radio's own controls. On hardware, the owner has reached **E1M3 without crashes** and successfully restored a save after rebooting and starting a new game. The nine shareware maps have also started in host tests; the later levels still need radio playthroughs.

| | DP10 status |
| --- | --- |
| Display | 160 × 128 color, with an FPS counter and estimated battery voltage |
| Controls | D-pad for movement, PTT to fire, Select to choose/use, Back for the menu |
| Storage | Game data on the radio's 16 MB external flash; four save slots |
| Sound | Optional simple PC-speaker-style effects, controlled by the volume knob |
| Performance | Around 7–14 FPS observed in the earlier RAM build with sound off |

The keypad backlight works. Sound reduces FPS, and music is not implemented. Digitized sound effects were tested but were slower than the simple effects. The FPS meter assumes an 84 MHz timer; the reported figure is an observation, not a controlled benchmark. PTT is used as an input and the game does not request RF transmission.

## How it boots

The radio starts a small application from internal flash. That launcher copies the game into SRAM before running it. The first build that executed the game directly from internal flash worked but felt slower; the flash-to-RAM build returned to the earlier RAM-build feel. See the [performance investigation](docs/performance/dp10-gameplay.md) for measurements and open questions.

## Try it or help build it

This is an **experimental, device-specific port**, not a drop-in RadioFoundry release. The checked installers depend on locally generated files and exact image hashes.

- [Current save-enabled build and installer](experiments/save-experiment/)
- [Nine-level shareware data and installer](experiments/e1-experiment/)
- [DP10 hardware adapters](port/dp10/)
- [All experiments and hardware results](experiments/)
- [More levels and saving notes](docs/planning/more-levels-and-saves.md)

The build uses a C-SKY CK803S toolchain, Python with `pyserial`, a pinned [DMC100-Doom](third_party/dmc100-doom) engine and locally generated tables. Some scripts also depend on the enclosing DP10 development workspace; building for other radios will require their own hardware adapters and testing. Fetch submodules with:

```sh
git submodule update --init --recursive
```

## Game data and recovery

Game assets are separate from engine source and are not distributed here. The episode build requires a locally supplied Doom 1.9 shareware IWAD. Additional commercial episodes require appropriately licensed data and more engine work.

The radio's 16 MB data flash may contain settings or calibration. Review each experiment's write range and rollback procedure before installing, and keep stock firmware, extracted codec material, codeplugs and device backups private.

## Layout

`port/dp10/` contains the Doom hardware adapters, `experiments/` contains builds and diagnostics, and `docs/` records design and test results. Other top-level directories retain RadioFoundry's shared platform, drivers, tools and documentation.

## Acknowledgements

RadioFoundry Doom builds on RadioFoundry, DMC100-Doom, the original Doom engine and community work. The hero illustration uses the DP10 flasher artwork as its device reference.

## License

Source components carry their own licenses; see their repositories and individual source headers. Doom game assets are not covered by the engine's source license.
