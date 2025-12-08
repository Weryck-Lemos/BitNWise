#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ezBuzzer.h>

const int size = 5;
const int led[size] = {27, 26, 25, 33, 32};
const int confirm = 15;
const int button[size] = {4, 16, 17, 18, 19};

bool ledState[size] = {0, 0, 0, 0, 0};
bool lastButtonState[size] = {HIGH, HIGH, HIGH, HIGH, HIGH};

ezBuzzer buzzer(14);
LiquidCrystal_I2C lcd(0x27, 16, 2);

int targetValue = 0;
bool lastConfirm = HIGH;

bool gameRunning = false;
unsigned long gameStartTime = 0;
const unsigned long gameDuration = 40000;

int score = 0;
int record = 0;

int calcValue() {
  int v = 0;
  for (int i = 0; i < size; i++) {
    if (ledState[i]) v |= (1 << i);
  }
  return v;
}

void updateLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Alvo: ");
  lcd.print(targetValue);
  lcd.setCursor(0, 1);
}

void newTarget() {
  targetValue = random(0, 32);
  updateLCD();
}

void TurnOFF() {
  for (int i = 0; i < size; i++) {
    digitalWrite(led[i], LOW);
    ledState[i] = 0;
  }
}

void startGame() {
  gameRunning = true;
  gameStartTime = millis();
  score = 0;
  TurnOFF();
  newTarget();
}

void endGame() {
  gameRunning = false;
  if (score > record) record = score;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Pontos: ");
  lcd.print(score);

  lcd.setCursor(0, 1);
  lcd.print("Record: ");
  lcd.print(record);
}

void setup() {
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  for (int i = 0; i < size; i++) {
    pinMode(led[i], OUTPUT);
    pinMode(button[i], INPUT_PULLUP);
    digitalWrite(led[i], LOW);
  }

  pinMode(confirm, INPUT_PULLUP);
  randomSeed(analogRead(34));

  lcd.setCursor(0, 0);
  lcd.print("Aperte CONF");
  lcd.setCursor(0, 1);
  lcd.print("para jogar");
}

void loop() {
  buzzer.loop();

  if (gameRunning) {
    for (int i = 0; i < size; i++) {
      bool state = digitalRead(button[i]);

      if (lastButtonState[i] == HIGH && state == LOW) {
        ledState[i] = !ledState[i];
        digitalWrite(led[i], ledState[i] ? HIGH : LOW);
        updateLCD();
        buzzer.beep(80);
        delay(120);
      }

      lastButtonState[i] = state;
    }
  }

  bool confirmState = digitalRead(confirm);

  if (lastConfirm == HIGH && confirmState == LOW) {
    if (!gameRunning) {
      startGame();
    } else {
      int value = calcValue();

      if (value == targetValue) {
        score++;
        buzzer.beep(150);
        TurnOFF();
        delay(300);
        newTarget();
      } else {
        buzzer.beep(500);
        TurnOFF();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("ERROU!");
        delay(500);
        TurnOFF();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Alvo: ");
        lcd.print(targetValue);
      }
    }

    delay(180);
  }

  lastConfirm = confirmState;

  if (gameRunning && millis() - gameStartTime >= gameDuration) {
    endGame();
    delay(1000);
  }
}
