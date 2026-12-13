# RadioFoundry Doom

A work-in-progress Doom port for [RadioFoundry](https://github.com/sideout909/RadioFoundry) radios, starting with the Ruyage DP10. The owner has played through the first two Doom shareware levels and reached E1M3 on the radio using the D-pad and PTT. Other radios will need their own hardware adapters and testing.

## Current status

- The 160×128 color display shows the original shareware title, menu, gameplay and HUD. The keypad backlight works. D-pad controls movement, PTT fires, Select chooses or uses, and Back opens the menu.
- Doom runs from SRAM after a small internal-flash launcher copies it there at power-on. The owner reported performance comparable to the original RAM-loaded build; the first build executing directly from internal flash felt slower. An earlier sound-off RAM measurement was approximately 7–14 FPS. These are observations, not controlled benchmarks.
- Simple PC-speaker-style effects work through the internal speaker. Sound defaults to OFF; LOW and HIGH set its software level, and the physical knob controls volume. Sound reduces FPS. Original digitized effects were tried but reduced performance further; music is not implemented.
- The gameplay display has an FPS counter and an estimated battery-voltage readout. The FPS figure assumes an 84 MHz timer; the voltage uses the DP10 board's existing ADC calibration.
- The nine-map shareware build is installed. The owner reached E1M3 without crashes, saved, rebooted, started a new game, and successfully restored the E1M3 save with the [save-enabled build](experiments/save-experiment/). All nine map starts and an E1M1-to-E1M2 transition also passed host checks; later levels are not yet radio-confirmed.

The initial easiest-skill attempt once returned to the title; its cause is unknown. Later levels, long-term stability, the black menu’s idle return and remaining episode transitions still need radio testing. PTT is a game input; the game does not request RF transmission.

## Experiments and building

The [episode experiment](experiments/e1-experiment/) contains the game-data image; the [save experiment](experiments/save-experiment/) contains the current save-enabled application and its bounded installer; [flash-to-RAM](experiments/hybrid-engine/), [direct flash](experiments/xip-engine/) and [RAM loader](experiments/ram-engine/) document earlier builds. See the [DP10 adapter notes](port/dp10/), [performance investigation](docs/performance/dp10-gameplay.md) and [levels and saves assessment](docs/planning/more-levels-and-saves.md). Earlier diagnostics under `experiments/` are historical, each with its own results and limits.

The build uses a C-SKY CK803S toolchain, Python with `pyserial`, a pinned [DMC100-Doom](third_party/dmc100-doom) engine and locally generated tables. Some scripts also depend on files in the enclosing DP10 development workspace; this is not yet a self-contained build for other radios. Fetch submodules with `git submodule update --init --recursive`. Reviewed installers pin exact binary hashes, so use the source revision and inputs specified by the experiment rather than assuming a newer build will match.

## Layout

`port/dp10/` holds the Doom hardware adapters, `experiments/` contains builds and diagnostics, and `docs/` records design and test results. The other top-level directories retain RadioFoundry's shared platform, drivers, tools and documentation.

## Game data and recovery

Game assets are separate from the engine source and are not distributed here. The episode build requires a locally supplied Doom 1.9 shareware IWAD; additional commercial episodes require appropriately licensed data and additional engine work. The radio's 16 MB data flash may contain settings or calibration. Keep stock firmware, extracted codec material, codeplugs and device backups private, and review each experiment's write range and rollback procedure before installing.

## Acknowledgements

The project builds on RadioFoundry, DMC100-Doom, and the original Doom engine and community work.

## License

The project is based on RadioFoundry and uses DMC100-Doom; source components carry their own licenses. See their repositories and individual source headers. Doom game assets are not covered by the engine's source license.
