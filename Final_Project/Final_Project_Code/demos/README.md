# Optional firmware

These entry points are kept for wired experiments and data collection. The running
Pico W game is in `src/app/`; the handheld entry point is `src/controller/main.c`.

- `wired_bowling/main.c`: single-board bowling, local IMU/joystick and USB commands.
- `throw_collection/main.c`: timed IMU capture and VGA collection dashboard.

The wired bowling file is a standalone demo snapshot, not the application's entry
point. Shared physics, preview drawing, and drivers still come from `src/`.

Build in a separate directory. These demos were originally used with Pico 2:

```sh
cmake -S . -B build_demos -G Ninja -DPICO_BOARD=pico2 -DSPORTS_BUILD_DEMOS=ON
cmake --build build_demos --target BOWLING_DEMO MPU6050_IMU
```

UF2s are under `build_demos/demos/`. Demo targets are excluded from the default
build even when enabled. The VS Code collection task configures this directory
and builds only `MPU6050_IMU`.

Use BOOTSEL to load a demo onto its wired test board. Reflash the appropriate
`SPORTS_GROUND` or `SPORTS_CONTROLLER` UF2 before using that board in the wireless
pair again.

The older, unfinished IMU plot is in `archive/imu_scope/`. It references missing
filter variables and is not a build target. Its original author comments remain.
