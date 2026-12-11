# Simon Game with Offline AI Voice Recognition

A classic Simon memory game (Arduino Uno) that the player can play **by voice** — saying
"RED", "GREEN", "YELLOW", "BLUE" — using a pretrained speech-command model running
**fully offline** on an ESP32-S3. No internet, no cloud service, no model training,
no voice recordings, and no computer are needed during play.

## How it works

```
 INMP441 mic --I2S--> ESP32-S3 ------------------------UART 9600------> Arduino Uno
                      | 120 Hz high-pass + 16 dB gain                    | game logic, 20 levels
                      | AFE: VADNet (speech detector)                    | 4 LEDs, 4 buttons, buzzer
                      | MultiNet7 (mn7_en) English command model         | Voice / Button modes
                      |  <-- LISTEN <id>     STOP <id>     PING <id> ----|
                      |  --> COLOR <id> RED  TIMEOUT <id>  LISTENING <id> READY
```

- **Arduino Uno** runs the whole game: random sequence, LEDs, buzzer, scoring, high score,
  20 levels, and the original animations (unchanged from `Original_Game.ino`).
- **ESP32-S3** only listens when the Arduino sends `LISTEN <id>` (only during the
  player's turn), recognizes one color, and replies `COLOR <id> <NAME>`.
  The request id lets the Arduino reject stale or duplicate results.
- Silence, noise, claps and timeouts are never counted as a wrong answer — the Arduino
  simply asks again.

## AI model

| Item | Value |
|---|---|
| Framework | ESP-IDF v5.5.6 + Espressif ESP-SR 2.6.2 (official, free) |
| Command model | MultiNet7 English `mn7_en` (pretrained by Espressif) |
| Speech detector | VADNet `vadnet1_medium` |
| Commands (phonemes, CMU dictionary → model alphabet, as in Espressif's `multinet_g2p.py`) | red `RfD`, green `GRmN`, yellow `YfLb` + `YfLc`, blue `BLo` |
| Wake word | none — listening is started by the Arduino |
| Storage | 3 MB model in an 8 MB `model` flash partition; uses the 8 MB Octal PSRAM |

## Measured results (guided test, 11 Dec 2026, one speaker)

| Test | Result |
|---|---|
| Colors at 30 cm | 8/8 (100%) |
| Colors at 1 m | 7/8 (88%) — the miss was a timeout, not a wrong color |
| Wrong color reported for a spoken color | 0/16 |
| Silence | 5/5 rejected |
| Clap, tap on mic, cough | 3/3 rejected |
| Unrelated words (hello, true, one) | 3/3 rejected |
| Words that sound like colors (bread, read, glue, yellowish) | 4/4 accepted as a color — **known limitation** |

Only one speaker was tested. The game is intended for a controlled environment where
players say the four color words.

## Modes

- Powers on in **Voice Mode** (2 LED flashes + 2 beeps).
- Hold **RED (D7) for 3 seconds** → **Button Mode** (1 flash + 1 beep). Hold again → Voice Mode.
- A short RED press is a normal red input in Button Mode; a long press is never a color.
- Switching mode stops the buzzer, turns off LEDs, cancels listening, restarts at level 1,
  and keeps the high score.
- Button Mode works even if the ESP32 or microphone is missing. In Voice Mode, a slowly
  blinking red LED means the ESP32 is not answering.

## Folders

| Folder | Content |
|---|---|
| `Original_Game.ino`, `Button_Only.ino` | original files, untouched (note: their contents are swapped vs. their names) |
| `Arduino_Game/` | final Arduino game |
| `ESP32_AI_Voice/` | final ESP32 firmware (ESP-IDF project) |
| `ESP32_Common/` | shared ESP32 code: `mic_i2s` (microphone), `color_recognizer` (AI) |
| `Tests/` | Microphone_Test, Voice_Recognition_Test (guided), UART_Test (both boards) |
| `Tools/`, `*.ps1` | build helper, live monitor, guided test (development only) |
| `Backups/` | working firmware snapshots + restore script |

See [Wiring.md](Wiring.md) and [Setup_Instructions.md](Setup_Instructions.md).
