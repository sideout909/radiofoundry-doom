# Private title flash image preparation

`make_image.py` extracts the first PLAYPAL palette and original TITLEPIC from a known Doom 1.9 shareware IWAD into a 69,632-byte sector-padded test image. The fixed little-endian header is eight-byte `DP10TITL`, version 1, then palette offset/length and patch offset/length as four 32-bit words. Palette starts at 28, patch at 796. The locally generated image's SHA-256 is `5c6b34ac036ba4a2aaed9d7ee21db5d3226538829645cbfeb14fc1e79303b6a2`. The image is generated locally and is not committed.

Host verification: `title-stream/test.c` successfully decodes the patch at image offset 796 through the cache and compares all pixels against the previously tested RAM title reference. This file is not a WAD, and this test image is for streaming title work only, not the playable game.

No radio flash has been written. The current public stubtool CLI only exposes general Q128 writes for STM32 targets, not DP10. A DP10-specific writer, selected physical location, backups, erase/program and full readback validation must be prepared before a hardware test can use this image. The owner authorized overwriting, but the existing private backups should be preserved for calibration and recovery.
