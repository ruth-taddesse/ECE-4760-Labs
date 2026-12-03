#include "view.h"
#include "ui/draw.h"
#include <math.h>
#include <stdlib.h>

static void draw_pong_cup(int x,int y,int w,int h){
    ui_ellipse(x,y,w/2,4,WHITE);
    ui_ellipse(x,y,w/2,4,RED);
    for(int row=1;row<h;row++){
        int half=w/2-(w/5)*row/h;
        drawHLine(x-half,y+row,2*half+1,RED);
    }
    drawHLine(x-w*3/10,y+h,w*3/5+1,BLACK);
}

void draw_cup_pong_view(void){
    ui_header("CUP PONG");
    fillRect(24,58,592,376,LIGHT_BLUE);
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

    // Ten open red cups: four across the far row, tapering toward the player.
    for(int row=0;row<4;row++){
        int count=4-row,y=172+row*30,w=24+row*2,h=21+row*2,gap=w+7;
        int start=320-(count-1)*gap/2;
        for(int col=0;col<count;col++)draw_pong_cup(start+col*gap,y,w,h);
    }
    ui_fill_circle(432,328,14,WHITE);
    ui_circle(432,328,14,BLACK);
    ui_label(24,446-BOTTOM_SAFE_MARGIN,BLACK,"Aim at the far cups. Toss from the near edge.");
    ui_label(24,460-BOTTOM_SAFE_MARGIN,BLUE,"Press joystick SW, Enter, BACK, or MENU to return.");
}
