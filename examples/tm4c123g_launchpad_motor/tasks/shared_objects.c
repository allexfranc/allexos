#include "shared_objects.h"

system_state_t g_system_state;
mutex_t g_mtx_system_state;

void shared_objects_init(void){
    mutex_init(&g_mtx_system_state);
    g_system_state.is_motor_on = false;
    g_system_state.mode = ECO;
    g_system_state.rpm = 0;
    g_system_state.direction = 0;
    g_system_state.throttle_input = 0.0f;
}