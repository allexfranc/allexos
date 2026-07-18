#ifndef SHARED_OBJECTS_H
#define SHARED_OBJECTS_H

typedef enum{
 SPORT,
 ECO
} driver_mode_t;

typedef struct {
 driver_mode_t mode;
 float throttle_input;
} system_state_t;

extern system_state_t g_system_state;

void shared_objects_init(void);

#endif