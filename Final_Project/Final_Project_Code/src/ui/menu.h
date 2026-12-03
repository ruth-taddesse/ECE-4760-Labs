#ifndef SPORTS_MENU_H
#define SPORTS_MENU_H
#include "app/state.h"

void draw_menu(const AppState *state);
void draw_quit(const AppState *state);
bool menu_handle_command(const char *line);
#endif
