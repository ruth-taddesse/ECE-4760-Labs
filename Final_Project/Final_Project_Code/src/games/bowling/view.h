#ifndef SPORTS_BOWLING_VIEW_H
#define SPORTS_BOWLING_VIEW_H
#include "app/state.h"
void draw_bowling(const AppState *state);
// Refresh only the lane while an unchanged roll is playing.
void draw_bowling_animation(const AppState *state);
const char *bowling_path_result(const BowlPath *path);
char bowling_roll_mark(const BowlGame *game,int frame,int ball);
#endif
