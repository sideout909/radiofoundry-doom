# RAM-only external flash speed test

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

Uses the existing DP10 read-only SPI probe setup and reads 4096 bytes at physical 0x720000 twice: in 16-byte and 64-byte transactions. Prints elapsed timer ticks and FNV-1a checksums, not raw flash contents. The two checksums should match. Timing includes software polling and checksum calculation and uses the ROM-clock timer assumed to run at 24 MHz; verify the clock separately. Sequential small reads are a basic proxy, not a complete Doom workload or random-access benchmark. No write-enable, program or erase commands are sent. SPI access may change peripheral configuration until power-cycle. No claim is made about existing contents or their privacy.

Build `bash experiments/ram-flash-speed/build.sh`; set CSKY_PREFIX for the toolchain as needed. With the radio off, run `python3 experiments/ram-flash-speed/run.py --port /dev/ttyUSB2` and turn on at the prompt. Power-cycle after completion. The image has built but has not been hardware tested. The runner checks an exact image hash and size.

Hardware log (2026-12-12): the 16-byte and 64-byte chunk tests reported matching hash `34e76dc5` and timer ticks `0x12e415` and `0x104120`, respectively. This is a diagnostic read comparison, not a game benchmark.
