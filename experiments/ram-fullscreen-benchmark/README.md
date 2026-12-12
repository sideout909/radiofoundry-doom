# Full-screen scaled rendering benchmark

Renders 20 synthetic moving frames into an 80×64 indexed framebuffer, scales each pixel 2×, and sends all 160×128 pixels to the screen. Reports timer ticks, assuming a 24 MHz timer; this is not Doom and does not measure game logic or flash asset access. Serial and display are based on the existing RAM diagnostic. Hardware test pending. Runs from RAM; does not write flash. With radio off, run `python3 experiments/ram-fullscreen-benchmark/run.py --port /dev/ttyUSB2`, then turn the radio on. Power-cycle to exit.
