# Throw collection and model training

Collection firmware is separate from the running game. Build `MPU6050_IMU` as
described in [demos](../demos/README.md), then flash the wired sensor/VGA board.
It uses the same GP8/9 IMU wiring as the handheld. Do not load it onto the game
pair during play.

From the project root:

```sh
python3 -m pip install -r tools/requirements.txt
python3 tools/collect.py --port PORT --sport bowling
```

Sports: `bowling`, `basketball`, `cup_pong`, `cup_pong_aim`. Category labels are in
`demos/throw_collection/` and `tools/collect.py`. The collector randomizes trial
order, saves accepted rows, and keeps resumable session metadata under `data/`.
Use a consistent sensor grip and record its axes with `--orientation`.

Default trial timing: 3 s countdown, 500 ms pre-hold, 2000 ms motion, 500 ms
post-hold. Sampling is 100 Hz. Keep the sensor still and +Z up for calibration.
Review each trial before accepting it. A good capture has no I2C errors, missed
sample periods, or sensor-range clips. Reject weak or mistimed gestures.

The USB protocol supports `INFO`, `CAL`, `START`, `STOP`, and `DUMP`; the collector
handles framing, timeouts, cancellation, and acceptance. Protocol details live in
`demos/throw_collection/main.c` and `tools/collect.py`. Raw recordings are not part
of the repository.

## Bowling model

```sh
python3 tools/train_bowling.py --csv data/bowling.csv
```

Training writes `src/games/bowling/trained_model.h` and
`training/bowling_model_report.json`. Rebuild the firmware after updating them.
The current model used 49 throws, with 44/49 leave-one-out classifications correct.
This is a small, same-person/session result, not validation across users or grips.

Features: peak acceleration; gyro minima, maxima and integrals; and mean
acceleration on each axis. The classifier produces gesture class, relative power,
and signed hook. The physics mapping remains adjustable game behavior.

`tools/analyze.py` plots and summarizes collection CSVs. Desktop checks:

```sh
python3 tests/preview_collection.py
python3 -m unittest discover -s tests -p test_collection.py
```
