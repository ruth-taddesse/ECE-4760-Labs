# Hardware and wireless setup

Use original Pico W (RP2040) boards for both roles. The ground board runs
`SPORTS_GROUND`; the handheld runs `SPORTS_CONTROLLER`. Flash both from the same
build. The wired demos use different firmware.

## Handheld

GPIO numbers below are not physical pin numbers.

- MPU6050 SDA: GP8, physical pin 11.
- MPU6050 SCL: GP9, physical pin 12.
- MPU6050 address: 0x68; AD0 low. Power from 3.3 V with common GND.
- Joystick Vy: GP26 / ADC0, physical pin 31; horizontal input.
- Joystick Vx: GP27 / ADC1, physical pin 32; vertical input.
- Joystick SW: GP28, physical pin 34; active low, internal pull-up.
- Joystick supply: 3.3 V. Keep 5 V away from the ADC pins.

The IMU and joystick belong on the handheld. The VGA board reads their status
from wireless packets, not from its local I2C or ADC pins.

## Ground station

- GP16: VGA HSync.
- GP17: VGA VSync.
- GP18: green low bit through 470 ohms.
- GP19: green high bit through 330 ohms.
- GP20: blue through 330 ohms.
- GP21: red through 330 ohms.
- Pico GND: VGA GND.

The signal is 640x480. Drawing is compressed horizontally for the lab monitor's
16:9 / Fill mode. The ground firmware uses one 153,600-byte framebuffer to fit
RP2040 RAM; full-screen transitions can still tear. Bowling aiming/playback keeps
the alley intact and composites only changed ball/pin pixels, using small saved
background patches instead of clearing the lane on each frame. Basketball and
cup pong likewise composite only the moving ball, preserving the court, hoop,
table, and cup rack. Foreground cups and net strands mask the ball without being
erased or repainted. The three games share the animation buffers to save RAM.
During capture, only recording cues and visible sample/error counters refresh;
incoming samples do not trigger scenery redraws. Tuning also updates its raw
sample-transfer count independently of the plot and settings.
Basketball/cup pong aiming saves just the crosshair background and composites
its old/new positions without repainting the targets. Menu highlights and tuning
or collection-review selections repaint their controls without clearing the screen.
Changing screens, finishing a throw, switching players, or changing a plotted
trajectory still requires a fresh scene.
VGA currently runs with a 150 MHz system clock,
which overclocks RP2040. Monitor and board stability still need bench testing.
VGA claims PIO/DMA before Wi-Fi initialization.

## Network

Direct-mode defaults are in `src/wireless/wifi_config.h`: SSID `PicoSports`, password
`picosports4760`, ground IP `192.168.4.1`, handheld IP `192.168.4.2`, UDP port 4760.
The ground station hosts the AP. There is no DHCP server or Internet connection;
the computer does not need to join the network.
Firmware disables Wi-Fi power saving after enabling the AP/station interface,
because the SDK restores its default PM setting during interface startup.

Change SSID/password for each pair sharing a room, then rebuild and flash both
boards. One handheld is supported per ground station.

The handheld sends joystick/status packets at about 50 Hz and captures the IMU
locally at 100 Hz. Ground commands repeat with request and boot-session IDs.
Results are applied once; packet sequence numbers reject duplicates and old
results. Inputs freeze after 250 ms without a status packet. Both peers allow a four-second
packet gap before cancelling the session; brief gaps retain calibration and the roll.
A lost link cancels capture without consuming a roll. Reconnection
starts with STOP. The packet layout is fixed in `src/wireless/wire.h`; it is
not an authenticated network protocol.

## Diagnostics

Open USB serial at 115200. The banners identify the actual loaded role.

- `Waiting for controller`: no recent valid status packet. This does not identify
  an IMU fault; a controller without an IMU can still navigate the menu.
