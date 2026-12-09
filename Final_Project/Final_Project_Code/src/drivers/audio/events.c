#include "audio.h"
#include "app/app.h"
#include "pico/stdlib.h"
static bool was_home,tracking,hit_played,strike_played;
static uint64_t shot_start,hit_at,strike_at;
static uint64_t pending_strike;
void audio_update(void){
    uint64_t now=time_us_64();
    bool home=app.view==HOME_VIEW;
    // A player's turn can finish before the pin sound finishes. Keep the
    // celebration queued across player changes and the final results screen.
    if(app.view!=BOWLING_VIEW&&app.view!=RESULTS_VIEW)pending_strike=0;
    if(pending_strike&&now>=pending_strike){audio_play(AUDIO_STRIKE);pending_strike=0;}
    if(home!=was_home){audio_play(home?AUDIO_THEME:AUDIO_SILENT);was_home=home;tracking=false;}
    if(app.view!=BOWLING_VIEW){if(tracking&&app.view!=RESULTS_VIEW)audio_play(AUDIO_SILENT);tracking=false;return;}
    if(app.has_shot&&(!tracking||shot_start!=app.animation_start)){
        tracking=true;shot_start=app.animation_start;hit_played=strike_played=false;
        hit_at=app.path.pin_frames?shot_start+(uint64_t)(app.path.pins[0].t*1000000):UINT64_MAX;
        strike_at=app.path.knocked==10&&hit_at!=UINT64_MAX?hit_at+2671000:UINT64_MAX;
    }
    if(tracking&&now>=hit_at&&!hit_played){
        audio_play(AUDIO_PINS);hit_played=true;
        if(strike_at!=UINT64_MAX&&!strike_played){pending_strike=now+2671000;strike_played=true;}
    }
    if(!app.has_shot&&tracking&&!app.turn_pending){tracking=false;}
}
