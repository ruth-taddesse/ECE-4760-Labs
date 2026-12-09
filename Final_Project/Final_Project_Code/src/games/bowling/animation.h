#ifndef SPORTS_BOWLING_ANIMATION_H
#define SPORTS_BOWLING_ANIMATION_H
#include "app/state.h"
typedef struct { int x,y,r; } BowlBallSprite;
typedef struct { int x,y; bool visible,down; } BowlPinSprite;
int bowling_project_x(float x,float y);
int bowling_project_y(float y);
void bowling_cache_deck(void);
void bowling_cache_ball(const BowlBallSprite *ball,const BowlPinSprite pins[10],unsigned last,unsigned standing);
bool bowling_update_sprites(const AppState *state,const BowlBallSprite *ball,
                           const BowlPinSprite pins[10],unsigned last,unsigned standing,
                           void (*overview)(unsigned));
#endif
