#include "app/app.h"
#include "app/input_source.h"
#include "games/bowling/session.h"
#include "ui/draw.h"
#include "pico/stdlib.h"
#include "radio.h"
#include <stdio.h>

static WirePacket remote_packet;
static uint32_t remote_session,remote_sequence,remote_request=1,remote_operation=OP_STOP;
static uint32_t remote_select_seen,remote_menu_seen,remote_applied;
static uint64_t remote_seen,remote_send_at,remote_request_since;
static bool remote_acked;
static bool remote_connected,remote_press;
void source_request(unsigned op){
    remote_request++;remote_operation=op;remote_applied=0;remote_acked=false;remote_request_since=time_us_64();
}
void source_poll(void){
    radio_poll();uint64_t now=time_us_64();WirePacket p;
    if(radio_take(&p)){
        bool fresh=!remote_connected||p.session!=remote_session;
        if(fresh||wire_newer(p.sequence,remote_sequence)){
            if(fresh){
                source_request(OP_STOP);remote_select_seen=p.select_count;remote_menu_seen=p.menu_count;
                mutex_enter_blocking(&app_lock);app.has_shot=false;mutex_exit(&app_lock);
            }
            remote_session=p.session;remote_sequence=p.sequence;remote_seen=now;remote_connected=true;remote_packet=p;
            healthy=p.healthy;calibrated=p.calibrated;
            mutex_enter_blocking(&app_lock);
            app.sensor_ok=healthy;app.is_calibrated=calibrated;app.wireless_connected=true;
            if(p.target==radio_session()&&p.request==remote_request){
                remote_acked=true;
                if(p.state==PLAYING){
                    if(remote_applied!=p.request){app.shot=p.shot;app.has_shot=true;shot_seed=p.sequence;bowling_finish_throw();remote_applied=p.request;
                        printf("RESULT,%s,power=%.3f,hook=%.3f,peak=%.3f,first_pin=%d,pins_down=%u,frame=%u,roll=%u,score=%u,game_over=%u\n",bowl_labels[app.shot.label],app.shot.power,app.shot.hook,app.shot.peak,app.path.pin+1,app.path.knocked,app.before_roll.frame+1,app.before_roll.ball+1,app.game.total,app.game.over);}
                }else app.state=p.state;
                app.countdown=p.countdown;app.phase=p.phase;app.samples=p.samples;
                app.errors=p.errors;app.missed=p.missed;app.rail=p.rail;
            }
            mutex_exit(&app_lock);
            if(p.target==radio_session()&&p.request==remote_request&&remote_applied!=p.request){
                if(remote_operation==OP_CAL&&(p.state==READY||p.state==NEED_CAL||p.state==SENSOR_ERROR)){
                    remote_applied=p.request;
                    if(p.calibrated)puts("CAL,OK - Controller calibrated. Press SW or Enter to bowl.");
                    else printf("ERR,Calibration failed: %s\n",p.calibration_error);
                }else if(remote_operation==OP_THROW&&(p.state==BAD_CAPTURE||p.state==NEED_CAL||p.state==SENSOR_ERROR)){
                    remote_applied=p.request;printf("ERR,Controller capture failed: I2C=%u gaps=%u rail=%u\n",p.errors,p.missed,p.rail);
                }
            }
            if(p.menu_count!=remote_menu_seen){remote_menu_seen=p.menu_count;remote_select_seen=p.select_count;app_command("MENU");}
            else if(p.select_count!=remote_select_seen){remote_select_seen=p.select_count;remote_press=true;}
        }
    }
    if(remote_connected&&now-remote_seen>1000000){
        remote_connected=false;remote_press=false;healthy=calibrated=false;source_request(OP_STOP);
        mutex_enter_blocking(&app_lock);app.wireless_connected=false;app.sensor_ok=false;app.is_calibrated=false;
        app.state=NEED_CAL;app.has_shot=false;mutex_exit(&app_lock);
        puts("# Controller disconnected; throw cancelled. Waiting for reconnect.");
    }
    if(remote_connected&&!remote_acked&&now-remote_request_since>2000000){
        puts("ERR,Controller did not acknowledge command; cancelling and resynchronizing.");
        source_request(OP_STOP);
        mutex_enter_blocking(&app_lock);app.has_shot=false;app.state=NEED_CAL;mutex_exit(&app_lock);
    }
    if(remote_session&&now>=remote_send_at){
        WirePacket c={0};c.magic=WIRE_MAGIC;c.version=WIRE_VERSION;c.kind=WIRE_COMMAND;
        c.session=radio_session();c.sequence=(uint32_t)(now/1000);c.target=remote_session;
        c.request=remote_request;c.operation=remote_operation;radio_send(&c);remote_send_at=now+100000;
    }
}

bool source_connected(void){return remote_connected;}
unsigned source_axis(unsigned channel){return channel==0?remote_packet.joy_x:remote_packet.joy_y;}
bool source_take_select(void){bool clicked=remote_press;remote_press=false;return clicked;}
void source_debug(void){
    radio_debug_print();
#if defined(PICO_ON_DEVICE) && PICO_ON_DEVICE
    vga_debug_print();
#endif
    printf("# REMOTE connected=%u x=%lu y=%lu clicks=%lu holds=%lu imu=%u calibrated=%u\n",
           remote_connected,(unsigned long)remote_packet.joy_x,(unsigned long)remote_packet.joy_y,
           (unsigned long)remote_packet.select_count,(unsigned long)remote_packet.menu_count,healthy,calibrated);
}
