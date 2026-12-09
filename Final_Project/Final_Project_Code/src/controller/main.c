#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "pico/stdio_usb.h"
#include "pico/multicore.h"
#include "pico/mutex.h"
#include "hardware/adc.h"
#include "drivers/imu/imu.h"
#include "wireless/radio.h"
#include "controller/orientation.h"
#include "wireless/wifi_config.h"
static mutex_t guard;
static WirePacket shared;
static uint32_t job,job_op,job_owner;
static uint64_t last_command;
static ImuBias bias;
#define RED_BUTTON_GPIO 14
static bool button_down,throw_button_mode;
static uint64_t button_down_at;
static WireSample capture[WIRE_RAW_MAX];
static unsigned capture_count,raw_cursor;
static bool current(uint32_t owner,uint32_t id){
    mutex_enter_blocking(&guard);bool ok=job==id&&job_owner==owner;mutex_exit(&guard);return ok;
}
static void worker(void){
    uint32_t handled=0,owner=0;
    WireSample lead[32];unsigned lead_count=0,lead_errors=0,lead_rail=0;
    uint64_t lead_press=0,lead_next=0;
    for(;;){
        mutex_enter_blocking(&guard);
        uint32_t id=job,host=job_owner,op=job_op;
        bool ready=shared.healthy&&shared.calibrated;
        bool local_hold=button_down&&throw_button_mode;uint64_t local_press=button_down_at;
        mutex_exit(&guard);
        if(id==handled&&host==owner){
            if(ready&&local_hold){
                if(lead_press!=local_press){lead_press=local_press;lead_count=lead_errors=lead_rail=0;lead_next=local_press;}
                uint64_t now=time_us_64();
                if(now>=lead_next&&lead_count>=32)lead_errors++; // delayed authorization must not silently lose motion
                if(now>=lead_next&&lead_count<32){
                    ImuReading r;lead_next=now+10000;
                    if(imu_read(&r)){
                        for(int j=0;j<3;j++){r.a[j]-=bias.a[j];r.g[j]-=bias.g[j];}
                        controller_to_training_frame(&r);
                        WireSample *sample=&lead[lead_count++];sample->elapsed_us=(uint32_t)(now-local_press);
                        memcpy(sample->a,r.a,sizeof(r.a));memcpy(sample->g,r.g,sizeof(r.g));lead_rail+=r.near_rail;
                    }else lead_errors++;
                }
            }
            sleep_ms(1);continue;
        }
        handled=id;owner=host;
        mutex_enter_blocking(&guard);
        shared.request=id;shared.target=host;
        shared.state=op==OP_CAL?CALIBRATING:op==OP_THROW&&ready?RECORDING:shared.healthy?(shared.calibrated?READY:NEED_CAL):SENSOR_ERROR;
        shared.countdown=0;
        if(op==OP_THROW){capture_count=raw_cursor=0;shared.raw_total=0;shared.samples=shared.errors=shared.missed=shared.rail=0;shared.phase=0;}
        mutex_exit(&guard);
        if(op==OP_CAL){
            bool ok=imu_calibrate(&bias);
            mutex_enter_blocking(&guard);
            if(job==id&&job_owner==host){shared.calibrated=ok;shared.state=ok?READY:NEED_CAL;
                snprintf(shared.calibration_error,sizeof(shared.calibration_error),"%.127s",ok?"":imu_calibration_report());}
            mutex_exit(&guard);
            printf("# CAL %s: %s\n",ok?"OK":"FAILED",imu_calibration_report());
        }else if(op==OP_THROW&&ready){
            BowlFeatures features;bowl_features_reset(&features);
            uint32_t samples=0,errors=0,missed=0,rail=0;
            mutex_enter_blocking(&guard);uint64_t begin=button_down_at;bool held=button_down;mutex_exit(&guard);
            uint64_t next=time_us_64();bool too_long=false;
            if(lead_press==begin){
                errors=lead_errors;rail=lead_rail;
                for(unsigned i=0;i<lead_count;i++){
                    capture[capture_count++]=lead[i];samples++;
                    bowl_features_add(&features,lead[i].a,lead[i].g,lead[i].elapsed_us*1e-6f);
                }
                if(lead_count)next=begin+lead[lead_count-1].elapsed_us+10000;
                if(next<time_us_64())next=time_us_64();
            }
            lead_count=0;lead_press=0;
            while(held&&current(host,id)){
                sleep_until(from_us_since_boot(next));
                uint64_t now=time_us_64();
                mutex_enter_blocking(&guard);held=button_down;mutex_exit(&guard);
                if(!held)break;
                if(now-begin>=3000000){too_long=true;break;}
                unsigned gaps=(unsigned)((now-next)/10000);missed+=gaps;next+=((uint64_t)gaps+1)*10000;
                uint64_t elapsed=now-begin;ImuReading r;bool ok=imu_read(&r);
                if(ok){samples++;rail+=r.near_rail;}else errors++;
                if(ok){
                    for(int j=0;j<3;j++){r.a[j]-=bias.a[j];r.g[j]-=bias.g[j];}
                    controller_to_training_frame(&r);
                    if(capture_count<WIRE_RAW_MAX){
                        WireSample *sample=&capture[capture_count++];sample->elapsed_us=(uint32_t)elapsed;
                        memcpy(sample->a,r.a,sizeof(r.a));memcpy(sample->g,r.g,sizeof(r.g));
                    }
                    bowl_features_add(&features,r.a,r.g,elapsed*1e-6f);
                }
                mutex_enter_blocking(&guard);
                shared.state=RECORDING;shared.countdown=0;shared.phase=1;
                shared.samples=samples;shared.errors=errors;shared.missed=missed;shared.rail=rail;
                mutex_exit(&guard);
            }
            BowlThrow shot;
            bool valid=!too_long&&!errors&&!missed&&!rail&&bowl_classify(&features,&shot);
            mutex_enter_blocking(&guard);
            if(job==id&&job_owner==host){shared.state=valid?PLAYING:BAD_CAPTURE;if(valid){shared.shot=shot;shared.raw_total=capture_count;}}
            mutex_exit(&guard);
        }
    }
}
static unsigned axis(unsigned channel){adc_select_input(channel);adc_read();unsigned sum=0;for(int i=0;i<8;i++)sum+=adc_read();return sum/8;}
int main(void){
    stdio_init_all();mutex_init(&guard);
    shared.magic=WIRE_MAGIC;shared.version=WIRE_VERSION;shared.kind=WIRE_STATUS;
    shared.healthy=imu_init();shared.state=shared.healthy?NEED_CAL:SENSOR_ERROR;
    adc_init();adc_gpio_init(26);adc_gpio_init(27);gpio_init(RED_BUTTON_GPIO);gpio_set_dir(RED_BUTTON_GPIO,GPIO_IN);gpio_pull_up(RED_BUTTON_GPIO);
    if(!radio_init(false))panic("Controller Wi-Fi init failed");
    shared.session=radio_session();multicore_launch_core1(worker);
    uint64_t send_at=0,changed=0,down_at=0,debug_at=0;bool raw=false,stable=false,long_sent=false,gesture_press=false;
    uint32_t peer_seq=0,peer=0;
    for(;;){
        radio_poll();uint64_t now=time_us_64();WirePacket cmd;
        if(radio_take(&cmd)&&cmd.target==radio_session()){
            if(cmd.session!=peer||wire_newer(cmd.sequence,peer_seq)){
                peer=cmd.session;peer_seq=cmd.sequence;last_command=now;
                mutex_enter_blocking(&guard);
                throw_button_mode=cmd.phase==1;
                if(cmd.session!=job_owner||cmd.request!=job){job_owner=cmd.session;job=cmd.request;job_op=cmd.operation;}
                mutex_exit(&guard);
            }
        }
        if(last_command&&now-last_command>SPORTS_COMMAND_TIMEOUT_US){
            mutex_enter_blocking(&guard);job_owner=0;job=0;job_op=OP_STOP;throw_button_mode=false;mutex_exit(&guard);
            last_command=0;peer=0;
        }
        bool pressed=!gpio_get(RED_BUTTON_GPIO);
        if(pressed!=raw){raw=pressed;changed=now;}
        if(now-changed>=30000&&stable!=raw){
            stable=raw;
            mutex_enter_blocking(&guard);
            button_down=stable;
            if(stable){
                button_down_at=now;down_at=now;long_sent=false;gesture_press=throw_button_mode;
                if(gesture_press){
                    // Up + red remains a menu shortcut; ordinary holds are throws.
                    if(axis(1)<900){shared.menu_count++;long_sent=true;gesture_press=false;}
                    else shared.select_count++;
                }
            }else if(!long_sent&&!gesture_press)shared.select_count++;
            mutex_exit(&guard);
        }
        if(stable&&!gesture_press&&!long_sent&&now-down_at>=1000000){
            mutex_enter_blocking(&guard);shared.menu_count++;mutex_exit(&guard);long_sent=true;
        }
        if(now>=send_at){
            unsigned x=axis(0),y=axis(1);WirePacket packet;
            mutex_enter_blocking(&guard);shared.joy_x=x;shared.joy_y=y;shared.sequence++;packet=shared;
            packet.raw_count=0;
            if(shared.state==PLAYING&&shared.raw_total){
                if(raw_cursor>=shared.raw_total)raw_cursor=0;
                packet.raw_start=raw_cursor;packet.raw_count=shared.raw_total-raw_cursor;
                if(packet.raw_count>WIRE_RAW_CHUNK)packet.raw_count=WIRE_RAW_CHUNK;
                memcpy(packet.raw,capture+raw_cursor,packet.raw_count*sizeof(WireSample));raw_cursor+=packet.raw_count;
            }
            mutex_exit(&guard);
            radio_send(&packet);send_at=now+20000;
        }
        if(now>=debug_at&&stdio_usb_connected()){
            puts("# SPORTS_CONTROLLER / Pico W / handheld IMU and joystick");
            printf("# IMU init: %s\n",imu_init_report());
            radio_debug_print();
            mutex_enter_blocking(&guard);WirePacket snapshot=shared;mutex_exit(&guard);
            printf("# INPUT x=%lu y=%lu sw=%u clicks=%lu holds=%lu imu=%lu calibrated=%lu\n",
                   (unsigned long)snapshot.joy_x,(unsigned long)snapshot.joy_y,pressed,
                   (unsigned long)snapshot.select_count,(unsigned long)snapshot.menu_count,
                   (unsigned long)snapshot.healthy,(unsigned long)snapshot.calibrated);
            debug_at=now+10000000;
        }
        sleep_us(500);
    }
}
