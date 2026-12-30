#ifndef DRIVER_ADC_H
#define DRIVER_ADC_H


//=== Enable ADC on PE0 ===

void driver_adc_init(void);
void driver_adc_trigger_conversion(void);
void driver_adc_get_raw_value(uint32_t* pui32ADC0Value);
void driver_adc_interrupt_clear(void);
void driver_adc_register_interrupt_callback(void (*callback)(void));

#endif