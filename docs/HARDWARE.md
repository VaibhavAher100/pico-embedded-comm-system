# Hardware notes

## LED outputs
Three GPIOs (11, 14, 15) each drive two LEDs in opposite polarity.
- HIGH: green LED lights
- LOW:  red LED lights
- GPIO_IN (high impedance): both off

## LCD
HD44780 16x2 over a 16-pin header, 4-bit mode (D4-D7). RW tied LOW, we only
write. Contrast comes from a PWM signal on GPIO0 through R11/C6/D10.
- JP2: solder MIDDLE and RIGHT contacts only. Bridging all three shorts 5V.
- Readable contrast range on this panel: 0-40% duty.

## Rotary encoder
ENC_A = GPIO9, ENC_B = GPIO8, push button = GPIO10, all with pull-ups.
On a falling edge of A: B HIGH means clockwise, B LOW means counter-clockwise.
Debounce window 30ms, long-press threshold 1000ms.
