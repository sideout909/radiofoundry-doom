# RAM test: title streamed from external flash

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

Reads the prepared 69,632-byte title image from Q128 offset 0x720000 using the read-only SPI adapter and four-line cache, decodes TITLEPIC in column order into an 80×64 workspace, and draws it scaled to 160×128. Checks the image header before rendering. The program runs from RAM and does not write flash. It is a static title, not Doom gameplay.

On 2026-12-12, the scoped writer installed the title image at 0x720000..0x731000, verified each sector and compared the complete readback. A backup of the overwritten range is kept privately outside this repository. The ROM-loaded test printed its completion marker, and the owner confirmed the title appeared on the display. This verifies the storage, cache, decoder, and display path together for this image; it does not verify the game engine or full WAD.
