# Pico Sports

Two Pico W boards: a VGA ground station and a handheld MPU6050/joystick controller.
Bowling has a ten-frame game with pin collisions and scoring. Basketball is a
ten-shot challenge; cup pong has ten cups to clear in twenty throws. All three
use the handheld's calibration, motion capture, and joystick controls.

## Layout

- `src/app/`: ground-station entry point, shared state, input, commands, render loop.
- `src/ui/`: menu, settings, and common drawing functions.
- `src/games/`: separate bowling, basketball, and cup pong modules.
  Shared challenge trajectories/scoring are in `toss.c`; `session.c` routes captures.
- `src/controller/`: handheld firmware entry point.
- `src/wireless/`: radio, packet format, ground link, and Wi-Fi configuration.
- `src/drivers/`: MPU6050 and VGA drivers. Keep the original driver/font credits.
- `demos/`: optional wired bowling and throw-collection firmware.
- `archive/`: unfinished IMU plotting code retained for reference.
- `tools/`: USB terminal, data collection, analysis, and model training scripts.
- `tests/`: desktop firmware adapters, regression tests, and screen previews.
- `training/`: saved classifier report. Generated model constants live with bowling.

## Build and flash

With the Pico SDK and toolchain installed:

```sh
cmake -S . -B build_wireless -G Ninja -DPICO_BOARD=pico_w
cmake --build build_wireless --target SPORTS_GROUND SPORTS_CONTROLLER
```

In VS Code, **Compile Project** builds both boards. **Run Project** loads the VGA
board; **Run Wireless Controller** loads the handheld. Connect only the intended
board when using these tasks.

- VGA board: `build_wireless/SPORTS_GROUND.uf2`
- Handheld: `build_wireless/SPORTS_CONTROLLER.uf2`

Hold BOOTSEL while plugging in a board, then copy its UF2 to `RPI-RP2`. Both
boards need power during play. A USB port name identifies a connection, not a
firmware role; check the serial banner before troubleshooting.

Windows build helper: `powershell -File tools/build_wireless.ps1`.

## Desktop checks

Install `tools/requirements.txt`, then run from this directory:

```sh
python3 tests/run_tests.py
python3 tests/preview_bowling.py
python3 tests/preview_collection.py
```

`run_tests.py` builds both native adapters before running the full suite. Native
builds use the same source groups as the firmware in `cmake/sources.cmake`.
Previews go to `build/bowling_ui/` and `build/vga_preview/`. These checks exercise
the production C modules with hardware stubs; they do not measure RF or VGA timing.
Recorded-throw replay is skipped if `data/bowling.csv` is absent.

See [hardware](docs/hardware.md), [game controls](docs/gameplay.md),
[collection and training](docs/collection.md), and [demo builds](demos/README.md).

## Final project report

Open [report/index.html](report/index.html) in a browser for the draft homepage and
required-section outline. See [report editing notes](report/README.md) for
collaboration, asset updates, and submission packaging.
