#ifndef DRIVER_ADC_H
#define DRIVER_ADC_H

void driver_adc_init(void);
//void driver_adc

uint32_t driver_adc_read_regular();
void driver_adc_set_regular_sequence(uint8_t length, uint8_t channel[]);
void driver_adc_start_conversion_regular();



#endif