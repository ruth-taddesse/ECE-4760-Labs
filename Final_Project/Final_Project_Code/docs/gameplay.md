> Current wireless controls (protocol v3): use the red button on controller GP14.
> Hold it while throwing; release finishes the capture. There is no countdown or
> pre/post still period. Historical countdown descriptions below are superseded.
> Click red to select menus or start calibration. Keep still for calibration.
> In a ready game, joystick UP + red returns to the menu (or Settings in tuning).
> In menus/review, holding red for one second still navigates back. GP28 is unused.

# Game controls

The game runs on the VGA board. The handheld supplies joystick input and captured
throws. USB commands are optional; `tools/play_game.py --port PORT` opens a text
terminal. Close Serial Monitor before opening the Python terminal.

## Navigation

Move left/right across menu tiles and up/down between rows. Release a short SW
press to select; hold SW for one second to return to the menu. In a game, short
SW calibrates if needed, then captures a throw. Enter/`THROW` also captures;
use `CAL` first if the controller is not calibrated.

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

The top-down wooden pin deck beside the lane shows white standing pins with red
centers. Its boards and gutters match the main alley. Fallen pins disappear,
leaving small black spots and a down/remaining
count underneath. It follows knockdowns during playback and holds the final
result until you set up the next throw, even when scoring has reset the next rack.

`NEWGAME` clears the match and cancels capture. At game over, SW/Enter starts a
new game; another press starts the next throw. `SCORE` prints the scorecard.
`REPLAY` replays the stored result without scoring it again. Menu, settings,
calibration, and disconnects preserve accepted rolls. A ground-board reboot
clears the match, tuning, and last throw. Handheld calibration lasts until the
handheld reboots.

`STOP`, `MENU`, `BACK`, `SETTINGS`, and `QUIT` can cancel an active capture.
Duplicate wireless results never score twice. `RESULT` includes the completed
frame/roll, first contacted pin, pins down, resolved score, and game-over flag.

## Basketball

Select Basketball for a single-player ten-shot challenge from a fixed shooting
spot. Every made basket earns two points, for a maximum of twenty. Move the
joystick left/right to aim the crosshair across the hoop, then press SW to capture
your shooting gesture. Follow the same countdown and still/motion cues as bowling.

Medium throw strength (power about 0.5) reaches the hoop when aimed at its center.
Weaker and stronger gestures change the arc; sideways motion adds lateral error.
The ball can rebound from the rim, backboard, and court. A basket counts only
when the ball descends through the hoop opening with room for its radius.

Wait for playback to finish before shooting or adjusting aim. The score updates
on screen when the animation ends. After ten valid captures, SW/Enter starts a
new challenge; another press captures the first shot. `NEWGAME` resets basketball
without leaving the screen; `SCORE` prints its points and attempts.

## Cup Pong

Select Cup Pong to clear ten cups in at most twenty valid throws. Left/right aims
across the table; up/down moves the target farther/nearer. The starting marker
targets the single nearest cup. Medium strength reaches the marker; actual
strength changes range and sideways motion changes lateral placement.

The camera crops the near edge of a narrower table, with a tightly packed rack
at the far end. Cup positions, aiming depth, and tabletop bounce limits use the
same layout as the drawing.

The ball follows an arc, can bounce on the tabletop, and can rebound from cup
rims and sides. A cup counts only when the descending ball fits inside its
opening. Bounced shots can count. A successful cup disappears after playback;
already removed cups cannot score again. Each cup is worth one cleared cup.

Clear the rack to win, or use all twenty throws to end the challenge. After
playback, SW/Enter starts a new rack; `NEWGAME` also resets it. `SCORE` prints
cleared cups, attempts, remaining cups, and whether the challenge is over.

Both challenges preserve progress when opening the menu/settings, recalibrating,
or reconnecting. Invalid captures consume no attempt. Re-entering a game clears
its last animation while preserving its score. A ground reboot clears progress.
The existing controller power/hook estimates drive deterministic arcade models
in `src/games/toss.c`; these are initial gameplay mappings, not calibrated
basketball or cup-pong measurements. No controller packet changes are required.
Bowling `SET`, `RESET`, and `REPLAY` commands are unavailable on these two screens.
The optional wired demo retains its basketball/cup-pong scene previews.

## Tuning

Use `SET name value`; names are case-insensitive. Changes apply to the next roll.
`RESET` restores tuning defaults without resetting the match.

