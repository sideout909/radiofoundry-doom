# Engine-style display pump RAM test

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

Uses the compact Doom engine's `pump_begin`/`pump_submit`/`pump_end` interface with 320×200 synthetic columns, the DP10 pump scaling adapter, and the ST7735 row output adapter. Draws 10 frames at the previously tested fast clock and reports timer ticks. It uses a 20 KiB BSS framebuffer; the linker bounds the RAM footprint below 0x1a000 and the stack remains at 0x2f000. This is not the Doom engine or an asset test. The lower screen is black because the synthetic test does not draw the HUD. It does not test keypad sharing.

Runs from RAM and does not write flash. With radio off, run `python3 experiments/ram-engine-display/run.py --port /dev/ttyUSB2`, then turn the radio on. Power-cycle to exit. It subsequently completed on hardware, as recorded below. The timer is expected to run near 84 MHz, not independently calibrated.

Hardware result (2026-12-12): the diagnostic completed all 10 frames in 45,697,808 timer ticks. At the assumed 84 MHz timer rate this is approximately 18.4 frames/s. This includes synthetic column generation, pump scaling and screen output; it does not measure Doom rendering, asset reads or controls. The serial marker confirms output was sent, but the owner did not separately describe the displayed image.
