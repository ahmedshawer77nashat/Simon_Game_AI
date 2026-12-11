#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"

// Voice Recognition Module
VR myVR(12, 13);
uint8_t buf[64];

// LED Pins
const int ledPins[4] = {11, 10, 9, 8};

// Button Pins
const int buttonPins[4] = {7, 6, 5, 4};

// Buzzer
const int buzzerPin = 2;

// Mode Switch
const int switchPin = A0;

// Voice Records
const uint8_t voiceRecords[] = {5, 6, 7, 8, 10, 11};
const int recordCount = sizeof(voiceRecords);

// Sound Frequencies
const int frequencies[4] = {262, 247, 220, 196};

// Color Names
const char* colors[4] = {
  "Red", "Green", "Yellow", "Blue"
};

// Game Variables
const int maxLevel = 20;
int sequence[maxLevel];
int level = 1;
int highScore = 0;

bool voiceMode = false;
bool voiceReady = false;


// =================================
// BUZZER CONTROL
// =================================

void stopBuzzer() {
  noTone(buzzerPin);
  digitalWrite(buzzerPin, LOW);
}

void playSound(int frequency, int duration) {

  stopBuzzer();

  tone(buzzerPin, frequency, duration);

  delay(duration);

  stopBuzzer();
}


// =================================
// LED CONTROL
// =================================

void allLEDs(int state) {

  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPins[i], state);
  }
}

void playColor(int color, int duration) {

  if (color < 0 || color > 3) {
    return;
  }

  digitalWrite(ledPins[color], HIGH);

  playSound(frequencies[color], duration);

  digitalWrite(ledPins[color], LOW);

  stopBuzzer();
}


// =================================
// SWITCH CONTROL
// =================================

bool readMode() {
  return digitalRead(switchPin) == LOW;
}

bool modeChanged() {

  if (readMode() != voiceMode) {

    delay(50);

    return readMode() != voiceMode;
  }

  return false;
}


// =================================
// VOICE RECORD MAPPING
// =================================

int getVoiceColor(int record) {

  switch (record) {

    case 8:
      return 0; // Red

    case 5:
      return 1; // Green

    case 6:
    case 10:
      return 2; // Yellow

    case 7:
    case 11:
      return 3; // Blue

    default:
      return -1;
  }
}


// =================================
// INITIALIZE VOICE MODULE
// =================================

void initializeVoice() {

  voiceReady = false;

  if (myVR.clear() != 0) {

    Serial.println(F("Voice Module Connection Error"));

    return;
  }

  Serial.println(F("Voice Module Ready"));

  bool available[4] = {false, false, false, false};

  for (int i = 0; i < recordCount; i++) {

    uint8_t record = voiceRecords[i];

    int ret = myVR.load(record, buf);

    Serial.print(F("Record "));
    Serial.print(record);

    if (ret >= 3 &&
        buf[0] == 1 &&
        buf[1] == record &&
        buf[2] == 0) {

      Serial.println(F(" Loaded"));

      int color = getVoiceColor(record);

      if (color >= 0 && color < 4) {
        available[color] = true;
      }

    } else {

      Serial.println(F(" Load Failed"));
    }
  }

  voiceReady = true;

  for (int i = 0; i < 4; i++) {

    if (!available[i]) {

      voiceReady = false;

      Serial.print(F("Missing Color: "));
      Serial.println(colors[i]);
    }
  }
}


// =================================
// CLEAR OLD VOICE RESULTS
// =================================

void clearVoiceBuffer() {

  if (!voiceReady) {
    return;
  }

  unsigned long startTime = millis();

  while (millis() - startTime < 200UL) {

    myVR.recognize(buf, 20);
  }
}


// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  pinMode(buzzerPin, OUTPUT);

  stopBuzzer();

  pinMode(switchPin, INPUT_PULLUP);

  for (int i = 0; i < 4; i++) {

    pinMode(ledPins[i], OUTPUT);

    pinMode(buttonPins[i], INPUT_PULLUP);

    digitalWrite(ledPins[i], LOW);
  }

  randomSeed(analogRead(A3));

  myVR.begin(9600);

  delay(500);

  Serial.println(F("System Started"));

  initializeVoice();

  stopBuzzer();

  Serial.println(F("System Ready!"));
}


// =================================
// START GAME ANIMATION
// =================================

void startGame() {

  Serial.println(F("Game Started!"));

  for (int i = 0; i < 4; i++) {

    if (modeChanged()) {
      return;
    }

    playColor(i, 200);

    delay(100);
  }

  for (int i = 0; i < 3; i++) {

    if (modeChanged()) {
      return;
    }

    allLEDs(HIGH);

    playSound(500, 150);

    allLEDs(LOW);

    delay(150);
  }

  stopBuzzer();
}


// =================================
// SHOW RANDOM SEQUENCE
// =================================

