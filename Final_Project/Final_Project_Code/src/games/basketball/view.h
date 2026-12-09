#ifndef SPORTS_BASKETBALL_VIEW_H
#define SPORTS_BASKETBALL_VIEW_H
#include <stdbool.h>
struct AppState;
void draw_basketball_view(void);
void draw_basketball_game(const struct AppState *state,bool scene_only);
#endif
