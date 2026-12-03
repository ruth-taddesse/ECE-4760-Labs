# Game controls

The game runs on the VGA board. The handheld supplies joystick input and captured
throws. USB commands are optional; `tools/play_game.py --port PORT` opens a text
terminal. Close Serial Monitor before opening the Python terminal.

## Navigation

Move left/right across menu tiles and up/down between rows. Release a short SW
press to select; hold SW for one second to return to the menu. Basketball and
cup pong are preview screens; SW/Enter returns to the menu.

USB commands: `MENU`, `BACK`, `SETTINGS`, `QUIT`, or `1` through `5` at the menu.
`W`/`S` changes selection; Enter selects. `INFO`, `HELP`, and `DIAG` report status.

## Bowling

1. Select Bowling. Place the controller still with MPU6050 +Z upward.
2. Click SW or send `CAL`. Calibration takes about three seconds.
3. Pick up the controller with the training grip. Move the joystick to position
   the ball, then click SW or send Enter/`THROW`.
4. Follow the cues: three-second countdown, 0.5 s still, two seconds THROW NOW,
   then 0.5 s still. Invalid or stationary captures do not consume a roll.
5. Wait for the ball and pins to finish. Reposition or click SW for the next roll.

A game has ten frames. A strike earns the next two rolls; a spare earns the next
roll. Frame ten grants the appropriate bonus rolls. Rules follow
[USBC scoring](https://bowl.com/keeping-score).

The scorecard uses X, /, and -; `--` means a bonus is unresolved. The total includes
only resolved frames. A second roll keeps the standing pin identities, at their
rack positions. Fallen pins are cleared before that roll.

`NEWGAME` clears the match and cancels capture. At game over, SW/Enter starts a
new game; another press starts the next throw. `SCORE` prints the scorecard.
`REPLAY` replays the stored result without scoring it again. Menu, settings,
calibration, and disconnects preserve accepted rolls. A ground-board reboot
clears the match, tuning, and last throw. Handheld calibration lasts until the
handheld reboots.

`STOP`, `MENU`, `BACK`, `SETTINGS`, and `QUIT` can cancel an active capture.
Duplicate wireless results never score twice. `RESULT` includes the completed
frame/roll, first contacted pin, pins down, resolved score, and game-over flag.

## Tuning

Use `SET name value`; names are case-insensitive. Changes apply to the next roll.
`RESET` restores tuning defaults without resetting the match.

- `start_x`: -1.3 to 1.3; default 0.
- `aim_deg`: -10 to 10; default 0, positive right.
- `speed_gain`: 0.5 to 2; default 1.
- `hook_gain`: 0 to 3; default 1, zero disables curve.
- `friction`: 0 to 1; default 0.12.
- `hook_start`: 0 to 0.9; default 0.10 of lane length.
- `randomness`: 0 to 1; default 0.

The classifier maps gesture features to game power/hook, not measured ball speed
or spin. Rack collisions are a deterministic 2D model with sliding friction and
a knockdown threshold. Pin animation covers three seconds after first contact.
Physics, scoring, classification, rendering, and session integration are separate
files under `src/games/bowling/`.
