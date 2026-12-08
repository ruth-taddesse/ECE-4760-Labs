#ifndef SPORTS_WIFI_CONFIG_H
#define SPORTS_WIFI_CONFIG_H
#define SPORTS_WIFI_SSID "PicoSports"
#define SPORTS_WIFI_PASSWORD "picosports4760"
#define SPORTS_UDP_PORT 4760
#define SPORTS_GROUND_IP "192.168.4.1"
#define SPORTS_CONTROLLER_IP "192.168.4.2"
// Freeze stale controls quickly, but preserve the session through brief packet gaps.
#define SPORTS_INPUT_STALE_US 250000u
#define SPORTS_LINK_TIMEOUT_US 4000000u
#define SPORTS_COMMAND_TIMEOUT_US 4000000u
#define SPORTS_ACK_TIMEOUT_US 3000000u
#endif
