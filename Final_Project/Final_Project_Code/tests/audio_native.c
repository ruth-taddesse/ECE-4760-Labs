#include "app/app.h"
#include "drivers/audio/audio.h"
#include "drivers/audio/codec.h"
AppState app;
static uint64_t clock_us;
static unsigned last_clip,plays;
uint64_t time_us_64(void){return clock_us;}
void audio_play(unsigned clip){last_clip=clip;plays++;}
#include "../src/drivers/audio/events.c"
int test_audio_events(void){
    app=(AppState){0};app.view=HOME_VIEW;clock_us=0;audio_update();
    if(last_clip!=AUDIO_THEME||plays!=1)return 1;
    audio_update();if(plays!=1)return 2;
    app.view=PLAYER_SETUP_VIEW;audio_update();if(last_clip!=AUDIO_SILENT)return 3;
    app.view=BOWLING_VIEW;app.has_shot=true;app.animation_start=100000;
    app.path.pin_frames=1;app.path.pins[0].t=2;app.path.knocked=10;
    clock_us=100000;unsigned before=plays;audio_update();if(plays!=before)return 4;
    clock_us=2099999;audio_update();if(plays!=before)return 5;
    clock_us=2100000;audio_update();if(last_clip!=AUDIO_PINS)return 6;
    before=plays;audio_update();if(plays!=before)return 7;
    // Final results can arrive before the pin-hit clip finishes.
    app.view=RESULTS_VIEW;app.has_shot=false;
    clock_us=3000000;audio_update();
    clock_us=4771000;audio_update();if(last_clip!=AUDIO_STRIKE)return 8;
    app.view=RESULTS_VIEW;audio_update();if(last_clip!=AUDIO_STRIKE)return 12;
    app.view=HOME_VIEW;audio_update();if(last_clip!=AUDIO_THEME)return 9;
    app.view=BOWLING_VIEW;app.has_shot=true;app.animation_start=5000000;app.path.pin_frames=0;app.path.knocked=0;
    clock_us=6000000;audio_update();before=plays;
    clock_us=9000000;audio_update();if(plays!=before)return 10; // gutter is silent
    app.view=BOWLING_TUNING_VIEW;audio_update();before=plays;
    clock_us=12000000;audio_update();if(plays!=before)return 11;
    return 0;
}
void test_decode(const unsigned char *bytes,unsigned count,int16_t *output){
    AudioDecoder decoder={0};for(unsigned i=0;i<count;i++)output[i]=(int16_t)audio_decode(&decoder,i&1?bytes[i/2]>>4:bytes[i/2]&15);
}
