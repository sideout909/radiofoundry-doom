# RAM external flash cache test

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

Exercises the actual flash-cache implementation against direct SPI reads in a 4 KiB window starting at physical 0x720000. Compares 100-byte reads across boundaries and evictions, checks a repeated hit and out-of-bounds rejection. Does not print flash bytes or send flash write, erase or write-enable commands. Hardware log (2026-12-12): the cache test passed and reported 13 flash line reads. Power-cycle afterward to restore installed firmware.

With radio off, run `python3 experiments/ram-cache-test/run.py --port /dev/ttyUSB2`, then turn it on at the prompt. This is a cache correctness test, not a Doom asset test.
