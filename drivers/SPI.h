#if !defined __SPI_H
#define __SPI_H

#include "pico/stdlib.h"
#include "hardware/spi.h"

// SPI pin assignments (Table 10.3)
#define SPI_MISO  16
#define SPI_NSS   17
#define SPI_SCK   18
#define SPI_MOSI  19
#define SPI_BAUD  500000   // 500kHz (section 10.11.2.1)

// ---- Milestone 10.12: SPI communication ----
// Exact function names as required by script (section 10.12)
void SPI_Initialize(void);
bool SPI_isEnabled(void);
bool SPI_write(uint8_t address, uint8_t *data, uint8_t length);
bool SPI_read(uint8_t address, uint8_t *dataBuffer, uint8_t length);

#endif
