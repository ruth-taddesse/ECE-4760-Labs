#ifndef SPORTS_SETTINGS_H
#define SPORTS_SETTINGS_H
#include "app/state.h"

void draw_settings(const AppState *state);
void draw_bowling_tuning(const AppState *state);
void tuning_adjust(int direction);
bool settings_handle_command(const char *line);
#endif
