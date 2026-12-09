#include "app/app.h"
#include "games/bowling/view.h"
#include "games/basketball/view.h"
#include "games/cup_pong/view.h"
#include "games/session.h"
#include "ui/menu.h"
#include "ui/settings.h"
#include "ui/draw.h"
#include "pico/stdlib.h"
#include <string.h>
#include <stdio.h>

static AppState screen;

static const char *footer_hint(const AppState *d){
    if(!d->wireless_connected)return "Waiting for controller / power on handheld Pico W";
    if(game_view(d->view)){
        if(!d->sensor_ok||d->state==SENSOR_ERROR)
            return d->view==BOWLING_TUNING_VIEW?"Wi-Fi linked / Check controller IMU / UP + RED: Settings":
                "Wi-Fi linked / Check controller IMU / UP + RED: menu";
        if(d->state==CALIBRATING||d->state==COUNTDOWN||d->state==RECORDING)
            return d->view==BOWLING_TUNING_VIEW?"Wi-Fi linked / Follow capture cues / UP + RED: Settings":
                "Wi-Fi linked / Follow capture cues / UP + RED: menu";
    }
    switch(d->view){
        case PLAYER_SETUP_VIEW:return "Joystick: player count / RED: start / hold: back";
        case RESULTS_VIEW:return "RED: new match / hold: main menu";
        case HOME_VIEW:return "Wi-Fi linked / Joystick: choose / RED: select";
        case SETTINGS_VIEW:return "Wi-Fi linked / UP/DOWN: choose / RED: select / hold: menu";
        case BASKETBALL_VIEW:case CUP_PONG_VIEW:
            if(!d->is_calibrated)return "Wi-Fi linked / RED: calibrate / UP + RED: menu";
            if(game_over(d))return "Wi-Fi linked / RED: new game after playback / hold: menu";
            return "Wi-Fi linked / Joystick: aim / RED: throw / hold: menu";
        case QUIT_VIEW:return "Wi-Fi linked / RED: play again / USB: MENU";
        case BOWLING_TUNING_VIEW:
            if(d->collecting&&d->collection_saving)return "Wi-Fi linked / Saving sample / wait for PC confirmation";
            if(d->collecting&&d->collection_review)return "Wi-Fi / UP/DOWN: choose / LEFT/RIGHT: edit / hold: Settings";
            if(d->tuning_index==7&&!d->collecting)return "Wi-Fi / RED: start collection / hold: Settings";
            if(!d->is_calibrated)return "Wi-Fi / RED: calibrate / hold: Settings";
            return "Wi-Fi / RED: capture / hold: Settings / USB: SET";
        case BOWLING_VIEW:
            if(!d->is_calibrated)return "Wi-Fi linked / RED: calibrate / UP + RED: menu";
            if(d->game.over)return "Wi-Fi linked / RED: new game after playback / hold: menu";
            return "Wi-Fi linked / RED: bowl when ready / UP + RED: menu";
    }
    return "Wi-Fi linked";
}

void app_render_loop(void){
    uint64_t rendered_at=0;bool rendered=false,was_animating=false;
    while(true){
        if(!draw_start_signal()){tight_loop_contents();continue;}
        uint64_t frame_now=time_us_64();
        if(rendered&&frame_now-rendered_at<33333)continue;
        mutex_enter_blocking(&app_lock);
        bool aiming=rendered&&screen.view==BOWLING_VIEW&&app.view==BOWLING_VIEW&&
            !screen.has_shot&&!app.has_shot&&screen.tuning.start_x!=app.tuning.start_x;
        // Start position is rendered by the sprite updater, not the static UI.
        if(aiming)screen.tuning.start_x=app.tuning.start_x;
        bool changed=!rendered||memcmp(&screen,&app,sizeof(screen))!=0;
        memcpy(&screen,&app,sizeof(screen));mutex_exit(&app_lock);
        // Tuning is static; each playable game advances its own captured path.
        bool animating=game_view(screen.view)&&screen.view!=BOWLING_TUNING_VIEW&&screen.has_shot&&
            (frame_now<screen.animation_start||(frame_now-screen.animation_start)*1e-6f<game_duration(&screen));
        if(!changed&&!animating&&!was_animating&&!aiming)continue;
        bool scene_only=!changed&&((animating&&was_animating)||aiming);
        was_animating=animating;rendered=true;rendered_at=frame_now;
        if(scene_only){
            if(screen.view==BASKETBALL_VIEW)draw_basketball_game(&screen,true);
            else if(screen.view==CUP_PONG_VIEW)draw_cup_pong_game(&screen,true);
            else draw_bowling_animation(&screen);
            continue;
        }
        switch(screen.view){
            case PLAYER_SETUP_VIEW: draw_player_setup(&screen);break;
            case RESULTS_VIEW: draw_multiplayer_results(&screen);break;
            case HOME_VIEW: draw_menu(&screen); break;
            case BOWLING_TUNING_VIEW: draw_bowling_tuning(&screen); break;
            case SETTINGS_VIEW: draw_settings(&screen); break;
            case BOWLING_VIEW: draw_bowling(&screen); break;
            case BASKETBALL_VIEW: draw_basketball_game(&screen,false); break;
            case CUP_PONG_VIEW: draw_cup_pong_game(&screen,false); break;
            case QUIT_VIEW: draw_quit(&screen); break;
        }
        fillRect(0,460,640,20,WHITE);
        if(game_view(screen.view)&&screen.view!=BOWLING_TUNING_VIEW){
            const MultiplayerGame *m=game_players(&screen);
            if(m->initialized){
                char text[96];unsigned player=m->current;
                snprintf(text,sizeof(text),"Player %u of %u / %s",player+1,m->count,!screen.wireless_connected?"OFFLINE":screen.turn_pending?"Finishing turn":"YOUR TURN");ui_label(14,462,BLUE,text);
                for(unsigned i=0;i<m->count;i++){
                    unsigned score=screen.view==BOWLING_VIEW?m->bowling[i].total:m->toss[i].score;
                    snprintf(text,sizeof(text),"P%u:%u",i+1,score);ui_label(330+i*60,462,i==player?BLUE:BLACK,text);
                }
            }else ui_label(14,462,screen.wireless_connected?BLUE:RED,footer_hint(&screen));
        }else ui_label(14,462,screen.wireless_connected?BLUE:RED,footer_hint(&screen));
    }
}
