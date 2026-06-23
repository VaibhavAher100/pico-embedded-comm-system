#if !defined __TRANSCEIVER_H
#define __TRANSCEIVER_H

#include "pico/stdlib.h"

// DIO0 interrupt pin (Table 10.3)
#define TRANSCEIVER_DIO0  20

// TX power: -8dBm to start (section 10.14.2)
// Pout = -18 + P_input -> -8 = -18 + 10 -> P_input = 10
#define TX_POWER  10

// Node address - agree with other groups (section 10.14.2)
#define NODE_ADDRESS  0x01

// ---- Milestone 10.14.2: Transceiver init + interrupt ----
void transceiver_init(void);

// ---- Milestone 10.14.4: Send ----
void transceiver_send(uint8_t recipient, const char *message);

// ---- Milestone 10.15: Receive ----
bool transceiver_message_ready(void);
char* transceiver_get_message(void);

#endif
