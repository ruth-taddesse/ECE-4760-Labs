#ifndef SPORTS_AUDIO_H
#define SPORTS_AUDIO_H
#include <stdbool.h>
enum { AUDIO_SILENT,AUDIO_THEME,AUDIO_PINS,AUDIO_STRIKE };
void audio_init(void);
void audio_play(unsigned clip);
bool audio_command(const char *line);
void audio_update(void);
#endif
