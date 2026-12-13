# DP10 Doom internal-flash experiment

This is the first DP10 Doom application linked for XIP at `0x0300c000`, the observed application entry of the original DP10 bootloader. The clock initializer is copied to RAM before changing flash timing; the Doom engine executes from internal program flash. The existing E1M1 game-data image remains at Q128 `0x800000`. On startup the application displays the RadioFoundry splash and starts Doom. Sound defaults to OFF; Options > Sound cycles OFF, LOW and HIGH. The voltage in the upper left uses the DP10 board's ADC2 calibration (measured on one radio); the FPS counter remains upper right. The owner confirmed this XIP build boots and runs Doom on the radio, but reported slower performance than the RAM build. No XIP FPS number, battery-voltage accuracy, or detailed sound comparison has been reported.

The checked application is 125,208 bytes, SHA-256 `196090d74a4c70eea7a2c00ddd62567bd86193ff20e74e248be0cd5d0c00ac6c`. It is generated locally at `experiments/dmc-engine/build-xip/engine.bin` and is not committed. This is a historical pinned image; the current source has changed, so reproduce it from its matching revision. Its original build command from the workspace root was:

```sh
DP10_LINK_MODE=xip DMC_SOURCE=/tmp/dp10-dmc-doom DMC_GEN=/tmp/dp10-dmc-doom/build/dp10/gen \
  CSKY_PREFIX="$PWD/tools/csky-toolchain/bin/csky-elf" \
  bash port/dp10-doom/experiments/dmc-engine/build-ram-engine.sh
```

The application replaces program flash sectors `0xc000..0x2b000` (exclusive end), preserving the bootloader, codec slot, rest of program flash, and all data flash. `install.py` checks the reviewed application and original bootloader hash and program-flash JEDEC ID; reads the entire 1 MiB program twice in checked 256-byte requests; stores a private pre-image and target with hashes; preflights the current complete program; writes changed application sectors with sector CRC checks; then checks the entire program by CRC and byte readback. This takes time. Recovery requires the private backup directory. Do not commit or distribute these images. If an interrupted write leaves neither image installed, ordinary rollback refuses it; keep the radio powered and investigate the stub state.

From the workspace root, with radio off and `/dev/ttyUSB2` connected:

```sh
python3 port/dp10-doom/experiments/xip-engine/install.py install --port /dev/ttyUSB2 \
  --directory port/private_install_test/dp10-doom-xip-before-20261212
```

Turn the radio on at the prompt. After full verification, power-cycle to boot the XIP build. Compare FPS in the same location with sound OFF and HIGH; unplug the accessory cable to hear the internal speaker. This build is not a normal radio application and does not provide radio functions.

Restore the exact previous program with radio off:

```sh
python3 port/dp10-doom/experiments/xip-engine/install.py rollback --port /dev/ttyUSB2 \
  --directory port/private_install_test/dp10-doom-xip-before-20261212
```

The rollback requires the complete current program to match the installed target, writes the saved application sectors and verifies the complete program. ROM entry on this device uses the programming cable independently of the installed application; retain an existing full program backup as well. Hardware result: after an interrupted rollback verification, the owner successfully installed the XIP application with the resume path and confirmed that Doom runs. The owner reported that it runs slower than the RAM build. The cause has not been measured. The host simulator exercises backup, exact application bounds, preflight refusal, interrupted-write resume and restoration.

To resume an install using an existing valid backup without another full byte readback, use `resume --fresh` with the same `--port` and `--directory` after turning the radio off; the tool verifies the preserved regions before writing and checks the complete program by sector CRC afterward. If the previously loaded stub is still running, use `resume` without `--fresh`.
