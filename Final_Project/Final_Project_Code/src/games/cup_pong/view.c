#include "view.h"
#include "ui/draw.h"
#include "ui/game_hud.h"
#include <math.h>
#include <stdlib.h>

static void draw_pong_cup(int x,int y,int w,int h){
    for(int row=1;row<h;row++){
        int half=w/2-(w/5)*row/h;
        drawHLine(x-half,y+row,2*half+1,RED);
    }
    drawHLine(x-w*3/10,y+h,w*3/5+1,BLACK);
    for(int dy=-3;dy<=3;dy++){
        int half=(int)lroundf((w/2)*sqrtf(fmaxf(0,1-dy*dy/9.0f)));
        drawHLine(x-half,y+dy,2*half+1,DARK_BLUE);
    }
    ui_ellipse(x,y,w/2,4,RED);
}

static float table_scale(float y){return (244-114*y/3)/1.2f;}
static int table_x(float x,float y){return 320+(int)lroundf(x*table_scale(y));}
static int table_y(float y,float h){return (int)lroundf(350-66*y-h*(55-5*y));}
static void draw_pong_ball(TossPoint p){
    int r=(int)lroundf(.035f*table_scale(p.y)/DISPLAY_X_CORRECTION);
    if(r<2)r=2;
    int x=table_x(p.x,p.y),y=table_y(p.y,p.z);
    if(x-r<24||x+r>615||y-r<88||y+r>434)return;
    ui_fill_circle(x,y,r,WHITE);ui_circle(x,y,r,BLACK);
}
static void draw_cup_pong_scene(const AppState *d){
    fillRect(24,88,592,347,LIGHT_BLUE);
    fillRect(24,282,592,152,DARK_ORANGE);
    for(int y=300;y<=428;y+=32)drawHLine(24,y,592,ORANGE);

    // Visible legs and front apron distinguish the table from a flat blue lane.
    fillRect(110,330,13,88,BLACK);fillRect(517,330,13,88,BLACK);
    fillRect(102,416,29,5,BLACK);fillRect(509,416,29,5,BLACK);
    fillRect(76,350,489,14,DARK_BLUE);
    drawHLine(76,363,489,BLACK);
    for(int y=152;y<=350;y++){
        float z=(y-152)/198.0f;
        int half=130+(int)lroundf(114*z);
        drawHLine(320-half,y,2*half+1,BLUE);
        drawPixel(320-half,y,WHITE);drawPixel(320+half,y,WHITE);
    }
    drawHLine(190,152,261,WHITE);
    drawHLine(76,350,489,WHITE);
    drawVLine(320,152,198,WHITE);
    // A subtle center-table stripe, with no net between the player and the cups.
    drawHLine(133,251,375,LIGHT_BLUE);

    unsigned rack=d?(d->has_shot&&!toss_complete(d)?d->toss.cups_before:d->cup_pong.cups):BOWL_FULL_RACK;
    TossPoint ball={0,0,.55f,0};
    bool show_ball=!d||!d->cup_pong.over||!toss_complete(d);
    if(d&&d->has_shot&&!toss_complete(d)){
        ball=toss_sample(&d->toss,toss_elapsed(d));
        if(d->toss.made&&ball.z<.2f)show_ball=false;
    }
    bool ball_drawn=!show_ball;unsigned index=0;
    // Draw cups and ball back-to-front using their shared table coordinates.
    for(int row=0;row<4;row++){
        int count=4-row;float depth=2.7f-row*.45f;
        if(!ball_drawn&&ball.y>depth){draw_pong_ball(ball);ball_drawn=true;}
        for(int col=0;col<count;col++,index++){
            if(!(rack&(1u<<index)))continue;
            float x,y;toss_cup_position(index,&x,&y);
            int w=(int)lroundf(.2f*table_scale(y));
            int top=table_y(y,.35f),bottom=table_y(y,0);
            draw_pong_cup(table_x(x,y),top,w,bottom-top);
        }
    }
    if(d&&!d->cup_pong.over&&(!d->has_shot||toss_complete(d))){
        float depth=1.35f+1.35f*d->cup_pong.aim_y;
        draw_aim_marker(table_x(d->cup_pong.aim_x*.65f,depth),table_y(depth,.35f));
    }
    if(!ball_drawn)draw_pong_ball(ball);
}
void draw_cup_pong_game(const AppState *d,bool scene_only){
    if(!scene_only)clearLowFrame(0,WHITE);
    draw_cup_pong_scene(d);
    if(!scene_only)draw_toss_hud(d,false);
}
void draw_cup_pong_view(void){
    ui_header("CUP PONG");draw_cup_pong_scene(NULL);
    ui_label(24,446-BOTTOM_SAFE_MARGIN,BLACK,"Cup pong scene / play on the wireless ground station.");
    ui_label(24,460-BOTTOM_SAFE_MARGIN,BLUE,"Press joystick RED, Enter, BACK, or MENU to return.");
}