- `IMU unavailable` while linked: sensor initialization failed on the handheld.
- The handheld repeats diagnostics every ten seconds while USB is connected.
  USB output waits at most 1 ms for buffer space; diagnostic text may be dropped
  if the host is slow, rather than delaying Wi-Fi. It repeats `IMU init:` with the failed probe/write/readback step.
  If 0x68 fails, it also probes 0x69 and records SDA/SCL levels. These are startup
  snapshots. Correct the wiring with power disconnected, then reboot to reprobe.
- Ground `DIAG` prints radio counters and the last accepted remote inputs.
  `pm_error=0` means disabling Wi-Fi power saving succeeded at startup.
  `max_poll_gap_us` is the longest gap between Wi-Fi service calls since the
  previous diagnostic; `physics_us` is the duration of the last throw simulation.
  Physics services Wi-Fi and sends command heartbeats every four simulation steps.
  `input_fresh=0` indicates that stale joystick input is frozen.
  `sta_wifi=-99` on the ground means not applicable: it is an AP, not a station.
  `rx_age_ms=-1` means no packet has been accepted. `tx_ok` means the stack
  accepted a send, not that the peer received it.
- Ground `DIAG` also samples VGA sync for 40 ms and reports PIO/DMA activity.
  About 2500 HSync transitions and 4-6 VSync transitions indicate pad activity,
  not that the signal reaches the monitor. This command briefly pauses polling.
- Wi-Fi state 1 means joined; -2 means no AP; -3 means authentication failure.
  The station-state field is not useful for the ground board's AP interface.

If VGA says no signal, check GP16/17, common ground, cable, and input selection.
If the wrong screen appears, verify which UF2 is loaded before changing wiring.

## Rotated handheld mounting

The antenna-facing grip has IMU +X left, +Y toward the player, and +Z up.
Both joystick axes are reversed in ground-station input, including tuning.
Controller capture subtracts native sensor bias, then maps accel and gyro
(X,Y,Z) to (-X,-Y,Z) before classification. This matches the user-confirmed
training grip (+X right, +Y away, +Z up); the older CSV session note
"sensor flat, x forward" was superseded by that confirmation. Raw collection
files and the shared sensor driver remain in native coordinates.
Flash both wireless boards for this mounting change. Recalibrate flat with
+Z up after reboot. A different mounting rotation needs a different mapping.

## Red selection / recording button

Current controller input: GP14, physical pin 19, button to GND, internal pull-up.
The joystick SW/GP28 is unused by wireless firmware. Red replaces all selection
and calibration clicks; in game context it records while held and finishes on
release. UP + red navigates back without colliding with held-throw behavior.
Flash both Pico Ws with protocol v3 firmware. This applies to the wireless pair;
legacy wired demos retain their original controls.

## Ground-station audio (MCP4822 VoutA)

Same SPI0 wiring as Lab 1: GP5 (physical 7) -> CS, GP6 (physical 9) -> SCK,
GP7 (physical 10) -> SDI/MOSI. DAC VDD -> 3V3 (physical 36), VSS -> common GND,
LDAC -> GND for immediate updates. Use VoutA into the same audio-output/amplifier
circuit used in Lab 1. MISO/GP4 is unnecessary for this write-only DAC. Audio uses
a claimed timer alarm at 12.5 kHz and SPI0 at 10 MHz, no PIO or DMA channels.
The timer IRQ runs on core 0 at low priority; core 1 remains the VGA renderer.
No GP2 timing/debug output is used. Controller wiring/firmware is unaffected.

Playback data is mono IMA ADPCM in flash (~1 MB total); only a few decoder
variables live in RAM. Full theme is 144.02 seconds, pin sound 2.67 seconds,
strike effect 5.31 seconds. Basketball rim/swish, cup-pong success, and "yeet"
use the same DAC, sample rate, volume/mute controls, and flash playback path.
Converted source filenames/hashes are in
`assets/audio/manifest.json`. Compressed assets are included in the ground UF2;
MP3 playback or an SD card is not required. The 2 MB flash limit is checked by
the linker; UF2 files are larger than the programmed binary because of framing.
