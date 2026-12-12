# DP10 RAM animated rendering benchmark

Renders 40 synthetic moving frames in a centered 96×72 window, computing RGB565 pixels a row at a time and sending them to the panel. This is a display and simple rendering benchmark, not a Doom engine or representative Doom workload. Reports elapsed timer ticks; the assumed timer rate is 24 MHz and remains to be verified. No input is read.

Build with `bash experiments/ram-render-benchmark/build.sh`, optionally setting `CSKY_PREFIX` to the C-SKY toolchain prefix. The loader requires the exact checked binary size and hash. With the radio off and cable attached, run `python3 experiments/ram-render-benchmark/run.py --port /dev/ttyUSB1`, then turn it on at the prompt. It sends ROM RAM-load and start commands only. Power-cycle to return to installed firmware. Serial logs are ignored by Git.

Built but not yet tested on hardware. RF hardware state is not explicitly established by this diagnostic.
