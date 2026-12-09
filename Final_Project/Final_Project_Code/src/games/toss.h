#ifndef SPORTS_TOSS_H
#define SPORTS_TOSS_H
#include "games/bowling/bowling.h"

#define TOSS_POINTS 240
#define BASKETBALL_SHOTS 10
#define CUP_PONG_SHOTS 20
typedef struct { float x,y,z,t; } TossPoint;
typedef struct {
    TossPoint points[TOSS_POINTS];
    unsigned count, cups_before;
    float duration;
    int cup;
    bool made, rim, backboard, bounced, side;
} TossPath;
typedef struct {
    unsigned attempts, score, cups;
    float aim_x, aim_y;
    bool initialized, over;
} TossGame;

void toss_game_reset(TossGame *game);
void toss_cup_position(unsigned index,float *x,float *y);
void toss_simulate(bool basketball,const BowlThrow *shot,float aim_x,float aim_y,
                   unsigned cups,TossPath *path);
void toss_game_record(TossGame *game,bool basketball,const TossPath *path);
TossPoint toss_sample(const TossPath *path,float seconds);
#endif
