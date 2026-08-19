#include <stdint.h>
#include <stdbool.h>
#include "driver_can.h"
#include "task_can.h"
#include "mutex.h"
#include "scheduler.h"
#include "shared_objects.h"


typedef struct __attribute__((packed)) {
    uint16_t rpm;
    bool is_motor_on;
} can_audio_payload_t; // maked the compiler not use byte padding, guaranteeing 3 bytes.

can_audio_payload_t can_audio_payload;

void task_can_entry(void){

    while (1) {
        mutex_lock(&g_mtx_system_state);
        can_audio_payload.rpm = g_system_state.rpm;
        can_audio_payload.is_motor_on = g_system_state.is_motor_on;
        mutex_unlock(&g_mtx_system_state);

        driver_can_send_status(0x100, sizeof(can_audio_payload_t), (uint8_t *)&can_audio_payload);

        scheduler_task_sleep_ms(50);
    }
    
}