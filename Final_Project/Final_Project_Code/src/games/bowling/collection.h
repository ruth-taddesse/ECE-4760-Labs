#ifndef SPORTS_COLLECTION_H
#define SPORTS_COLLECTION_H
#include "wireless/wire.h"
enum { COLLECTION_SAVE=10, COLLECTION_RETRY=11, COLLECTION_SKIP=12, COLLECTION_ROWS=13 };
bool collection_command(const char *line);
void collection_adjust(int direction);
void collection_select(void);
void collection_receive(const WirePacket *packet);
void collection_result(void);
void collection_cancel(void);
unsigned collection_total(void);
#endif