- `start_x`: -0.765 to 0.765; default 0.
- `aim_deg`: -10 to 10; default 0, positive right.
- `speed_gain`: 0.5 to 2; default 1.
- `hook_gain`: 0 to 3; default 1, zero disables curve.
- `friction`: 0 to 1; default 0.12.
- `hook_start`: 0 to 15 lane-distance units; default 9, adjustable in 0.5 steps.
- `randomness`: 0 to 1; default 0.

The classifier maps gesture features to game power/hook, not measured ball speed
or spin. Rack collisions are a deterministic 2D model with sliding friction and
a knockdown threshold. Pin animation covers three seconds after first contact.
Physics, scoring, classification, rendering, and session integration are separate
files under `src/games/bowling/`.

The lane uses arcade simulation units: 18 long and 1.96 wide, with the head pin
16.2 units from release (previously 5.7). The longer travel makes aim and hook
matter more; power still sets initial speed to 3?6 units/s at speed_gain=1.
Hook acceleration peaks at 0.65 * classified hook * hook_gain during a smooth
4-unit hook phase, then returns to zero for straight roll at the acquired angle.
At hook_start=9 the hook phase spans marks 9 to 13; the current default is 9.5. This controls force
onset, not an automatic return to center: aim, speed, and hook sign/strength
determine the actual turning point. Zero hook or zero hook_gain gives no change.
The fixed approach camera and pins use the same perspective as the ball.
This is a gameplay model, not a regulation-dimension physical simulation.
Camera constants are at the top of src/games/bowling/view.c; lane dimensions
are in bowling.h. This change only requires updating SPORTS_GROUND.uf2.

The 7 and 10 pin outer edges sit 0.025 units inside the gutters. Lane artwork,
gutter detection, and starting-position limits share the narrowed lane width.

## Wireless bowling tuning view

Open Settings from the menu, select Bowling, then press SW. Alternatively send
`TUNE` over the ground station USB terminal. This uses the existing wireless
controller firmware; flash only the updated `build_wireless/SPORTS_GROUND.uf2`.

The top-down plot uses the current 18 x 1.96 lane and the same full-rack physics
as normal bowling. Its lateral display scale is enlarged 4x for readability;
physics coordinates and gutter limits are unchanged. Blue is the complete ball
path, white marks pins, red marks the first hit pin and the path endpoint.

- Up/down selects one of the seven parameters; left/right changes its value.
  The selected row shows its step and allowed range. Hold a direction to repeat.
- Short SW calibrates if needed, otherwise starts the wireless countdown/capture.
  Keep still during calibration and follow the HOLD STILL / THROW NOW cues.
- Once a throw is captured, edits immediately recompute its full trajectory using
  the same throw and random seed. No extra gesture is needed for each comparison.
- Hold SW to return to Settings. BACK does the same over USB.
- `SET name value`, `RESET`, and `REPLAY` also recompute in the tuning view.
  Edits are locked during calibration/countdown/recording.

Tuning never changes match scores or standing pins. Each tuning shot uses a full
rack. Exiting clears the tuning trajectory and preserves the match and parameter
values. Parameters carry into normal bowling but reset when the ground station
reboots. This screen does not save a CSV or persist tuning to flash.

## Collect 20 wireless training throws

Flash **both** current wireless UF2 files (protocol v2). Connect the ground station
USB to the PC and close Serial Monitor. From the project directory run:

```powershell
& ./.venv/Scripts/python.exe tools/collect_bowling_wireless.py --port COM6
```

Replace COM6 with the ground station's actual port. The logger opens collection
on VGA automatically. You can also enter Settings > Bowling, scroll below the
seven parameters to **COLLECT SAMPLES (20)** and press SW, then start the logger.

There are four accepted samples per category: straight slow, straight normal,
straight fast, hook left, hook right. The requested category is displayed before
capture. SW calibrates if necessary, otherwise starts the usual countdown.

After capture, use up/down to scroll through Label, Desired power, Desired hook,
Start position, Aim angle, Speed gain, Hook gain, Friction, Hook start, Randomness,
SAVE, RETRY, and SKIP. Left/right edits the selected parameter; power changes in 0.05 steps
from 0 to 1, hook in 0.05 steps from -1 (left) to +1 (right). The complete path
updates immediately. Select SAVE and press SW to approve. The next sample starts
only after the logger confirms the file is on disk. A full category cannot accept
a fifth sample. Retry captures again; Skip moves to another unfinished category
without accepting the sample. Hold SW exits, except while waiting for disk save.

All seven original tuning parameters are editable during review, including aim
angle in 0.25-degree steps. Every edit recalculates the same throw with the same
seed. Each CSV records the settings actually used for that sample. Randomness
defaults to zero but is editable. Targets describe your intended result, not measured
ball motion. Predictions are retained separately from your labels/targets.

