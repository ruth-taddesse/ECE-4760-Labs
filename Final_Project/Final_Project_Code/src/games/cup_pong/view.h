#ifndef SPORTS_CUP_PONG_VIEW_H
#define SPORTS_CUP_PONG_VIEW_H
#include <stdbool.h>
struct AppState;
void draw_cup_pong_view(void);
void draw_cup_pong_game(const struct AppState *state,bool scene_only);
#endif
