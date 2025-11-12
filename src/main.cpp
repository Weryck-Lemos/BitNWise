#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ezBuzzer.h>
const int size = 4;
const int led[size] = {26, 25, 33, 32};
const int button[size] = {16,17,18,19};
bool ledState[size] = {false, false, false, false};
bool lastButtonState[size] = {HIGH, HIGH, HIGH, HIGH};
ezBuzzer buzzer(27);
LiquidCrystal_I2C lcd (0x27, 16, 2);

int calcValue(){
  int v = 0;
  for(int i=0; i< size; i++){
    if(ledState[i]) v |= (1<<i);
  }
  return v;
}

void updateLCD(){
  int value = calcValue();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Valor: ");
  lcd.print(value);
}


void setup(){
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  for(int i=0; i<size; i++){
    pinMode(led[i], OUTPUT);
    pinMode(button[i], INPUT_PULLUP);
    digitalWrite(led[i], LOW);
  }

  updateLCD();
}


void loop(){
  buzzer.loop();
  for(int i=0; i<size; i++){
    bool currentState = digitalRead(button[i]);

    if(lastButtonState[i] == HIGH && currentState == LOW){
      ledState[i] = !ledState[i];
      digitalWrite(led[i], ledState[i] ? HIGH : LOW);
      updateLCD();
      buzzer.beep(100);
      delay(200);

      unsigned long t0 = millis();
      while (digitalRead(button[i]) == LOW) {
        buzzer.loop();
        delay(1);
      }
    }

    lastButtonState[i] = currentState;
  }
}