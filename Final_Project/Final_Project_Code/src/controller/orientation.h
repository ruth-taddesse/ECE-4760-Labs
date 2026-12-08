#ifndef SPORTS_CONTROLLER_ORIENTATION_H
#define SPORTS_CONTROLLER_ORIENTATION_H
#include "drivers/imu/imu.h"
// Current mount: +X left, +Y toward player, +Z up.
// Training mount confirmed by user: +X right, +Y away, +Z up.
// Apply after subtracting bias measured in the sensor's native frame.
static inline void controller_to_training_frame(ImuReading *r){
    for(int axis=0;axis<2;axis++){r->a[axis]=-r->a[axis];r->g[axis]=-r->g[axis];}
}
#endif
