# Doom experiments

The experiments track different stages and hardware configurations. Their image hashes and installers are specific to their original source and private data; they are not interchangeable. The owner uses `/dev/ttyUSB2`.

## Game builds

- [Nine-level shareware episode](e1-experiment/): matching flash-to-RAM application and E1M1–E1M9 data. Host map-start and E1M1-to-E1M2 transition checks passed. The owner confirmed it ran and entered E1M2. Saving is disabled in this build.
- [Save/load candidate](save-experiment/): bounded in-game flash writes and four save slots; the owner reached E1M3 without crashes and restored a save after rebooting and starting a new game.
- [Flash-to-RAM build](hybrid-engine/): the owner confirmed E1M1 gameplay and keypad lighting and completed the first level. The menu experiment below was installed afterward.
- [Title menu artwork experiment](menu-overlay/): the owner reported that text over the artwork was hard to read. The episode candidate replaces it with a black background and a 10-second idle return.
- [Direct internal-flash XIP](xip-engine/): boots Doom, but the owner reported slower gameplay than RAM execution.
- [ROM-loaded RAM game](ram-engine/): earlier playable E1M1 test that does not program flash.

## Data and sound

- [E1M1 game data image](game-flash-image/): historical 4 MiB image, installed and verified before the episode candidate.
- [Title data image](title-flash-image/) and [title stream](title-stream/): original title decoding and read-only flash tests.
- [Digitized sound](digital-sound/): tested single-channel original effects, reported at 3–5 FPS and replaced with simpler effects for now.
- [WAD audit](wad-audit/) and [WAD flash reader](wad-flash-reader/): early size and access investigations.

## Hardware and engine bring-up

The `ram-*` folders contain individual screen, controls, clock and flash diagnostics, each with its own hardware results. [Engine audit](engine-audit/) and [compact-engine work](dmc-engine/) retain early build/link notes; [flash cache](flash-cache/) documents a read-only cache. These are historical measurements, not performance claims for the current game.

See the [project README](../README.md), [DP10 adapters](../port/dp10/), [performance investigation](../docs/performance/dp10-gameplay.md) and [levels and saving assessment](../docs/planning/more-levels-and-saves.md).
