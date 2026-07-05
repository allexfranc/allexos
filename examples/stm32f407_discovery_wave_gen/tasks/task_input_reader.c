#include <stdint.h>

#include "syscall.h"
#include "semaphore.h"
#include "timer.h"
#include "shared_objects.h"
#include "driver_uart.h"
#include "driver_adc.h"
#include "driver_button.h"
#include "mutex.h"

#define FILTER_ALPHA 			0.5f
#define FREQUENCY_MIN_HZ      	23
#define FREQUENCY_MAX_HZ		20000
#define ADC_THRESHOLD           12.0f // Só atualiza se o ADC mudar mais de 10 unidades (de 4095)

static volatile uint16_t adc_last_read_value;
static volatile uint8_t button_toggle_mode_pressed_flag = 0;
static volatile uint8_t button_change_wave_pressed_flag = 0;	

static timer_t timer_wave_debounce;
static timer_t timer_mode_debounce;
static semaphore_t semaphore_adc_done;

void ADC_IRQHandler(void) {
	adc_last_read_value = driver_adc_read_regular(); //must read the value to lower the interrupt flag!
	if(semaphore_release_from_isr(&semaphore_adc_done) == 0){
		scheduler_set_PendSV_reset_countdown();
	}
}

void EXTI0_IRQHandler(void){
	driver_disable_exti0_request();
	driver_reset_ext0_request();
	button_change_wave_pressed_flag = 1;
}

void EXTI1_IRQHandler(void){
	driver_disable_exti1_request();
	driver_reset_ext1_request();
	button_toggle_mode_pressed_flag = 1;
}

void button_change_wave_debouncer(void){
	driver_enable_exti0_request();
}

void button_toggle_mode_pressed_debouncer(void){
	driver_enable_exti1_request();
}

static float abs_float(float val) {
    return (val < 0.0f) ? -val : val;
}

static float normalize_value_to_one(float adc_value){
	float normalized = adc_value/4095.0f;
	if(normalized < 0.01f){
		return 0.0f;
	}
	if(normalized > 0.99f){
		return 1.0f;
	}
	
    return (normalized - 0.01f) / (0.99f - 0.01f);
}

static uint16_t map_value_to_frequency_coarse(float adc_value){
	float normalized = normalize_value_to_one(adc_value);
	float curved = normalized * normalized;
	uint16_t freq = FREQUENCY_MIN_HZ + (uint16_t)(FREQUENCY_MAX_HZ - FREQUENCY_MIN_HZ)*curved;
	return freq;
}
static uint16_t map_value_to_frequency_fine(float locked_freq, float adc_value){
	float normalized = adc_value/4095.0f;
	
	float offset = (normalized - 0.5f)*1000.0f;
	
	uint16_t freq = (uint16_t)(locked_freq + offset);
	if(freq <= FREQUENCY_MIN_HZ){
		freq = FREQUENCY_MIN_HZ;
	}
	return freq;
}

//TODO review this
static float map_value_to_amp_coarse(float adc_value){
	return 	normalize_value_to_one(adc_value);
}

void task_input_reader_init(){
	semaphore_init(&semaphore_adc_done, SEM_BUSY, 1);
	timer_init(&timer_wave_debounce, 500, (timer_callback_t)button_change_wave_debouncer, NULL, 0);
	timer_init(&timer_mode_debounce, 500, (timer_callback_t)button_toggle_mode_pressed_debouncer, NULL, 0);
}

