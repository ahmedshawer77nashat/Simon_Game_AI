// توصيلات اللمبات بالترتيب
const int ledPins[4] = {11, 10, 9, 8};

// توصيلات الزراير بالترتيب
const int buttonPins[4] = {7, 6, 5, 4};

// توصيل البازر
const int buzzerPin = 2;

// التردد الصوتي لكل لون
const int frequencies[4] = {262, 247, 220, 196};

// أسماء الألوان
const char* colors[4] = {
  "Red", "Green", "Yellow", "Blue"
};

// متغيرات اللعبة
const int maxLevel = 20;
int sequence[maxLevel];
int level = 1;
int highScore = 0;


// إيقاف صوت البازر
void stopBuzzer() {
  noTone(buzzerPin);
  digitalWrite(buzzerPin, LOW);
}


// تشغيل صوت معين
void playSound(int frequency, int duration) {
  stopBuzzer();
  tone(buzzerPin, frequency, duration);
  delay(duration);
  stopBuzzer();
}


// تشغيل أو إطفاء كل اللمبات
void allLEDs(int state) {
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPins[i], state);
  }
}


// تشغيل لون والصوت الخاص بيه
void playColor(int color, int duration) {
  if (color < 0 || color > 3) {
    return;
  }

  digitalWrite(ledPins[color], HIGH);
  playSound(frequencies[color], duration);
  digitalWrite(ledPins[color], LOW);
  stopBuzzer();
}


// تجهيز مكونات اللعبة
void setup() {
  Serial.begin(115200);

  pinMode(buzzerPin, OUTPUT);
  stopBuzzer();

  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT_PULLUP);
    digitalWrite(ledPins[i], LOW);
  }

  randomSeed(analogRead(A3));

  Serial.println("System Ready!");
}


// أنيميشن بداية اللعبة
void startGame() {
  Serial.println("Game Started!");

  for (int i = 0; i < 4; i++) {
    playColor(i, 200);
    delay(100);
  }

  for (int i = 0; i < 3; i++) {
    allLEDs(HIGH);
    playSound(500, 150);
    allLEDs(LOW);
    delay(150);
  }

  stopBuzzer();
}


// عرض تسلسل الألوان
void showSequence() {
  Serial.println("Watch the Sequence");

  for (int i = 0; i < level; i++) {
    playColor(sequence[i], 500);
    delay(300);
  }

  allLEDs(LOW);
  stopBuzzer();
}


// استقبال اللون من الزراير
int readInput() {
  stopBuzzer();

  while (true) {

    for (int i = 0; i < 4; i++) {

      if (digitalRead(buttonPins[i]) == LOW) {

        delay(30);

        if (digitalRead(buttonPins[i]) == LOW) {

          Serial.print("Button: ");
          Serial.println(colors[i]);

          playColor(i, 200);

          while (digitalRead(buttonPins[i]) == LOW) {
            delay(10);
          }

          delay(50);

          return i;
        }
      }
    }

    delay(5);
  }
}


// مقارنة إجابة اللاعب بالتسلسل
bool checkPlayer() {
  for (int i = 0; i < level; i++) {

    int playerInput = readInput();

    if (playerInput != sequence[i]) {
      Serial.println("Wrong Color!");
      return false;
    }

    Serial.println("Correct Color!");
  }

  return true;
}


// أنيميشن الخسارة
void gameOver() {
  stopBuzzer();

  Serial.println("Game Over!");

  Serial.print("Score: ");
  Serial.println(level - 1);

  Serial.print("High Score: ");
  Serial.println(highScore);

  for (int i = 0; i < 3; i++) {
    allLEDs(HIGH);
    playSound(140, 350);
    allLEDs(LOW);
    delay(250);
  }

  stopBuzzer();
  allLEDs(LOW);
}


// أنيميشن الفوز
void winner() {
  Serial.println("You Win!");

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      playColor(j, 150);
      delay(50);
    }
  }

  stopBuzzer();
  allLEDs(LOW);
}


// تشغيل اللعبة
void loop() {
  stopBuzzer();
  allLEDs(LOW);

  delay(100);

  level = 1;

  startGame();

  // توليد تسلسل عشوائي
  for (int i = 0; i < maxLevel; i++) {
    sequence[i] = random(0, 4);
  }

  while (level <= maxLevel) {

    Serial.println("--------------------");
    Serial.print("Level: ");
    Serial.println(level);

    delay(1000);

    showSequence();

    stopBuzzer();
    delay(300);

    Serial.println("Your Turn: Press Button");

    if (!checkPlayer()) {
      gameOver();
      delay(2000);
      return;
    }

    if (level > highScore) {
      highScore = level;
    }

    Serial.println("Correct!");

    playSound(800, 150);

    level++;

    delay(1000);
  }

  winner();

  stopBuzzer();

  delay(3000);
}