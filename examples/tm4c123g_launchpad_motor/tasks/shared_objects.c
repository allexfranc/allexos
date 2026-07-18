#include "shared_objects.h"

system_state_t g_system_state;

void shared_objects_init(void){
    g_system_state.mode = ECO;
    g_system_state.throttle_input = 0.0f;
}