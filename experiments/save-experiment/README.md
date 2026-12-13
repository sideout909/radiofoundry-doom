# DP10 save/load experiment

The owner confirmed the nine-level shareware build advanced into E1M2 and subsequently reached E1M3 without crashes. That build reserved `SAVE.DAT` but returned a missing/unusable-save error because the DP10 save implementation was disabled. This candidate links the compact engine's four-slot save/load implementation and adds a synchronous Q128 writer bounded to the preallocated 64 KiB save file. The E1 game data itself does not need rewriting.

For the reviewed episode image, `SAVE.DAT` occupies one contiguous extent at logical `0x3d9000..0x3e8fff`, physical Q128 `0xbd9000..0xbe8fff`. Before every erase or program, the adapter checks both the fixed boundary and that the mounted FAT file still maps to the expected single 64 KiB extent. It only permits 4 KiB erases, splits programming at 256-byte page boundaries, checks write-enable/busy status, refuses impossible 0-to-1 programming, and reads back erased sectors and programmed bytes. It uses the existing shared synchronous SPI bus. Normal settings saves and writes outside this file remain disabled.

Host tests exercise the range checks, page boundaries, rejected writes and simulated flash failures. The upstream host engine saved E1M2 at tic 100, reloaded it, and produced identical state hashes for the next 99 tics; its host save validator accepted the file. These do not validate the C-SKY radio's flash timing, end-to-end save/load, power-loss handling or every level's save size. The game programs a slot's header last and checks its body CRC; interrupting an overwrite may lose that slot. Hardware result (December 13, 2026): the owner reached E1M3 without crashes, saved, rebooted, started a new game and successfully loaded the E1M3 save. Interrupted writes, every slot and every map remain to be checked.

The reviewed 129,200-byte flash-to-RAM application SHA-256 is `87bb385ad15420dc39a1cd74b07e081b387e235149782887f2153e6345bee479`. The installer is specific to the previously verified E1 build, keeps the E1 data in place, checks the complete program and game data by sector CRC, and changes only application sectors `0xc000..0x2bfff`. It saves and verifies a private program before/after pair. No data-flash sectors are written by the installer; subsequent in-game saves write only the reserved file.

With the radio off and the private pairs already prepared:

```sh
python3 port/dp10-doom/experiments/save-experiment/install.py install --port /dev/ttyUSB2 \
  --source port/private_install_test/dp10-doom-e1-install-20261212 \
  --directory port/private_install_test/dp10-doom-saves-20261213
```

Turn on when prompted and power-cycle after verification. Test by entering a level, saving in a slot, moving to an obviously different position, then loading the slot. Also power-cycle and load again. The existing unsaved session cannot be retained across the application update. If the updater fails after a write begins, keep the radio powered and retain the private backups and output.

The same command with `rollback` restores the prior E1 program after an exact program CRC preflight. Rollback does not write data flash or require save sectors to remain blank; saves persist but the prior build cannot use them. Back up saves before installing any different game-data image, because the episode data installers compare or replace the full 4 MiB image.

Rebuild with the matching engine source, E1-generated headers and toolchain, setting `DP10_ENABLE_SAVE=1` and `HYBRID_OUTPUT` to this experiment's `build/`. The first eight bytes of `dmc_build_id` identify save-state compatibility; update them whenever a change affects the saved state or RAM layout. The exact pinned hash applies only to this reviewed build.
