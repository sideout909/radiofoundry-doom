# DP10 flash-to-RAM Doom experiment

This experimental application boots from internal program flash at `0x0300c000`, copies a separately linked Doom application to SRAM `0x10000`, then transfers control to it. After that the entire game executes from RAM. The game keeps the RadioFoundry startup splash, on-screen FPS and battery-voltage meters, sound-off default, and the previously tested DP10 audio and input paths. The keypad LEDs use the DP10 RadioFoundry port's PWM1/A16 configuration (50% duty); the owner confirmed that the keypad lights up in the hybrid Doom build.

The owner reported that this build returned to the feel of the earlier RAM-loaded build, and completed E1M1. This is not a controlled benchmark: startup, code placement and keypad light also differ. It is a flash-installed application and replaces normal radio functions until restored.

The reviewed hybrid application is 125,320 bytes, SHA-256 `b6e40a8e87ce07a46a7bdf219fa60e0d9cf2ec6d44d5e928c9d7c5659a080ddb`. Its embedded RAM payload is 125,252 bytes at image offset `0x44`; the application sectors are `0xc000..0x2b000` (exclusive). It does not contain the Doom WAD. Boot copy, keypad light and E1M1 gameplay were confirmed by the owner; later maps and long-term stability remain to be tested.

The command below describes the original build. The source has since changed, so a current rebuild will not match the historical installer hash; use the matching revision and generated data:

```sh
DMC_SOURCE=/tmp/dp10-dmc-doom DMC_GEN=/tmp/dp10-dmc-doom/build/dp10/gen \
  CSKY_PREFIX="$PWD/tools/csky-toolchain/bin/csky-elf" \
  bash port/dp10-doom/experiments/hybrid-engine/build.sh
```

## Install over the verified first XIP build

`prepare` reads the existing private XIP backup pair, verifies its hashes, then constructs and saves a separate private hybrid before/after pair. The install checks that the radio's entire program matches that XIP before image by sector CRC before it writes anything; writes only changed application sectors, each verified by the stub; and verifies the entire resulting program by sector CRC. It does not write data flash. No fresh byte dump is taken because the existing XIP image is already backed up. If the complete program differs, installation stops before writing.

```sh
python3 port/dp10-doom/experiments/hybrid-engine/install.py prepare \
  --source port/private_install_test/dp10-doom-xip-before-20261212 \
  --directory port/private_install_test/dp10-doom-hybrid-20261212
```

With the radio off:

```sh
python3 port/dp10-doom/experiments/hybrid-engine/install.py install --port /dev/ttyUSB2 \
  --directory port/private_install_test/dp10-doom-hybrid-20261212
```

Turn on when prompted. After verification, power-cycle to boot. Retain both backup directories privately. Roll back to the first XIP Doom build with the same command using `rollback`; to return to the original radio program, then follow the rollback in the first XIP experiment using its own original backup directory. If writing is interrupted, retain power and the output for diagnosis; ordinary rollback requires a complete preflight match.
