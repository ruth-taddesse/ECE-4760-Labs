#define SPORTS_TEST_WIRELESS 1
void panic(const char *fmt,...);
#include "bowling_native.c"
#include "../src/wireless/ground_link.c"
static WirePacket queued,sent;
static bool queued_ready;
void panic(const char *fmt,...){(void)fmt;abort();}
bool radio_init(bool ground){(void)ground;return true;}
void radio_poll(void){}
uint32_t radio_session(void){return 123;}
void radio_debug_print(void){}
bool radio_take(WirePacket *p){if(!queued_ready)return false;*p=queued;queued_ready=false;return true;}
void radio_send(const WirePacket *p){sent=*p;}
static void deliver(WirePacket *p,uint64_t now){queued=*p;queued_ready=true;mock_time=now;source_poll();}
int test_remote(void){
    memset(&app,0,sizeof(app));app.tuning=bowl_defaults();app.view=HOME_VIEW;
    remote_connected=false;remote_session=0;remote_request=1;remote_send_at=0;remote_press=false;
    WirePacket p={0};p.magic=WIRE_MAGIC;p.version=WIRE_VERSION;p.kind=WIRE_STATUS;
    p.session=77;p.sequence=1;p.state=READY;p.healthy=p.calibrated=1;p.joy_x=p.joy_y=2048;
    deliver(&p,100000);if(!remote_connected||sent.operation!=OP_STOP||sent.target!=77)return 1;
    p.target=123;p.request=remote_request;p.sequence++;deliver(&p,120000);
    if(app.state!=READY)return 2;
    // The remote joystick reaches the original spatial navigation code.
    p.joy_x=4095;p.sequence++;deliver(&p,140000);update_joystick(mock_time);
    if(app.menu_index!=1||app.tuning.start_x!=0)return 3;
    p.joy_x=2048;p.select_count++;p.sequence++;deliver(&p,160000);update_joystick(mock_time);
    if(app.view!=BASKETBALL_VIEW)return 4;
    p.sequence++;deliver(&p,180000);update_joystick(mock_time);
    if(app.view!=BASKETBALL_VIEW)return 5; // repeated button count does not click again
    app_command("MENU");app_command("1");app_command("THROW");
    uint32_t requested=remote_request;
    if(remote_operation!=OP_THROW||app.state!=COUNTDOWN)return 6;
    p.state=PLAYING;p.shot.power=.5f;p.shot.hook=0;p.shot.label=1;
    p.request=requested-1;p.sequence++;deliver(&p,200000);
    if(app.has_shot)return 7; // stale result must not bowling_replay
    p.request=requested;p.sequence++;deliver(&p,220000);
    if(!app.has_shot||app.path.pin!=0)return 8;
    BowlGame score=app.game;
    uint64_t animation=app.animation_start;
    p.sequence++;deliver(&p,240000);if(app.animation_start!=animation||memcmp(&score,&app.game,sizeof(score)))return 9;
    p.sequence--;p.state=READY;deliver(&p,260000);if(app.state!=PLAYING)return 10;
    // Hold-menu cancels a capture through the same app_command path.
    app.path.duration=0; // completed animation permits the next roll
    app_command("THROW");p.sequence+=2;p.menu_count++;deliver(&p,280000);
    if(app.view!=HOME_VIEW||remote_operation!=OP_STOP)return 11;
    mock_time=1400000;source_poll();if(remote_connected||app.has_shot||healthy)return 12;
    p.session=88;p.sequence=1;p.select_count=100;p.menu_count=100;deliver(&p,1500000);
    if(!remote_connected||remote_press||remote_operation!=OP_STOP)return 13;
    // Calibration acknowledgement/completion is asynchronous.
    app_command("MENU");app_command("1");app_command("CAL");
    p.target=123;p.request=remote_request;p.sequence++;p.state=CALIBRATING;p.calibrated=0;
    deliver(&p,1520000);if(app.state!=CALIBRATING||!remote_acked)return 14;
    p.sequence++;p.state=READY;p.calibrated=1;deliver(&p,1540000);
    if(app.state!=READY||!calibrated||remote_applied!=p.request)return 15;
    return 0;
}
int test_remote_joystick_without_imu(void){
    memset(&app,0,sizeof(app));app.tuning=bowl_defaults();app.view=HOME_VIEW;
    remote_connected=false;remote_session=0;remote_request=1;remote_send_at=0;remote_press=false;
    app_input_init(0);
    WirePacket p={0};p.magic=WIRE_MAGIC;p.version=WIRE_VERSION;p.kind=WIRE_STATUS;
    p.session=99;p.state=SENSOR_ERROR;p.joy_x=p.joy_y=2048;
    uint64_t now=2000000;
    deliver(&p,now);update_joystick(now);
    // Missing IMU must not gate menu input. Exercise all four directions.
    const unsigned moves[][3]={
        {4095,2048,1},{2048,2048,1},{0,2048,0},{2048,2048,0},
        {2048,0,3},{2048,2048,3},{2048,4095,0},{2200,1900,0}
    };
    for(unsigned i=0;i<sizeof(moves)/sizeof(moves[0]);i++){
        p.joy_x=moves[i][0];p.joy_y=moves[i][1];p.sequence++;
        now+=20000;deliver(&p,now);update_joystick(now);
        if(app.menu_index!=moves[i][2]||healthy)return (int)i+1;
    }
    p.select_count++;p.sequence++;now+=20000;deliver(&p,now);update_joystick(now);
    if(app.view!=BOWLING_VIEW||app.state!=SENSOR_ERROR)return 10;
    // A duplicate count must not perform a second selection.
    p.sequence++;now+=20000;deliver(&p,now);update_joystick(now);
    if(remote_press)return 11;
    app_command("MENU");unsigned selection=app.menu_index;
    mock_time=now+1000001;source_poll();update_joystick(mock_time);
    if(remote_connected||app.menu_index!=selection)return 12;
    // Old axis data must not navigate after disconnect.
    remote_packet.joy_x=4095;
    update_joystick(mock_time+20000);
    if(app.menu_index!=selection)return 13;
    return 0;
}

int test_remote_match(void){
    memset(&app,0,sizeof(app));bowl_game_reset(&app.game);app.tuning=bowl_defaults();app.view=HOME_VIEW;
    remote_connected=false;remote_session=0;remote_request=1;remote_send_at=0;remote_press=false;
    WirePacket p={0};p.session=111;p.healthy=p.calibrated=1;p.state=READY;p.joy_x=p.joy_y=2048;
    uint64_t now=100000;p.sequence=1;deliver(&p,now);
    p.target=123;p.request=remote_request;p.sequence++;deliver(&p,now+=20000);app_command("1");
    for(int i=0;i<12;i++){
        app_command("THROW");if(app.state!=COUNTDOWN)return 1;
        p.state=PLAYING;p.shot.power=.5f;p.shot.label=1;p.request=remote_request;p.sequence++;
        deliver(&p,now+=20000);
        if(app.path.knocked!=10)return 2;
        BowlGame saved=app.game;p.sequence++;deliver(&p,now+=20000);
        if(memcmp(&saved,&app.game,sizeof(saved)))return 3;
        app.path.duration=0; // advance past playback without waiting in a host test
        if(i==0){
            app_command("THROW");p.state=BAD_CAPTURE;p.request=remote_request;p.sequence++;
            deliver(&p,now+=20000);
            if(memcmp(&saved,&app.game,sizeof(saved)))return 4;
        }
    }
    if(!app.game.over||app.game.total!=300)return 5;
    app_command("THROW");
    if(app.game.over||app.game.total||remote_operation!=OP_STOP)return 6;
    return 0;
}
