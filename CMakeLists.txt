cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(pemsy C CXX ASM)
pico_sdk_init()

add_executable(pemsy
    app/main.c
    drivers/led.c
    drivers/lcd.c
    drivers/encoder.c
    drivers/adc_sensor.c
    drivers/SPI.c
    drivers/transceiver.c
    drivers/rfm69c.c
)
target_include_directories(pemsy PRIVATE app drivers)
pico_enable_stdio_usb(pemsy 1)
pico_add_extra_outputs(pemsy)
target_link_libraries(pemsy pico_stdlib hardware_pwm hardware_irq hardware_adc hardware_spi)
