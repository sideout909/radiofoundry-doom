# Title menu artwork experiment

The upstream compact engine intentionally draws menu pages on a black panel. This DP10 experiment snapshots the already-rendered title/credits page and uses its pixels as the base for the menu compositor, so the artwork remains visible behind menu text as selections change. The change applies on the title/demo screen; the in-game menu retains upstream behavior. It requires another 20 KiB of RAM for the snapshot. The owner tested it: the menu opened, but the artwork made its text difficult to read. The later [episode build](../e1-experiment/) uses a black title-menu screen and a ten-second idle return instead.

This build retains the E1M1-only data and does not enable saves. The reviewed 125,804-byte flash-to-RAM application has SHA-256 `8653ef243015354719685b6eb4b41a10fbde709650634e7f45a70d31904346d8`. This is a historical build: current source has changed and will not match its pinned hash. To reproduce it, use the source revision for this experiment and the same engine and generated data:

```sh
DMC_SOURCE=/tmp/dp10-dmc-doom DMC_GEN=/tmp/dp10-dmc-doom/build/dp10/gen \
  CSKY_PREFIX="$PWD/tools/csky-toolchain/bin/csky-elf" \
  HYBRID_OUTPUT="$PWD/port/dp10-doom/experiments/menu-overlay/build" \
  bash port/dp10-doom/experiments/hybrid-engine/build.sh
```

Prepare a private before/after pair from the installed hybrid build's previously saved backup:

```sh
python3 port/dp10-doom/experiments/menu-overlay/install.py prepare \
  --source port/private_install_test/dp10-doom-hybrid-20261212 \
  --directory port/private_install_test/dp10-doom-menu-20261212
```

With the radio off, install using `python3 port/dp10-doom/experiments/menu-overlay/install.py install --port /dev/ttyUSB2 --directory port/private_install_test/dp10-doom-menu-20261212`. The installer verifies the entire existing program by sector CRC, writes only changed application sectors, and verifies the entire target by CRC. It does not write data flash. Use `rollback` with the same arguments to return to the prior hybrid build. If writing is interrupted, retain power and inspect the output. The owner installed and tested this version, then requested the more legible black background.
