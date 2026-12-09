#include "session.h"
#include "app/app.h"
#include "games/bowling/session.h"
#include "pico/stdlib.h"

bool toss_view(AppView v){return v==BASKETBALL_VIEW||v==CUP_PONG_VIEW;}
bool game_view(AppView v){return v==BOWLING_VIEW||v==BOWLING_TUNING_VIEW||toss_view(v);}
bool game_over(const AppState *s){
    if(s->view==BASKETBALL_VIEW)return s->basketball.over;
    if(s->view==CUP_PONG_VIEW)return s->cup_pong.over;
    return s->view==BOWLING_VIEW&&s->game.over;
}
float game_duration(const AppState *s){return toss_view(s->view)?s->toss.duration:s->path.duration;}
void game_enter(AppView view){
    app.view=view;app.has_shot=false;
    if(view==BASKETBALL_VIEW&&!app.basketball.initialized)toss_game_reset(&app.basketball);
    if(view==CUP_PONG_VIEW&&!app.cup_pong.initialized)toss_game_reset(&app.cup_pong);
    if(view==BOWLING_VIEW&&!app.game.initialized)bowl_game_reset(&app.game);
    app.state=!healthy?SENSOR_ERROR:calibrated?READY:NEED_CAL;
}
void game_reset(void){
    if(app.view==BASKETBALL_VIEW)toss_game_reset(&app.basketball);
    else if(app.view==CUP_PONG_VIEW)toss_game_reset(&app.cup_pong);
    else {bowl_game_reset(&app.game);app.view=BOWLING_VIEW;}
    app.has_shot=false;app.state=!healthy?SENSOR_ERROR:calibrated?READY:NEED_CAL;
}
void game_finish_throw(void){
    if(!game_view(app.view))return;
    if(!toss_view(app.view)){bowling_finish_throw();return;}
    bool basketball=app.view==BASKETBALL_VIEW;
    TossGame *g=basketball?&app.basketball:&app.cup_pong;
    if(!g->initialized)toss_game_reset(g);
    if(g->over){app.has_shot=false;return;}
    toss_simulate(basketball,&app.shot,g->aim_x,g->aim_y,g->cups,&app.toss);
    toss_game_record(g,basketball,&app.toss);
    app.animation_start=time_us_64();app.state=PLAYING;
}
