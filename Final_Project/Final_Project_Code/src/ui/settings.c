#include "settings.h"
#include "app/app.h"
#include "ui/draw.h"
#include "games/bowling/session.h"
#include <stdio.h>
#include <string.h>

void draw_settings(const AppState *d){
    clearLowFrame(0,WHITE);
    ui_title(24,22,BLUE,"PICO SPORTS");
    ui_label(26,56,BLACK,"because ECEs can have fun too!");
    drawHLine(24,78,592,LIGHT_BLUE);
    ui_title(24,100,BLUE,"SETTINGS");
    ui_label(26,136,BLACK,"Type SET name value in the USB terminal.");
    char line[80];
    const char *keys[]={"start_x","aim_deg","speed_gain","hook_gain","friction","hook_start","randomness"};
    const char *limits[]={"-1.3 to 1.3","-10 to 10 deg","0.5 to 2","0 to 3","0 to 1","0 to 0.9","0 to 1"};
    float values[]={d->tuning.start_x,d->tuning.aim_deg,d->tuning.speed_gain,d->tuning.hook_gain,d->tuning.friction,d->tuning.hook_start,d->tuning.randomness};
    for(int i=0;i<7;i++){
        int y=166+i*26;
        snprintf(line,sizeof(line),"%-12s  %+.2f",keys[i],values[i]);ui_label(36,y,BLUE,line);
        ui_label(320,y,BLACK,limits[i]);
    }
    ui_label(26,368,BLACK,"Example: SET aim_deg 2 / SET hook_gain 1.5");
    ui_label(26,390,BLACK,"Press joystick SW to go back. RESET restores defaults.");
    ui_label(26,412,BLACK,"BACK returns. MENU chooses a game. QUIT ends session.");
    drawHLine(24,454-BOTTOM_SAFE_MARGIN,592,LIGHT_BLUE);
    ui_label(26,468-BOTTOM_SAFE_MARGIN,BLUE,"Pico W + MPU6050 / Joystick + USB keyboard / VGA");
}
bool settings_handle_command(const char *line){
    if(strncmp(line,"SET ",4)&&strcmp(line,"RESET")&&strcmp(line,"REPLAY"))return false;
    char key[32],extra;float value;
    bool set=sscanf(line,"SET %31s %f %c",key,&value,&extra)==2;
    if(set)for(char *p=key;*p;p++)if(*p>='A'&&*p<='Z')*p+='a'-'A';
    mutex_enter_blocking(&app_lock);
    bool ok=false;
    if(set)ok=bowl_set(&app.tuning,key,value);
    else if(!strcmp(line,"RESET")){app.tuning=bowl_defaults();ok=true;}
    else if(!strcmp(line,"REPLAY"))ok=app.has_shot;
    if(ok&&app.has_shot&&!strcmp(line,"REPLAY"))bowling_replay();
    mutex_exit(&app_lock);
    puts(ok?"OK,tuning saved for next roll/replay started":"ERR,unknown command, out-of-range value, or no recorded throw");
    return true;
}
