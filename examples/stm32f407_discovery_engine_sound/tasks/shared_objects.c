#include "shared_objects.h"

/*SYSTEM STATE*/
system_state_t g_system_state;
mutex_t g_mtx_system_state;
semaphore_t g_sem_system_state;

/*AUDIO*/
semaphore_t g_sem_buffer_free;
uint16_t g_audio_buffers[AUDIO_NUM_BUFFERS][AUDIO_BUFFER_SIZE];

void shared_objects_init(void){

	g_system_state.amp = 1.0f;
	g_system_state.freq = 1000;
	g_system_state.wave_type = SINE;
	g_system_state.mode = MODE_COARSE;

	mutex_init(&g_mtx_system_state);
	semaphore_init(&g_sem_buffer_free, 0, AUDIO_NUM_BUFFERS); /*Initial value as 0 to indicate its busy */
}

const char *shared_get_wave_name(wave_type_t type)
{
	switch (type)
	{
	case SINE:
		return "SINE";
	case TRIANGULAR:
		return "TRIANGULAR";
	case SQUARE:
		return "SQUARE";
	case SAWTOOTH:
		return "SAWTOOTH";
	default:
		return "?";
	}
}

const char *shared_get_mode_name(mode_t mode)
{
	if (mode == MODE_FINE){
		return "FINE";
	}

    return "COARSE";
}
