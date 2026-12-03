#ifndef SPORTS_BOWLING_VIEW_H
#define SPORTS_BOWLING_VIEW_H
#include "app/state.h"
void draw_bowling(const AppState *state);
char bowling_roll_mark(const BowlGame *game,int frame,int ball);
#endif
