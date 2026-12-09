#ifndef SPORTS_GAME_SESSION_H
#define SPORTS_GAME_SESSION_H
#include "app/state.h"
bool game_view(AppView view);
bool toss_view(AppView view);
bool game_over(const AppState *state);
float game_duration(const AppState *state);
void game_enter(AppView view);
void game_reset(void);
void game_finish_throw(void);
#endif
