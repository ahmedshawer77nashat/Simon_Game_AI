# Wiring

All connections are unchanged from the original build.

## Arduino Uno

| Component | Arduino pin | Notes |
|---|---|---|
| Red LED | D11 | through 220 Ω |
| Green LED | D10 | through 220 Ω |
| Yellow LED | D9 | through 220 Ω |
| Blue LED | D8 | through 220 Ω |
| Red button | D7 | to GND, `INPUT_PULLUP` — also the 3-second mode switch |
| Green button | D6 | to GND, `INPUT_PULLUP` |
| Yellow button | D5 | to GND, `INPUT_PULLUP` |
| Blue button | D4 | to GND, `INPUT_PULLUP` |
| Buzzer | D2 | |

Color numbers: Red = 0, Green = 1, Yellow = 2, Blue = 3.
Tones: Red 262 Hz, Green 247 Hz, Yellow 220 Hz, Blue 196 Hz.

## INMP441 microphone → ESP32-S3

| INMP441 | ESP32-S3 |
|---|---|
| VDD | 3V3 |
| GND | GND |
| SCK / BCLK | GPIO4 |
| WS / LRCLK | GPIO5 |
| SD / DOUT | GPIO6 |
| L/R | GND (left channel) |

I2S: Philips format, 16 kHz, 32-bit slots (24-bit data), left channel.
Verified in Test 1: signal on the left channel, right channel silent.

## Arduino Uno ↔ ESP32-S3 (UART, 9600 baud)

| Arduino Uno | ESP32-S3 | Notes |
|---|---|---|
| D12 (SoftwareSerial RX) | GPIO17 (TX) | 3.3 V into the Uno is read as HIGH |
| D13 (SoftwareSerial TX) | GPIO18 (RX) | through a voltage divider (below) |
| GND | GND | common ground is required |

Voltage divider: D13 → 220 Ω → GPIO18, and from that junction two 220 Ω in series (440 Ω) to GND.
5 V × 440 / 660 ≈ **3.33 V** at GPIO18 (safe for the ESP32-S3).

Note: the Uno's on-board "L" LED (D13) flickers when the Arduino sends to the ESP32 — this is normal.

## Power

Each board needs its own USB power (5 V). The microphone is powered by the ESP32 (3V3).
Power both boards at the same time (see Setup_Instructions.md).
