#ifndef SPORTS_TOSS_H
#define SPORTS_TOSS_H
#include "games/bowling/bowling.h"

#define TOSS_POINTS 240
#define BASKETBALL_SHOTS 10
#define CUP_PONG_SHOTS 20
#define BASKETBALL_COURT_HALF_WIDTH 3.0f
#define BASKETBALL_COURT_LENGTH 6.0f
#define BASKETBALL_BACKBOARD_Y 6.25f
#define BASKETBALL_BACKBOARD_TOP 4.3f
#define CUP_PONG_TABLE_HALF_WIDTH .78f
#define CUP_PONG_RACK_BACK_Y 2.7f
#define CUP_PONG_ROW_SPACING .18f
#define CUP_PONG_CUP_SPACING .205f
#define CUP_PONG_CUP_HEIGHT .8f
#define CUP_PONG_RACK_FRONT_Y (CUP_PONG_RACK_BACK_Y-3*CUP_PONG_ROW_SPACING)
typedef struct { float x,y,z,t; } TossPoint;
typedef struct {
    TossPoint points[TOSS_POINTS];
    unsigned count, cups_before;
    float duration;
    int cup;
    bool made, rim, backboard, bounced, side;
    // First event times for synchronized audio; -1 means no event.
    // Basketball out_at means a high overshoot that never returns past the post.
    float rim_at,score_at,out_at;
} TossPath;
typedef struct {
    unsigned attempts, score, cups;
    float aim_x, aim_y;
    bool initialized, over;
} TossGame;

void toss_game_reset(TossGame *game);
void toss_cup_position(unsigned index,float *x,float *y);
float toss_cup_target_y(float aim_y);
void toss_simulate(bool basketball,const BowlThrow *shot,float aim_x,float aim_y,
                   unsigned cups,TossPath *path);
void toss_game_record(TossGame *game,bool basketball,const TossPath *path);
TossPoint toss_sample(const TossPath *path,float seconds);
#endif
