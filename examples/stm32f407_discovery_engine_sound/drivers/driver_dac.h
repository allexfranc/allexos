#ifndef DRIVER_DAC_H
#define DRIVER_DAC_H

#include <stdint.h>

/**
 * @brief Initializes the complete DAC pipeline hardware.
 * Calls all internal init functions for TIM6, DAC1, and DMA1.
 * @param sample_rate_hz The desired output sample rate (e.g., 48000 or 96000).
 */
void driver_dac_pipeline_init(uint32_t sample_rate_hz);

/**
 * @brief Starts a new DMA transfer to the DAC.
 *
 * @param memory_address Pointer to the source buffer (e.g., g_audio_buffers[0]).
 * @param size           Number of items to transfer (e.g., AUDIO_BUFFER_SIZE).
 */
void driver_dac_pipeline_start(void* memory_address, uint32_t size);

#endif