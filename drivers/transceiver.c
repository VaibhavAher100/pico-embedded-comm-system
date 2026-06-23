/*
#include "transceiver.h"
#include "pico/stdlib.h"
#include "SPI.h"
#include "encoder.h"
#include "hardware/gpio.h"
#include "hardware/irq.h"

// rfm69c.h provided by the lab (section 10.13)
#include "rfm69c.h"

static volatile bool packet_received = false;
static volatile bool packet_sent     = false;
static char received_message[17]     = {0};

// ---- Milestone 10.14.2: IRQ handler for DIO0 (GPIO20) ----
// Differentiates between TX complete and RX complete (section 10.14.2)
static void transceiver_irq_handler(uint gpio, uint32_t events) {
    if (gpio == TRANSCEIVER_DIO0 && (events & GPIO_IRQ_EDGE_RISE)) {
        uint8_t mode = RFM_GetMode();
        if (mode == TX) {
            packet_sent = true;
        } else if (mode == RX) {
            packet_received = true;
        }
    }
}

// ---- Milestone 10.14.2: Transceiver initialisation ----
void transceiver_init(void) {
    // Init SPI first
    SPI_Initialize();

    // Init RFM69W module (section 10.13.2)
    RFM_Initialize(TX_POWER, NODE_ADDRESS);

    // Configure GPIO20 as interrupt on rising edge (section 10.14.2)
    gpio_init(TRANSCEIVER_DIO0);
    gpio_set_dir(TRANSCEIVER_DIO0, GPIO_IN);
    gpio_set_irq_enabled_with_callback(
        TRANSCEIVER_DIO0,
        GPIO_IRQ_EDGE_RISE,
        true,
        &transceiver_irq_handler
    );

    // Default to receive mode (section 10.13.3)
    RFM_RxMode();
}

// ---- Milestone 10.14.4: Send data (section 10.14.3) ----
void transceiver_send(uint8_t recipient, const char *message) {
    // Step 1: clear TX flag BEFORE starting transmission
    packet_sent = false;

    // Step 2: Switch to standby, wait
    RFM_StandbyMode();
    sleep_ms(10);

    // Step 3: Load message into RFM FIFO
    RFM_Send(recipient, message);

    // Step 4: Switch to TX mode
    RFM_TxMode();

    // Step 5: Wait for TX complete interrupt
    while (!packet_sent) {
        sleep_ms(1);
    }

    // Step 6: Back to standby, then RX
    RFM_StandbyMode();
    sleep_ms(10);
    RFM_RxMode();
}
// ---- Milestone 10.15: Receive ----
bool transceiver_message_ready(void) {
    return packet_received;
}

char* transceiver_get_message(void) {
    if (packet_received) {
        Packet p = RFM_GetRxPacket();
        // Copy message to local buffer
        for (int i = 0; i < 17; i++) {
            received_message[i] = p.messageText[i];
        }
        packet_received = false;
    }
    return received_message;
}


*/


#include "transceiver.h"
#include "SPI.h"
#include "hardware/gpio.h"
#include "hardware/irq.h"
#include "rfm69c.h"

static volatile bool packet_received = false;
static volatile bool packet_sent     = false;
static char received_message[17]     = {0};

// ---- Milestone 10.14.2: IRQ handler for DIO0 (GPIO20) ----
static void transceiver_irq_handler(uint gpio, uint32_t events) {
    if (gpio != TRANSCEIVER_DIO0) {
        return;
    }

    if (!(events & GPIO_IRQ_EDGE_RISE)) {
        return;
    }

    uint8_t mode = RFM_GetMode();

    if (mode == TX) {
        packet_sent = true;
    } else if (mode == RX) {
        packet_received = true;
    }
}

// ---- Milestone 10.14.2: Transceiver initialisation ----
void transceiver_init(void) {
    SPI_Initialize();

    bool ok = RFM_Initialize(TX_POWER, NODE_ADDRESS);
    printf("SPI Test returned: %d\n", ok ? 1 : 0);

    gpio_init(TRANSCEIVER_DIO0);
    gpio_set_dir(TRANSCEIVER_DIO0, GPIO_IN);

    gpio_set_irq_enabled_with_callback(
        TRANSCEIVER_DIO0,
        GPIO_IRQ_EDGE_RISE,
        true,
        &transceiver_irq_handler
    );

    packet_received = false;
    packet_sent = false;

    RFM_RxMode();
}

// ---- Milestone 10.14.4: Send data ----
void transceiver_send(uint8_t recipient, const char *message) {
    // IMPORTANT: clear before TX starts
    packet_sent = false;

    RFM_StandbyMode();
    sleep_ms(10);

    RFM_Send(recipient, message);

    RFM_TxMode();

    while (!packet_sent) {
        sleep_ms(1);
    }

    RFM_StandbyMode();
    sleep_ms(10);

    RFM_RxMode();
}

// ---- Milestone 10.15: Receive ----
bool transceiver_message_ready(void) {
    return packet_received;
}

char* transceiver_get_message(void) {
    if (packet_received) {
        Packet p = RFM_GetRxPacket();

        for (int i = 0; i < 16; i++) {
            received_message[i] = p.messageText[i];
        }

        received_message[16] = '\0';
        packet_received = false;
    }

    return received_message;
}