# Shareware E1M1 asset measurement

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

`e1m1_subset.py INPUT OUTPUT` accepts the original version 1.9 shareware IWAD by MD5 and creates a local experimental IWAD with maps E1M2–E1M9 removed. It retains E1M1, TITLEPIC, and all shared assets, menus, sounds, music, demos and other lumps. The script verifies the expected map layout and input bounds. It does not modify the original. The output is a derived game-data file, not committed here; check applicable terms before redistributing it.

Measured on the 4,196,020-byte shareware IWAD (MD5 f0cefca49926d00903cf57551d901abe): resulting WAD 3,401,949 bytes; E1M1 map lumps total 55,714 bytes; removing other eight maps saves 794,071 bytes including directory entries. As a size comparison only, gzip -9 produces 1,466,405 bytes. This is not an on-device format: Doom cannot randomly access a gzip stream as a WAD, and RAM or random-access compression would be needed. The upstream WHX converter is a separate format and has not been tested on the reduced IWAD.

The title lump and E1M1 map are present, and E1M2 is absent. This is not yet verified in a Doom engine: other initialization paths may require missing maps, and retained shared assets may be unnecessary. Removing sound and unneeded resources could reduce storage further but needs engine-aware dependency tracing and testing. No files were sent to the radio.
