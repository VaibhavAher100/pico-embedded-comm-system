#include "SPI.h"
#include "hardware/gpio.h"

static bool spi_enabled = false;

// ---- Milestone 10.12: SPI communication ----

// Initialize SPI in master mode (section 10.11.2.1)
void SPI_Initialize(void) {
    // Step 1: Init SPI controller at 500kHz, master mode
    spi_init(spi0, SPI_BAUD);

    // Step 2: Set GPIO functions for MISO, MOSI, SCK
    gpio_set_function(SPI_MISO, GPIO_FUNC_SPI);
    gpio_set_function(SPI_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(SPI_MOSI, GPIO_FUNC_SPI);

    // Step 3: Init NSS (slave select) as GPIO output, start HIGH (inactive)
    gpio_init(SPI_NSS);
    gpio_set_dir(SPI_NSS, GPIO_OUT);
    gpio_put(SPI_NSS, true);

    spi_enabled = true;
}

bool SPI_isEnabled(void) {
    return spi_enabled;
}

// Write data to transceiver register (section 10.11.2.2)
// MSB of address = 1 for write access
bool SPI_write(uint8_t address, uint8_t *data, uint8_t length) {
    if (!spi_enabled) return false;

    // Set MSB to 1 = write access (section 10.11.1)
    uint8_t write_addr = address | 0x80;

    // Activate slave (NSS LOW)
    gpio_put(SPI_NSS, false);

    // Send address byte
    spi_write_blocking(spi0, &write_addr, 1);

    // Send data bytes
    spi_write_blocking(spi0, data, length);

    // Deactivate slave (NSS HIGH)
    gpio_put(SPI_NSS, true);

    return true;
}

// Read data from transceiver register (section 10.11.2.2)
// MSB of address = 0 for read access
bool SPI_read(uint8_t address, uint8_t *dataBuffer, uint8_t length) {
    if (!spi_enabled) return false;

    // Clear MSB = 0 = read access (section 10.11.1)
    uint8_t read_addr = address & 0x7F;

    // Activate slave (NSS LOW)
    gpio_put(SPI_NSS, false);

    // Send address byte
    spi_write_blocking(spi0, &read_addr, 1);

    // Read data bytes (repeated_tx_data = 0 as per section 10.12)
    spi_read_blocking(spi0, 0, dataBuffer, length);

    // Deactivate slave (NSS HIGH)
    gpio_put(SPI_NSS, true);

    return true;
}
