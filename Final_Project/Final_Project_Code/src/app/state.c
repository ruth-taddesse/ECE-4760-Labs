#include "app.h"
#include "pico/stdlib.h"

AppState app;
mutex_t app_lock;
bool healthy,calibrated;
unsigned shot_seed=1;

bool app_playback_active(void){
    return app.has_shot&&(time_us_64()-app.animation_start)*1e-6f<app.path.duration;
}
