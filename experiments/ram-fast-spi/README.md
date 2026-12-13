# Fast-clock Q128 read check

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

Runs the tested fast-clock initialization and reads the first 4 KiB of the installed title image twice via the actual `spi_read.c` adapter, once at SPI divider 8 and once at divider 32. Both FNV-1a hashes must match the locally generated title-image hash `0xb9a50ab4`. This checks fast-clock reads at two speeds; it does not validate the full chip or measure game performance. It runs from RAM, sends no flash writes, and changes clock/SPI state until power-cycle.

Run with the radio off: `python3 experiments/ram-fast-spi/run.py --port /dev/ttyUSB2`, then turn it on at the prompt. If it hangs or fails, power-cycle and retain the log. Hardware result: passed on 2026-12-12; both divider reads matched the expected hash.
