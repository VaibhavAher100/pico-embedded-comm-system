#include "adc_sensor.h"
#include "hardware/adc.h"

// ---- Milestone 9.5: internal temperature sensor ----

void adc_initialise(void) {
    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(ADC_TEMP_CHANNEL);
}

// Temperature in hundredths of a degree C, e.g. 2543 = 25.43 C.
uint32_t adc_getTemp(void) {
    uint16_t raw = adc_read();                       // 12-bit, returned as 16-bit
    float voltage = raw * 3.3f / 65536.0f;
    float temp    = 27.0f - (voltage - 0.706f) / 0.001721f;
    return (uint32_t)(temp * 100);
}
