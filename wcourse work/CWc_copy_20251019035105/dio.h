#ifndef DIO_H
#define DIO_H

#include <Arduino.h>

const uint8_t PIN_LED1 = 8;
const uint8_t PIN_LED2 = 9;
const uint8_t PIN_BUZ  = 10;
const uint8_t PIN_BTN1 = 2;
const uint8_t PIN_BTN2 = 3;

void DIO_Init();
void LED1_On();
void LED1_Off();
void LED2_On();
void LED2_Off();
void Buzzer_Beep(int ms);
bool BTN1_ReadRaw();
bool BTN2_ReadRaw();

#endif