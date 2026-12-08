#include "app/app.h"
#include "games/bowling/view.h"
#include "games/basketball/view.h"
#include "games/cup_pong/view.h"
#include "ui/menu.h"
#include "ui/settings.h"
#include "ui/draw.h"
#include "pico/stdlib.h"
#include <string.h>

static AppState screen;

void app_render_loop(void){
    uint64_t rendered_at=0;bool rendered=false,was_animating=false;
    while(true){
        if(!draw_start_signal()){tight_loop_contents();continue;}
        uint64_t frame_now=time_us_64();
        if(rendered&&frame_now-rendered_at<33333)continue;
        mutex_enter_blocking(&app_lock);
        bool changed=!rendered||memcmp(&screen,&app,sizeof(screen))!=0;
        memcpy(&screen,&app,sizeof(screen));mutex_exit(&app_lock);
        bool animating=screen.has_shot&&screen.path.count&&
            (frame_now-screen.animation_start)*1e-6f<screen.path.duration;
        if(!changed&&!animating&&!was_animating)continue;
        was_animating=animating;rendered=true;rendered_at=frame_now;
        switch(screen.view){
            case HOME_VIEW: draw_menu(&screen); break;
            case BOWLING_TUNING_VIEW: draw_bowling_tuning(&screen); break;
            case SETTINGS_VIEW: draw_settings(&screen); break;
            case BOWLING_VIEW: draw_bowling(&screen); break;
            case BASKETBALL_VIEW: clearLowFrame(0,WHITE);draw_basketball_view(); break;
            case CUP_PONG_VIEW: clearLowFrame(0,WHITE);draw_cup_pong_view(); break;
            case QUIT_VIEW: draw_quit(&screen); break;
        }
        fillRect(0,460,640,20,WHITE);
        ui_label(14,462,screen.wireless_connected?BLUE:RED,screen.wireless_connected?
            (screen.view==BOWLING_TUNING_VIEW?"Wi-Fi / SW: capture / hold: Settings / USB: SET":
            "Wi-Fi linked / SW: select or bowl / hold SW: menu"):
            "Waiting for controller / power on handheld Pico W");
    }
}
