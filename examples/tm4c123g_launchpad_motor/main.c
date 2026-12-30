//=== allexOS API ===
#include "allexos_api.h"
//=== DRIVERS ===
#include "driver_led.h"
#include "driver_uart.h"
#include "driver_adc.h"
#include "driver_board_button.h"
#include "driver_pwm.h"
#include "driver_motor_direction.h"
#include "driver_qei.h"
#include "driver_can.h"
//=== TASKS ===
#include "shared_objects.h"
#include "task_motor_input.h"
#include "task_motor_output.h"
#include "task_motor_on_off.h"
#include "task_led.h"
#include "task_motor_rpm.h"
#include "task_debug.h"
#include "task_can.h"

//=== PE0 -> Enable ADC  ===
//=== PF4 -> BOARD SW1 ===
//=== PB6 -> PWM0 output ===
//=== PA0, PA1 -> UART ===
//=== PE1, PE2 -> Engine AIN1 e AIN2 ===
//=== PC5, PC6 -> QEI
//=== PB4, PB5 -> CAN RX, CAN TX

int main(void){
    //---------------- allexos init ----------------//
    allexos_init();

    //---- driver initialization ---//
    driver_uart_init(115200);
    driver_leds_init();
    driver_adc_init();
    driver_pwm_init();
    driver_board_button_init();
    driver_motor_direction_init();
    driver_qei_init();
    driver_can_init();

    //-----tasks initialization----//
    /////////////////////////////////
    task_motor_input_init();
    shared_objects_init();
    task_motor_on_off_init();

    //-----tasks addition---------//
    allexos_add_task(task_motor_input_entry, 512, "INPUT", PRIORITY_MEDIUM);
    allexos_add_task(task_motor_output_entry, 512, "OUTPUT", PRIORITY_MEDIUM);
    allexos_add_task(task_motor_on_off_entry, 512, "ON_OFF", PRIORITY_HIGH);
    allexos_add_task(task_motor_rpm_entry, 512, "RPM", PRIORITY_MEDIUM);
    allexos_add_task(task_debug_entry, 512, "DEBUG", PRIORITY_LOW);
    allexos_add_task(task_can_entry, 512, "CAN", PRIORITY_MEDIUM);
    //--------------- allexos start ---------------//
    allexos_start();

    //---------------------------------------------//
    while(1);
}