Files are saved under `data/bowling_wireless/`:
- `samples/<sample_id>.csv`: one atomic file per accepted throw, with every
  time-stamped, bias-corrected, training-frame accelerometer/gyro reading. Each row
  includes phase, requested/confirmed/predicted label IDs, predicted and desired
  power/hook, confidence, seed, lane settings, and the 13 classifier features.
- `summary.csv`: one row per saved throw, rebuilt from those sample files.

Label IDs 0..4 correspond to the five categories above. Sensor units are m/s2 and
rad/s. The controller's current (-X,-Y,+Z) remapping is applied before transfer.
These are corrected samples, not raw MPU register counts. The older training CSVs
are not modified, and this does not automatically retrain or deploy a model.

Restart the same command/folder to resume accepted counts and restore the most recently saved throw's settings.
Duplicate save acknowledgements do not count twice. Incomplete radio captures must
be retried; reconnecting does not silently accept them. A ground reboot can lose
an unsaved sample, but accepted CSV files remain on the PC. Use
`--output data/bowling_wireless_session2` for a new balanced session.

New sample CSVs identify `hook_start_units=lane_distance`. The logger converts
older fractional hook_start values to distance when restoring old sessions.

## Model trained from the first wireless session

Run `.venv/Scripts/python.exe tools/train_wireless_bowling.py` to regenerate
`trained_model.h` and `training/bowling_wireless_model_report.json` from the
20 authoritative per-throw CSVs. Each CSV is checked for completeness and feature
agreement. Classification uses standardized class centers. Power/hook use three
nearby recorded gestures, with reviewed targets normalized to speed gain 1 and
hook gain 2.5. Ground defaults are now hook gain 2.5 and hook start 9.5.

Leave-one-throw-out classification: 9/20 (45%). The old saved predictions matched
5/20 labels (25%); this is a descriptive comparison, not independent-user validation.
Held-out target mean absolute errors: power 0.092, hook 0.214, aim 1.206 degrees.
Aim prediction was worse than a constant baseline (0.743 degrees), so automatic
aim is not enabled. Power/hook improvement over constant baselines is slight.
Aim remains adjustable manually. Individual friction/hook-start edits remain in
the CSV but are not learned as gesture properties. Treat this as experimental;
more varied and consistently labeled throws are needed. Flash both wireless boards
to use this model and the matching default gains. Calibration is required afterward.

## Deterministic pin carry revision

