#ifndef SHARED_OBJECTS_H
#define SHARED_OBJECTS_H

#include <stdbool.h>
#include "mutex.h"

typedef enum{
 SPORT,
 ECO
} driver_mode_t;

typedef struct {
    bool is_motor_on;
    driver_mode_t mode;
    uint16_t rpm;
    int direction;
    float throttle_input;
} system_state_t;

extern system_state_t g_system_state;
extern mutex_t g_mtx_system_state;

void shared_objects_init(void);

#endif