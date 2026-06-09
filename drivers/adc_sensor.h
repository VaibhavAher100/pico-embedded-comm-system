#if !defined __ADC_SENSOR_H
#define __ADC_SENSOR_H

#include "pico/stdlib.h"

// ADC channel 4 = internal temperature sensor (section 9.3)
#define ADC_TEMP_CHANNEL 4

// ---- Milestone 9.5: internal temperature sensor ----
void     adc_initialise(void);
uint32_t adc_getTemp(void);

#endif