Research: [USBC pin-carry study](https://images.bowl.com/bowl/media/legacy/uploadedfiles/Equipment_Specs/Information/pinCarryStudy(1).pdf),
[USBC ball-motion guidance](https://bowl.com/coaching/advanced/), and
[USBC equipment specifications](https://bowl.com/equipment-specifications).
The study describes a solid right pocket strike with the ball contacting 1, 3,
5 and 9; the other pins depend on pin-to-pin contacts. Entry angle and deflection
change those contacts. A center hit can split, but real center hits are not
universally splits and pocket hits are not universally strikes.

The planar simulation now uses ball/pin diameter ratios 8.5/4.766 inches for
12-inch rack spacing, a 6.8 kg ball and 1.59 kg pins. Pin-pin restitution uses
0.67 as a nominal reference; ball contact restitution is 0.45. Tipping uses a
0.35 simulation-unit impact-velocity threshold. Fallen pins project as oriented
capsules, gradually extending along their fall direction over 0.18 seconds,
rather than suddenly becoming oversized discs. Fallen bodies are 0.16 wide
with 0.60-long axes; sliding drag is 0.8 units/s2. These are bounded gameplay
approximations, not measured 3D rigid-body calibration. No split/strike lookup,
extra random carry, or forced knockdown masks are used. Airborne pins, sideboard
rebounds, pin angular inertia and evolving lane oil are not modeled.

A finite skid/hook/roll approximation ends lateral acceleration after four lane
units; it no longer adds sideways acceleration all the way into the rack. The
tuning view reports entry angle at the first collision. Randomness stays zero
by default. Existing reviewed training trajectories may need retuning because
pin geometry and hook motion changed; recorded classifier data is preserved.

Regression scenarios: medium center release leaves 4,6,7,10; start +0.4,
aim +2 degrees, classified hook -0.9 at power 0.5 strikes, as does its mirror.
These are deterministic example checks, not estimates of real strike rates.
Only the ground firmware needs updating for this physics revision.

## Red button held capture

Connect the active-low button between controller GP14 (physical pin 19) and GND.
Firmware enables the internal pull-up. Do not use a pull-down for this wiring.
Both wireless firmwares must be flashed together because protocol v3 carries
capture-context signaling in command packets. USB THROW now also requires the
physical red button to be held; use the button directly in normal play.

In bowling, basketball, cup pong, tuning and collection, press and hold red during
the motion, then release. A controller-side leading buffer preserves the start
while the ground station authorizes the capture over Wi-Fi. Input is debounced
30 ms. Every recorded sample is motion phase; there is no 3-2-1 countdown.
Keep the joystick centered when throwing; UP + red is reserved for navigation.
Ready status/button context may take one 100 ms heartbeat to reach the controller
when changing screens. Too-short gestures (fewer than 20 samples at 100 Hz),
inactive motion, I2C errors, missed samples, saturation, or holds reaching 3 seconds
are rejected and do not consume a turn. Release after a rejected long hold before
trying again. This bounded window retains the 300-sample buffer size.

The existing learned model was trained with fixed motion windows; held gestures
have a different duration distribution. Collect a new session using the same
holding style to improve recognition. New CSVs use capture_mode=red_button_hold
and label every captured row motion. Choose a new --output directory to avoid
mixing acquisition styles within a session. Existing files remain unchanged.

## Multiplayer (one shared wireless controller)

Choose Bowling, Basketball, or Cup Pong from the main menu. A player-count screen
appears before the game. Move the joystick to choose 1-5 players; click red to
start. Players are named Player 1 through Player 5. USB: choose the game with
1/2/3, then send a player count 1-5, then Enter or START. Hold red on the count
screen to return to the menu.

Bowling passes the controller after each full frame (strike or two rolls), with
all tenth-frame bonus balls retained by the same player. Basketball and cup pong
alternate after each valid throw. Each player has separate scores and progress;
cup pong gives each player their own ten-cup rack and twenty throws. Players who
finish are skipped. Invalid captures consume no turn. The player changes only
after playback, so the outgoing result remains visible. The top banner shows the
active player and turn status, with large scores in consistent player colors:
P1 red, P2 dark green, P3 magenta, P4 orange, and P5 pink. A double border marks
the active score. Menu commands sit in the bottom footer. At match end a results screen shows every
player and highlights all tied highest scorers. Click red to start a new match
with the same player count. NEWGAME resets all participants in the current game.

Menu/settings/reconnect preserve accepted progress. Re-selecting a game and the
same player count resumes it; selecting a different count starts a fresh match
for that game. Each of the three games keeps its own match in RAM. Reboot clears
matches. Tuning and sample collection do not participate in multiplayer scoring.
Only SPORTS_GROUND.uf2 needs updating for multiplayer; controller protocol stays v3.

## Ground-station sound

The supplied Wii Sports theme loops on HOME only, restarting when returning home.
It stops when selecting a game/settings/player count. Bowling pin audio starts
at the first simulated pin collision, synchronized to playback, once per shot.
Gutters/misses that never touch pins are silent. A ten-pin result plays the strike
clip after the pin sound. Returning home cancels effects and starts the theme.
Basketball plays the rim clip at the first rim contact and the swish clip when
the ball passes down through the hoop. Cup pong plays its success clip when the
ball drops into a cup. Basketball plays "yeet" only for a missed shot that clears
the top of the backboard (height 4.3) and passes the post (depth 6.25) without
returning to its near side. Low/wide misses and returning rim/backboard rebounds
do not trigger it. Cup pong plays "yeet" at the first off-table crossing
(x outside -0.78 to 0.78, or depth outside 0 to 3). Made shots never play it.
Clips can finish across player changes and the final results screen.
Tuning edits and collection previews stay silent. Sounds play on the VGA board's
MCP4822 VoutA, using Lab 1 GP5/6/7 wiring. Only reflash SPORTS_GROUND.uf2.

USB commands: `MUTE`, `UNMUTE`, `VOLUME 0` through `VOLUME 100` (default 65).
These commands do not change the game. One clip plays at a time; new collisions
replace an old effect. Volume/mute reset on reboot. Hardware sound quality and
Wi-Fi/VGA behavior while playing must be verified on the actual setup.

To regenerate the assets from the seven supplied MP3s, install imageio-ffmpeg
and numpy in the virtual environment and run `tools/convert_audio.py --input
C:/Users/Kaelem/Downloads` from the project directory. They are only conversion
dependencies; ordinary firmware builds use the committed .adpcm files and header.
