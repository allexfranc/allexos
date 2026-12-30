#include "scheduler.h"
#include <stdint.h>
#include "driver_uart.h"
#include "driver_led.h"

static uint8_t stress_flag = 0;

void task_stress_test_receiver(void) {
    while(1) {
        int cmd = driver_uart_read_noblock();
        
        if (cmd != -1) {
            char c = (char)cmd;
            if (c == '1') {
                stress_flag = 1;
            }else if (c == '0'){
                stress_flag = 0;
            }
        }
        //Pooling 100ms
        scheduler_task_sleep_ms(100);
    }
        
}

void task_stress_test(void){
    volatile float acc = 1.5f;
    volatile float mul = 1.0000001f;
    while (1){
        if (stress_flag){
            acc = acc * mul;
            acc = acc + 0.0001f;
            if (acc > 1000000.0f) {
                acc = 1.5f;
            }
            driver_led_set_red();
        }
        else{
            driver_led_clear_red();
            scheduler_task_sleep_ms(100);
        }
    }
}

