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
void game_choose_players(AppView view);
void game_start_players(unsigned count);
void game_update_turn(void);
void game_store_player(void);
const MultiplayerGame *game_players(const AppState *state);
#endif
