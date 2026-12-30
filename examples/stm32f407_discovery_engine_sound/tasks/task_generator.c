#include "task_generator.h"
#include "shared_objects.h"
#include "sine_wave_table.h"
#include "driver_dac.h"
#include <stdint.h>
#include <libopencm3/stm32/dma.h>
#include <libopencm3/cm3/nvic.h>
#include "syscall.h"
#include "mutex.h"

#define WAVE_RESOLUTION    SINE_LUT_SIZE
#define WAVE_HALF_RES     WAVE_RESOLUTION/2

static wave_type_t selected_wave;
static uint16_t selected_freq;
static float selected_amp;
static uint8_t buffer_to_fill = 0;

static void fill_saw_tooth(uint16_t* wave_value, uint16_t* wave_step);
static void fill_sine_wave(uint16_t* wave_phase, uint16_t* wave_step);
static void fill_square_wave(uint16_t* wave_phase, uint16_t* wave_step);
static void fill_triangular_wave(uint16_t* wave_phase, uint16_t* wave_step);

void task_generator_entry() {

    scheduler_task_sleep_ms(50); //sleep and wait for the first read of the input

    //initial read
    mutex_lock(&g_mtx_system_state);
    selected_wave = g_system_state.wave_type;
    selected_freq = g_system_state.freq;
    selected_amp = g_system_state.amp;
    mutex_unlock(&g_mtx_system_state);

    uint16_t wave_value = 0;
    uint16_t wave_step =(uint16_t)(((uint32_t)selected_freq * WAVE_RESOLUTION) / AUDIO_SAMPLE_RATE);
        
    for(uint16_t i = 0; i < TOTAL_BUFFER_SIZE; i++){
        g_audio_buffers[0][i] = 2048; // Middle of the scale (DC offset) to avoid cracks
    }

    //START: Init circular DMA.
    driver_dac_pipeline_start(
        (void*)g_audio_buffers, 
        TOTAL_BUFFER_SIZE
    );

    while(1){

        // Read the system data
        mutex_lock(&g_mtx_system_state);
        selected_wave = g_system_state.wave_type;
        selected_freq = g_system_state.freq;
        selected_amp = g_system_state.amp;
        mutex_unlock(&g_mtx_system_state);

        //Calculate the wave step forgiven freq
        wave_step = (4096 * selected_freq) / AUDIO_SAMPLE_RATE;

        if (wave_step == 0 && selected_freq > 0) {
            wave_step = 1;
        }

        //Wait for a free buffer
        semaphore_acquire(&g_sem_buffer_free);

        switch (selected_wave)
        {
            case SAWTOOTH:
                fill_saw_tooth(&wave_value, &wave_step);
                break;
            case SINE:
                fill_sine_wave(&wave_value, &wave_step);
                break;
            case SQUARE:
                fill_square_wave(&wave_value, &wave_step);
                break;
            case TRIANGULAR:
                fill_triangular_wave(&wave_value, &wave_step);
                break;
            default:
                break;
        }

        buffer_to_fill = 1 - buffer_to_fill;
    }
}

static void fill_saw_tooth(uint16_t* wave_value, uint16_t* wave_step){
     for(int i=0; i<AUDIO_BUFFER_SIZE; i++){
        g_audio_buffers[buffer_to_fill][i] = *wave_value * selected_amp;
        *wave_value = (*wave_value + *wave_step) & 0x0FFF;
    }
}

static void fill_sine_wave(uint16_t* wave_phase, uint16_t* wave_step){
    for(int i=0; i<AUDIO_BUFFER_SIZE; i++){ 
        g_audio_buffers[buffer_to_fill][i] = sine_lut[*wave_phase] * selected_amp;
        *wave_phase = (*wave_phase + *wave_step) & 0x0FFF;
    }
}

static void fill_square_wave(uint16_t* wave_value, uint16_t* wave_step){
    for (uint16_t i = 0; i < AUDIO_BUFFER_SIZE; i++) {
        if (*wave_value<WAVE_HALF_RES){
            g_audio_buffers[buffer_to_fill][i] = 0x0FFF * selected_amp;
        }
        else{
            g_audio_buffers[buffer_to_fill][i] = 0;
        }
        *wave_value = (*wave_value + *wave_step) & 0x0FFF;
    }
}

static void fill_triangular_wave(uint16_t* wave_value, uint16_t* wave_step){
    for (uint16_t i = 0; i < AUDIO_BUFFER_SIZE; i++) {
        uint16_t raw_val;

        if (*wave_value < WAVE_HALF_RES){
            raw_val = (*wave_value) * 2; 
        }
        else{
            raw_val = (0x0FFF - *wave_value) * 2; 
        }
        g_audio_buffers[buffer_to_fill][i] = (uint16_t)(raw_val * selected_amp);

        *wave_value = (*wave_value + *wave_step) & 0x0FFF;
    }
}

void DMA1_Stream5_IRQHandler(){
    if (dma_get_interrupt_flag(DMA1, DMA_STREAM5, DMA_HTIF)) {
        dma_clear_interrupt_flags(DMA1, DMA_STREAM5, DMA_HTIF);
        
        if (semaphore_release_from_isr(&g_sem_buffer_free) == 0) {
            scheduler_set_PendSV_reset_countdown();
        }
    }

    if (dma_get_interrupt_flag(DMA1, DMA_STREAM5, DMA_TCIF)) {
        dma_clear_interrupt_flags(DMA1, DMA_STREAM5, DMA_TCIF);
        
        if (semaphore_release_from_isr(&g_sem_buffer_free) == 0) {
            scheduler_set_PendSV_reset_countdown();
        }
    }

}