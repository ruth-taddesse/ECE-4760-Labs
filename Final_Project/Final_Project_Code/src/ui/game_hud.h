#ifndef SPORTS_GAME_HUD_H
#define SPORTS_GAME_HUD_H
#include "app/state.h"
float toss_elapsed(const AppState *state);
bool toss_complete(const AppState *state);
void draw_toss_hud(const AppState *state,bool basketball);
void draw_aim_marker(int x,int y);
#endif