void task_input_reader_entry(void){
	uint8_t channel_to_read[1];
	uint16_t freq_raw_adc_value;
	uint16_t amp_raw_adc_value;
	
	static float freq_smooth_adc_value = -1.0f;
	static float amp_smooth_adc_value = -1.0f;
	static float last_used_freq_adc = -1.0f;
	static float last_used_amp_adc = -1.0f;
	
	static mode_t current_mode = MODE_COARSE;
	static float locked_freq_value = FREQUENCY_MIN_HZ;	
	
	static uint16_t final_freq = FREQUENCY_MIN_HZ;
	static float final_amp = 0.0f;
	static wave_type_t selected_wave = 0;
	
    while(1) {
		channel_to_read[0] = 2;
		driver_adc_set_regular_sequence(1, channel_to_read);
		driver_adc_start_conversion_regular();
		semaphore_acquire(&semaphore_adc_done);
		freq_raw_adc_value = adc_last_read_value;

		channel_to_read[0] = 3;
		driver_adc_set_regular_sequence(1, channel_to_read);
		driver_adc_start_conversion_regular();
		semaphore_acquire(&semaphore_adc_done);
		amp_raw_adc_value = adc_last_read_value;	

		//Init freq values
		if(freq_smooth_adc_value < 0.0f){
			freq_smooth_adc_value = freq_raw_adc_value;
			amp_smooth_adc_value = amp_raw_adc_value;
			last_used_freq_adc = freq_raw_adc_value;
			last_used_amp_adc = amp_raw_adc_value;
			//Forces the first conversion so they dont get stuck at zero
			final_freq = map_value_to_frequency_coarse(freq_smooth_adc_value);
            final_amp = map_value_to_amp_coarse(amp_smooth_adc_value);
		}
		
		// Low Pass Filter!
		freq_smooth_adc_value = (1.0f - FILTER_ALPHA)*freq_smooth_adc_value + FILTER_ALPHA*freq_raw_adc_value;
        amp_smooth_adc_value = (1.0f - FILTER_ALPHA)*amp_smooth_adc_value + FILTER_ALPHA*amp_raw_adc_value;
		
		if(button_toggle_mode_pressed_flag == 1){
			
			button_toggle_mode_pressed_flag = 0;
			timer_start(&timer_mode_debounce);
			if(current_mode == MODE_COARSE){
				current_mode = MODE_FINE;
				locked_freq_value = final_freq;
			}
			else{
				current_mode = MODE_COARSE;
			}
		}
		
		if(button_change_wave_pressed_flag == 1){
			button_change_wave_pressed_flag = 0;
			timer_start(&timer_wave_debounce);
			selected_wave = (selected_wave + 1)%4;
		}
		
		
		if(abs_float(freq_smooth_adc_value - last_used_freq_adc) > ADC_THRESHOLD) {
			
			if(current_mode == MODE_COARSE){
				final_freq = map_value_to_frequency_coarse(freq_smooth_adc_value);
			} else {
				final_freq = map_value_to_frequency_fine(locked_freq_value, freq_smooth_adc_value);
			}
			last_used_freq_adc = freq_smooth_adc_value;
		}

		if(abs_float(amp_smooth_adc_value - last_used_amp_adc) > ADC_THRESHOLD) {
			final_amp = map_value_to_amp_coarse(amp_smooth_adc_value);
			last_used_amp_adc = amp_smooth_adc_value;
		}
		
		if(g_system_state.freq != final_freq || g_system_state.amp != final_amp || 
		g_system_state.mode != current_mode	|| g_system_state.wave_type != selected_wave){
			mutex_lock(&g_mtx_system_state);
			g_system_state.freq = final_freq;
			g_system_state.amp = final_amp;
			g_system_state.mode = current_mode;
			g_system_state.wave_type = selected_wave;
			mutex_unlock(&g_mtx_system_state);			
		}

		//For debug purposes
		/*
		uint16_t debug_freq, debug_mode, debug_wave;
        float debug_amp;

        mutex_lock(&g_mtx_system_state);
        debug_freq = g_system_state.freq;
        debug_amp = g_system_state.amp;
        debug_wave = g_system_state.wave_type;
        debug_mode = g_system_state.mode;
        mutex_unlock(&g_mtx_system_state);
        
		uint16_t amp_percent = (uint16_t)(debug_amp * 100.0f);
		usart_print_value("Freq: ", debug_freq);
		usart_print_value("Amp: ", amp_percent);
		usart_print_value("Wave: ", debug_wave);
		usart_print_value("Mode: ", debug_mode);
		*/
	
        scheduler_task_sleep_ms(50);
    }
}

