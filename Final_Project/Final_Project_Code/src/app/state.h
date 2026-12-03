#ifndef SPORTS_APP_STATE_H
#define SPORTS_APP_STATE_H
#include <stdbool.h>
#include <stdint.h>
#include "games/bowling/bowling.h"
#include "common/control.h"

typedef enum {
    HOME_VIEW, BOWLING_VIEW, SETTINGS_VIEW, BASKETBALL_VIEW, CUP_PONG_VIEW, QUIT_VIEW
} AppView;
typedef struct {
    int state;
    AppView view,return_view;
    unsigned menu_index;
    unsigned countdown,phase,errors,missed,rail,samples;
    bool sensor_ok,is_calibrated,wireless_connected;
    bool has_shot;
    BowlGame game,before_roll;
    unsigned roll_rack;
    BowlTuning tuning;
    BowlThrow shot;
    BowlPath path;
    uint64_t animation_start;
} AppState;

#endif
