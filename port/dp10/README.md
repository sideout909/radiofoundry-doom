# DP10 Doom platform adapters

These C-SKY adapters connect the compact engine to the Ruyage DP10. They have run E1M1 on the owner's radio in both ROM-loaded RAM and flash-to-RAM configurations. The owner reached E1M3 without crashes and reported saves working in the nine-map build. These files are board-specific; other radios need their own display, controls, audio, clock and storage integration.

- `startup_dp10.c`, `start.S` and `board_dp10.c` initialize the clock, display, SPI and engine. The [hybrid launcher](../../experiments/hybrid-engine/) copies the RAM-linked game from program flash at power-on. The RadioFoundry splash and A16/PWM1 keypad light work in the owner's hybrid test.
- `display_pump.c` maps the engine's 320×240 logical output into a 160×128 indexed framebuffer, centers 320×200 title pages, and sends affected output rows through `display_st7735.c`. Host tests cover the scaling and partial windows. The new title menu blanks the display before drawing, and its idle timeout returns to the title; this revision still needs radio testing.
- `input_dp10.c`, `input_engine.c`, `i_dp10.c` and `time_dp10.c` scan the shared LCD/keypad pins, debounce inputs, deliver Doom events and provide timer hooks. D-pad, PTT, Select and Back worked in gameplay. Timing and FPS assume an 84 MHz peripheral timer; the timer accumulator must be sampled at least once per wrap.
- `spi_read.c` reads the external Q128; `nor_dp10.c` translates the engine's 4 MiB logical image to physical `0x800000..0xbfffff`. Reads are synchronous. The save-enabled build restricts erase and program to the verified preallocated SAVE.DAT extent.
- `speaker_dp10.c`, `sound_engine.c`, `sound_synth.c` and `volume_dp10.c` provide simple PC-speaker-style effects through the tested speaker path and ADC1 knob. FIFO polling can reduce FPS. `battery_dp10.c` uses the existing DP10 ADC2 voltage scale.
- `resident_overlay.c`, `zone_dp10.c`, `cache_layout.c` and `level_cache.c` implement frontend dispatch, the small startup allocation pool, and checked cache/level-arena placement. The owner reached E1M3 without crashes; later maps and the assumed RAM/stack headroom need broader hardware validation.
- `runtime_dp10.c` makes unsupported services explicit: persistent settings and demos are disabled; saving is enabled in the opt-in save build. `memory_dp10.c` supplies freestanding memory operations.

Source and history for individual tests are under [experiments](../../experiments/). Keep game data, stock firmware, codec material and backups out of the repository.
