# DP10 ROM-loaded RAM engine

This historical experiment loads the compact Doom engine into RAM over the boot ROM and runs against the E1M1 image at Q128 `0x800000`. It does not program either flash. The owner confirmed the title, controls and playable E1M1; a later flash-to-RAM build let them finish that level. The earlier RAM build was observed around 7–14 FPS with sound off. Direct XIP was reported slower, while flash-to-RAM felt like the RAM build.

The earlier loader is `python3 port/dp10-doom/experiments/ram-engine/run.py --port /dev/ttyUSB2` from the workspace root, with the radio off before starting. It validates a pinned local binary's length and SHA-256. The source and generated headers have since changed for the nine-level candidate, so rebuilding the latest source will not necessarily produce that pinned image; use the matching source revision and local game data. Power-cycle to exit.

Earlier attempts reported `invalid NOR read` and then a missing record-cache allocation; initialization fixes allowed the game to start. The title was centered after the owner reported it was cut off. Simple effects and the physical volume knob later worked; sampled effects cost substantial FPS. The accessory cable can mute the internal speaker and should be removed after loading to hear it.

This runner and binary are an older E1M1-only configuration, not the current nine-map installer. For the latest candidate see [episode experiment](../e1-experiment/); saving is not yet enabled.
