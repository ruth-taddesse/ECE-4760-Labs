#include "view.h"
#include "ui/draw.h"
#include "ui/game_hud.h"
#include <math.h>
#include <stdlib.h>

static void draw_pong_cup(int x,int y,int w,int h){
    int base=w*3/10,lip=w/5;
    if(lip<5)lip=5;
    // A tall tapered body, curved base, and reflection read as a standing cup.
    ui_ellipse(x+2,y+h+2,base+2,3,DARK_BLUE);
    for(int row=1;row<=h;row++){
        int half=w/2-(w/5)*row/h;
        drawHLine(x-half,y+row,2*half+1,RED);
        drawPixel(x-half,y+row,BLACK);drawPixel(x+half,y+row,BLACK);
        if(row>lip&&row<h-3)drawPixel(x-half+3,y+row,PINK);
        if(row==h/2||row==h*3/4)drawHLine(x-half+4,y+row,2*half-7,PINK);
    }
    ui_ellipse(x,y+h,base,2,BLACK);
    // Dark interior with a rounded white lip, rather than a flat red cap.
    for(int dy=-lip;dy<=lip;dy++){
        int half=(int)lroundf((w/2)*sqrtf(fmaxf(0,1-(float)(dy*dy)/(lip*lip))));
        drawHLine(x-half,y+dy,2*half+1,DARK_BLUE);
    }
    ui_ellipse(x,y,w/2,lip,WHITE);
    ui_ellipse(x,y,w/2-1,lip-1,RED);
}

// The near edge extends below the viewport: focus on the far rack, not the legs.
// Table, cups, crosshair, and flying ball all use this same world projection.
static float table_half(float y){return 205-110*y/3;}
static float table_scale(float y){return table_half(y)/CUP_PONG_TABLE_HALF_WIDTH;}
static int table_x(float x,float y){return 320+(int)lroundf(x*table_scale(y));}
static int table_y(float y,float h){return (int)lroundf(480-110*y-h*(68-8*y));}
static void draw_pong_ball(TossPoint p){
    int r=(int)lroundf(.035f*table_scale(p.y)/DISPLAY_X_CORRECTION);
    if(r<2)r=2;
    int x=table_x(p.x,p.y),y=table_y(p.y,p.z);
    if(x-r<24||x+r>615||y-r<88||y+r>434)return;
    ui_fill_circle(x,y,r,WHITE);ui_circle(x,y,r,BLACK);
}
static void draw_cup_pong_scene(const AppState *d){
    fillRect(24,88,592,347,LIGHT_BLUE);
    for(int y=150;y<=434;y++){
        float depth=(480-y)/110.0f;
        int half=(int)lroundf(table_half(depth));
        drawHLine(317-half,y,2*half+7,DARK_BLUE);
        drawHLine(320-half,y,2*half+1,BLUE);
        drawPixel(320-half,y,WHITE);drawPixel(320+half,y,WHITE);
    }
    drawHLine(225,150,191,WHITE);
    drawVLine(320,150,285,WHITE);
    int middle_y=table_y(1.5f,0),middle_half=(int)lroundf(table_half(1.5f));
    drawHLine(320-middle_half,middle_y,2*middle_half+1,LIGHT_BLUE);

    unsigned rack=d?(d->has_shot&&!toss_complete(d)?d->toss.cups_before:d->cup_pong.cups):BOWL_FULL_RACK;
    TossPoint ball={0,0,.55f,0};
    bool show_ball=!d||!d->cup_pong.over||!toss_complete(d);
    bool flying=d&&d->has_shot&&!toss_complete(d);
    if(flying){
        ball=toss_sample(&d->toss,toss_elapsed(d));
        if(d->toss.made&&d->toss.cup>=0){
            float cx,cy;toss_cup_position((unsigned)d->toss.cup,&cx,&cy);
            // Once inside, the front wall hides the ball as it drops into the cup.
            if(fabsf(ball.x-cx)<.005f&&fabsf(ball.y-cy)<.005f&&ball.z<CUP_PONG_CUP_HEIGHT-.035f)show_ball=false;
        }
    }
    bool ball_drawn=!show_ball||!flying;unsigned index=0;
    // Draw cups and ball back-to-front using their shared table coordinates.
    for(int row=0;row<4;row++){
        int count=4-row;float depth=CUP_PONG_RACK_BACK_Y-row*CUP_PONG_ROW_SPACING;
        if(!ball_drawn&&ball.y>depth){draw_pong_ball(ball);ball_drawn=true;}
        for(int col=0;col<count;col++,index++){
            if(!(rack&(1u<<index)))continue;
            float x,y;toss_cup_position(index,&x,&y);
            int w=(int)lroundf(.2f*table_scale(y));
            int top=table_y(y,CUP_PONG_CUP_HEIGHT),bottom=table_y(y,0);
            draw_pong_cup(table_x(x,y),top,w,bottom-top);
        }
    }
    if(d&&!d->cup_pong.over&&(!d->has_shot||toss_complete(d))){
        float depth=toss_cup_target_y(d->cup_pong.aim_y);
        draw_aim_marker(table_x(d->cup_pong.aim_x*.65f,depth),table_y(depth,CUP_PONG_CUP_HEIGHT));
    }
    if(!ball_drawn)draw_pong_ball(ball);
    if(show_ball&&!flying){
        // Held ball at the cropped near edge; flight enters the scene from below.
        ui_fill_circle(320,411,11,WHITE);ui_circle(320,411,11,BLACK);
    }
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
