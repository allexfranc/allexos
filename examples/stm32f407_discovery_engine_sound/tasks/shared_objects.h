#ifndef SHARED_OBJECTS_H
#define SHARED_OBJECTS_H

#include <stdint.h>
#include "mutex.h"
#include "semaphore.h"

#define AUDIO_BUFFER_SIZE 512
#define AUDIO_NUM_BUFFERS 2
#define AUDIO_SAMPLE_RATE   96000 // It can handle a 96k Sample Rate! Cool, right?!
//#define AUDIO_SAMPLE_RATE   48000
#define TOTAL_BUFFER_SIZE (AUDIO_BUFFER_SIZE * AUDIO_NUM_BUFFERS)

typedef enum{
	SINE,
	SQUARE,
	TRIANGULAR,
	SAWTOOTH
} wave_type_t;

typedef enum{
	MODE_COARSE,
	MODE_FINE
} mode_t;

typedef struct{
	uint16_t freq;
	float amp;
	uint8_t mode;
	wave_type_t wave_type;
}system_state_t;

/*System State*/
extern mutex_t g_mtx_system_state;
extern system_state_t g_system_state;
/*Audio Buffers and Semaphores*/
extern semaphore_t g_sem_buffer_free;
extern uint16_t g_audio_buffers[AUDIO_NUM_BUFFERS][AUDIO_BUFFER_SIZE];

void shared_objects_init(void);
const char* shared_get_wave_name(wave_type_t type);
const char* shared_get_mode_name(mode_t mode);

#endif