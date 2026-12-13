# Private title flash image preparation

`make_image.py` extracts the first PLAYPAL palette and original TITLEPIC from a known Doom 1.9 shareware IWAD into a 69,632-byte sector-padded test image. The fixed little-endian header is eight-byte `DP10TITL`, version 1, then palette offset/length and patch offset/length as four 32-bit words. Palette starts at 28, patch at 796. The locally generated image's SHA-256 is `5c6b34ac036ba4a2aaed9d7ee21db5d3226538829645cbfeb14fc1e79303b6a2`. The image is generated locally and is not committed.

Host verification: `title-stream/test.c` successfully decodes the patch at image offset 796 through the cache and compares all pixels against the previously tested RAM title reference. This file is not a WAD, and this test image is for streaming title work only, not the playable game.

The DP10-scoped `write_title.py` writes 17 sectors at `0x720000..0x731000`. It validates the image and JEDEC ID, reads the destination twice, saves a private backup, verifies each written sector and compares a full readback. The range overlaps normal radio data; retain private backups and review the historical write range before use.

Hardware result, 2026-12-12: the scoped writer completed all 17 sectors and the entire image matched readback. The prior contents were read twice and saved in a private backup outside this repository. The owner subsequently confirmed the title appeared using the RAM flash-title test.
