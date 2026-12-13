# RAM-only Doom title image

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

This diagnostic displays the original shareware title picture full-screen. It is a static image, not a running Doom engine. It converts the 320×200 TITLEPIC to 80×64 using nearest-neighbor sampling, then scales 2× to 160×128. The 320:200 source is stretched to fit the display. It uses the first PLAYPAL palette. Generated title data and builds are ignored by Git; do not redistribute the generated asset without checking its terms.

Generate locally with `python3 experiments/ram-title/make_title.py /path/to/DOOM1.WAD experiments/ram-title/title_data.h`, then `bash experiments/ram-title/build.sh`. The extractor accepts only the known Doom 1.9 shareware IWAD. The runner requires the exact checked binary hash and size; changing toolchain or source requires review and updating those checks. With radio off, run `python3 experiments/ram-title/run.py --port /dev/ttyUSB2`, then turn on the radio at the prompt. Power-cycle to exit. It sends only ROM RAM-load and start commands. The owner later observed the title on hardware, as recorded below.

Hardware result (2026-12-12): the owner confirmed that the title image appeared, with a little cut off at the bottom. The UART log confirmed all pixels were sent. The source is sampled at rows 0, 3, ... 196, so the last three source rows are not sampled; whether the reported clipping comes from this conversion, the panel, or the title artwork itself has not been established. A framed, vertically inset comparison is needed before changing the display mapping.
