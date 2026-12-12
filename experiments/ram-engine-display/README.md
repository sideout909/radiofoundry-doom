# Engine-style display pump RAM test

Uses the compact Doom engine's `pump_begin`/`pump_submit`/`pump_end` interface with 320×200 synthetic columns, the DP10 pump scaling adapter, and the ST7735 row output adapter. Draws 10 frames at the previously tested fast clock and reports timer ticks. It uses a 20 KiB BSS framebuffer; the linker bounds the RAM footprint below 0x1a000 and the stack remains at 0x2f000. This is not the Doom engine or an asset test. The lower screen is black because the synthetic test does not draw the HUD. It does not test keypad sharing.

Runs from RAM and does not write flash. With radio off, run `python3 experiments/ram-engine-display/run.py --port /dev/ttyUSB2`, then turn the radio on. Power-cycle to exit. Built but not yet tested on hardware. The timer is expected to run near 84 MHz, not independently calibrated.
