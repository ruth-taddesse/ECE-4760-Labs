#include "game_hud.h"
#include "draw.h"
#include "players.h"
#include "pico/stdlib.h"
#include <stdio.h>

float toss_elapsed(const AppState *d){
    uint64_t now=time_us_64();
    return now>=d->animation_start?(now-d->animation_start)*1e-6f:0;
}
bool toss_complete(const AppState *d){return d->has_shot&&toss_elapsed(d)>=d->toss.duration;}
void draw_aim_marker(int x,int y){
    // Two-tone crosshair remains visible on both the table and court.
    drawHLine(x-7,y,15,WHITE);drawVLine(x,y-7,15,WHITE);
    drawHLine(x-5,y,11,BLACK);drawVLine(x,y-5,11,BLACK);
}
void draw_toss_hud(const AppState *d,bool basketball){
    const TossGame *g=basketball?&d->basketball:&d->cup_pong;
    bool complete=toss_complete(d),pending=d->has_shot&&!complete;
    char line[100];
    const char *name=basketball?"BASKETBALL":"CUP PONG";
    bool player_header=ui_player_header(d,&d->multiplayer[basketball?1:2],name);
    if(!player_header)ui_title(24,10,BLUE,name);
    drawHLine(24,46,592,LIGHT_BLUE);
    unsigned score=g->score;
    if(pending&&d->toss.made)score-=basketball?2:1;
    if(basketball){
        if(player_header)snprintf(line,sizeof(line),"10-SHOT CHALLENGE / Shots used %u/10",g->attempts);
        else snprintf(line,sizeof(line),"10-SHOT CHALLENGE / Shots used %u/10 / Score %u",g->attempts,score);
    }
    else{
        unsigned rack=pending?d->toss.cups_before:g->cups;
        snprintf(line,sizeof(line),"CLEAR THE RACK / Throws used %u/20 / Cups left %u",g->attempts,(unsigned)__builtin_popcount(rack));
    }
    ui_label(26,54,BLUE,line);
    const char *status="READY / joystick aims / hold RED to throw";char color=BLUE;
    if(complete){status=d->toss.made?(basketball?"BASKET! +2 / RED: next shot":"CUP! / RED: next throw"):
        d->toss.rim?"RIM / MISSED / RED: try again":d->toss.side?"CUP SIDE / MISSED / RED: try again":
        d->toss.backboard?"BACKBOARD / MISSED / RED: try again":"MISSED / RED: try again";}
    if(pending)status="BALL IN PLAY / wait for the result";
    if(!pending&&g->over)status=basketball?"CHALLENGE COMPLETE / RED: new game":!g->cups?"RACK CLEARED! / RED: new game":"OUT OF THROWS / RED: new game";
    if(!d->is_calibrated)status="Flat +Z up / RED or CAL: calibrate";
    if(d->state==CALIBRATING)status="CALIBRATING / keep still / +Z up";
    if(d->state==COUNTDOWN){snprintf(line,sizeof(line),"GET READY: %u",d->countdown);status=line;}
    if(d->state==RECORDING){status=d->phase==1?"RECORDING / release RED to finish":"HOLD STILL";color=d->phase==1?MED_GREEN:BLUE;}
    if(d->state==BAD_CAPTURE){status="CAPTURE REJECTED / RED: retry";color=RED;}
    if(!d->sensor_ok||d->state==SENSOR_ERROR){status="IMU ERROR / check controller wiring";color=RED;}
    if(!d->wireless_connected){status="CONTROLLER OFFLINE / power on handheld Pico W";color=RED;}
    ui_label(26,70,color,status);
    ui_label(24,438,BLACK,basketball?"LEFT/RIGHT: aim / medium throw strength reaches hoop":
        "Joystick: aim across/depth / medium strength reaches marker");
    if(d->has_shot){snprintf(line,sizeof(line),"Throw strength %.2f / sideways motion %+.2f",d->shot.power,d->shot.hook);ui_label(24,450,BLUE,line);}
    else ui_label(24,450,BLUE,basketball?"Fixed shooting spot / each basket is worth 2 points":"Clear 10 cups in 20 throws / table bounces count");
}
