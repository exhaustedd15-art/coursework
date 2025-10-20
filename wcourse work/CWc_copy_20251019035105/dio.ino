#include "dio.h"

void DIO_Init() {
  pinMode(PIN_LED1, OUTPUT);
  pinMode(PIN_LED2, OUTPUT);
  pinMode(PIN_BUZ, OUTPUT);
  pinMode(PIN_BTN1, INPUT_PULLUP);
  pinMode(PIN_BTN2, INPUT_PULLUP);

  digitalWrite(PIN_LED1, LOW);
  digitalWrite(PIN_LED2, LOW);
  digitalWrite(PIN_BUZ, LOW);
}

void LED1_On()  { digitalWrite(PIN_LED1, HIGH); }
void LED1_Off() { digitalWrite(PIN_LED1, LOW);  }
void LED2_On()  { digitalWrite(PIN_LED2, HIGH); }
void LED2_Off() { digitalWrite(PIN_LED2, LOW);  }

void Buzzer_Beep(int ms) {
  digitalWrite(PIN_BUZ, HIGH);
  delay(ms);
  digitalWrite(PIN_BUZ, LOW);
}

bool BTN1_ReadRaw() {
  return (digitalRead(PIN_BTN1) == LOW);
}

bool BTN2_ReadRaw() {
  return (digitalRead(PIN_BTN2) == LOW);
}