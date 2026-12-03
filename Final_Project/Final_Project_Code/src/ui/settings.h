#ifndef SPORTS_SETTINGS_H
#define SPORTS_SETTINGS_H
#include "app/state.h"

void draw_settings(const AppState *state);
bool settings_handle_command(const char *line);
#endif
