# iPhone hotspot setup

Both original Pico W boards can join the same 2.4 GHz hotspot. On iPhone,
enable Allow Others to Join and Maximize Compatibility. Leave the Personal
Hotspot screen open while connecting.

The local, Git-ignored `src/wireless/wifi_local.h` selects hotspot mode and
contains SPORTS_WIFI_SSID and SPORTS_WIFI_PASSWORD. The SSID must match the
iPhone name exactly, including spaces and the curly apostrophe. The current
local setup uses the name supplied in the hotspot screenshot. Credentials are
compiled into the UF2 files; do not publish those files with private credentials.

Build both boards from the project terminal:

```powershell
powershell -ExecutionPolicy Bypass -File tools/build_wireless.ps1
```

Connect only the ground station, using BOOTSEL if necessary, then flash:

```powershell
& "$env:USERPROFILE/.pico-sdk/picotool/2.3.1/picotool/picotool.exe" load build_wireless/SPORTS_GROUND.uf2 -fx
```

Disconnect it from USB, connect only the controller, and flash:

```powershell
& "$env:USERPROFILE/.pico-sdk/picotool/2.3.1/picotool/picotool.exe" load build_wireless/SPORTS_CONTROLLER.uf2 -fx
```

Power both boards with the hotspot enabled. The iPhone assigns their addresses
using DHCP; the old 192.168.4.x addresses no longer apply. Valid opposite-role
UDP packets discover the peer, then traffic uses unicast on port 4760. Discovery
retries at 4 Hz after a prolonged packet gap. Existing packet validation,
duplicate rejection, and game/controller behavior are retained.

Send DIAG to the ground station: mode should be `hotspot DHCP`, IP nonzero,
peer discovered=1, and rx_ok increasing. If IP remains 0.0.0.0, check the exact
SSID/password and compatibility setting. If both have IP addresses but neither
discovers the other, the hotspot may be blocking client/broadcast traffic.
Successful compilation does not establish that a particular hotspot permits it.

To restore the direct PicoSports link, rename/remove wifi_local.h and rebuild
and reflash both boards. Do not mix hotspot and direct-mode firmware.