void showSequence() {

  Serial.println(F("Watch the Sequence"));

  for (int i = 0; i < level; i++) {

    if (modeChanged()) {

      stopBuzzer();

      allLEDs(LOW);

      return;
    }

    playColor(sequence[i], 500);

    delay(300);
  }

  allLEDs(LOW);

  stopBuzzer();
}


// =================================
// READ PLAYER INPUT
// =================================

int readInput() {

  stopBuzzer();

  while (true) {

    if (modeChanged()) {
      return -1;
    }

    // BUTTON MODE

    if (!voiceMode) {

      for (int i = 0; i < 4; i++) {

        if (digitalRead(buttonPins[i]) == LOW) {

          delay(30);

          if (digitalRead(buttonPins[i]) == LOW) {

            Serial.print(F("Button: "));
            Serial.println(colors[i]);

            playColor(i, 200);

            while (digitalRead(buttonPins[i]) == LOW) {

              if (modeChanged()) {
                return -1;
              }

              delay(10);
            }

            delay(50);

            return i;
          }
        }
      }
    }

    // VOICE MODE

    else if (voiceReady) {

      int ret = myVR.recognize(buf, 50);

      if (ret >= 4) {

        int record = buf[1];

        int color = getVoiceColor(record);

        if (color >= 0 && color < 4) {

          Serial.print(F("Voice Record: "));
          Serial.println(record);

          Serial.print(F("Voice Color: "));
          Serial.println(colors[color]);

          // Silent LED feedback

          digitalWrite(ledPins[color], HIGH);

          delay(250);

          digitalWrite(ledPins[color], LOW);

          stopBuzzer();

          return color;
        }
      }
    }

    delay(5);
  }
}


// =================================
// CHECK PLAYER ANSWER
// =================================

int checkPlayer() {

  for (int i = 0; i < level; i++) {

    int playerInput = readInput();

    if (playerInput == -1 || modeChanged()) {
      return -1;
    }

    if (playerInput != sequence[i]) {

      Serial.println(F("Wrong Color!"));

      return 0;
    }

    Serial.println(F("Correct Color!"));
  }

  return 1;
}


// =================================
// RESET ROUND
// =================================

void resetRound() {

  stopBuzzer();

  allLEDs(LOW);

  Serial.println(F("Mode Changed"));
  Serial.println(F("Restarting Game..."));

  delay(500);
}


// =================================
// GAME OVER
// =================================

void gameOver() {

  stopBuzzer();

  Serial.println(F("Game Over!"));

  Serial.print(F("Score: "));
  Serial.println(level - 1);

  Serial.print(F("High Score: "));
  Serial.println(highScore);

  for (int i = 0; i < 3; i++) {

    if (modeChanged()) {
      break;
    }

    allLEDs(HIGH);

    playSound(140, 350);

    allLEDs(LOW);

    delay(250);
  }

  stopBuzzer();

  allLEDs(LOW);
}


// =================================
// WINNING ANIMATION
// =================================

void winner() {

  Serial.println(F("You Win!"));

  for (int i = 0; i < 3; i++) {

    for (int j = 0; j < 4; j++) {

      if (modeChanged()) {
        return;
      }

      playColor(j, 150);

      delay(50);
    }
  }

  stopBuzzer();

  allLEDs(LOW);
}


// =================================
// MAIN GAME LOOP
// =================================

void loop() {

  stopBuzzer();

  allLEDs(LOW);

  delay(100);

  level = 1;

  voiceMode = readMode();

  Serial.println(F("--------------------"));

  if (voiceMode) {

    Serial.println(F("VOICE MODE"));

    if (!voiceReady) {

      initializeVoice();
    }

    if (!voiceReady) {

      Serial.println(F("Voice Module Not Ready"));
      Serial.println(F("Switch to Button Mode"));

      while (!modeChanged()) {

        stopBuzzer();

        delay(100);
      }

      return;
    }

  } else {

    Serial.println(F("BUTTON MODE"));
  }

  startGame();

  if (modeChanged()) {

    resetRound();

    return;
  }

  // Generate random sequence

  for (int i = 0; i < maxLevel; i++) {

    sequence[i] = random(0, 4);
  }

  while (level <= maxLevel) {

    if (modeChanged()) {

      resetRound();

      return;
    }

    Serial.println(F("--------------------"));

    Serial.print(F("Level: "));
    Serial.println(level);

    delay(1000);

    showSequence();

    if (modeChanged()) {

      resetRound();

      return;
    }

    stopBuzzer();

    delay(300);

    if (voiceMode) {

      clearVoiceBuffer();

      Serial.println(F("Your Turn: Speak"));

    } else {

      Serial.println(F("Your Turn: Press Button"));
    }

    int result = checkPlayer();

    if (result == -1) {

      resetRound();

      return;
    }

    if (result == 0) {

      gameOver();

      delay(2000);

      return;
    }

    if (level > highScore) {

      highScore = level;
    }

    Serial.println(F("Correct!"));

    playSound(800, 150);

    level++;

    delay(1000);
  }

  winner();

  stopBuzzer();

  delay(3000);
}