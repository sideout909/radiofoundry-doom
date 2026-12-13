# Digitized sound experiment

The earlier experimental RAM engine could play 8 kHz mono shareware Doom effects from a separate pack at Q128 `0xc00000..0xc7ffff`. If the pack header is missing or a sound is unavailable, it falls back to the existing PC-speaker effects. Playback was single-channel; the owner reported 3–5 FPS and poor sound quality. The current RAM engine uses simple effects and does not read this pack. Music is not implemented. ADC1 controls speaker volume; disconnect the accessory cable after the RAM load to hear the internal speaker.

Generate a private pack from the verified shareware IWAD and the generated `info.c` used to build the engine:

```sh
python3 port/dp10-doom/experiments/digital-sound/make_pack.py \
  --wad port/private_install_test/dp10-doom-work/dp10-doom1.wad \
  --engine-info /tmp/dp10-dmc-doom/build/dp10/gen/info.c \
  --output port/private_install_test/dp10-doom-work/sound-pack.bin
```

The installer accepts only the reviewed pack SHA-256. It reads the 512 KiB destination twice, checks each sector's CRC, saves a private backup, writes changed sectors, and verifies a full readback. It does not write program flash. The reserved range overwrites whatever data was previously there. Never commit the WAD, generated sample pack, or backups.

```sh
python3 port/dp10-doom/experiments/digital-sound/write_sound.py --port /dev/ttyUSB2 \
  --image port/private_install_test/dp10-doom-work/sound-pack.bin \
  --backup-dir port/private_install_test/dp10-doom-sound-before-NEW
```

Use a new backup directory for each attempt. Then power-cycle and load the RAM engine with `python3 port/dp10-doom/experiments/ram-engine/run.py --port /dev/ttyUSB2`.
