#include "task_display.h"
#include "shared_objects.h"
#include "syscall.h"
#include "driver_display.h"
#include "mutex.h"

void task_display(void) {

    void driver_display_clear_screen(void);

    while (1)
    {
        mutex_lock(&g_mtx_system_state);

        driver_display_clear_line(0);
        driver_display_set_cursor(0, 0);
        driver_display_write_string("Wave: ");
        driver_display_write_string(shared_get_wave_name(g_system_state.wave_type));

        driver_display_clear_line(1);
        driver_display_set_cursor(1, 0);
        driver_display_write_string("Freq: ");
        driver_display_write_uint(g_system_state.freq);
        driver_display_write_string(" Hz");
       
        driver_display_clear_line(2);
        driver_display_set_cursor(2, 0);
        driver_display_write_string("Ampl: ");
        driver_display_write_uint(g_system_state.amp * 100);
        driver_display_write_string(" %");
        
        driver_display_clear_line(3);
        driver_display_set_cursor(3, 0);
        driver_display_write_string("Mode: ");
        driver_display_write_string(shared_get_mode_name(g_system_state.mode));

        mutex_unlock(&g_mtx_system_state);
        scheduler_task_sleep_ms(300);
    }
    

}