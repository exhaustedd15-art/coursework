#include "uart.h"

void Uart_Init(unsigned long baud) {
  Serial.begin(baud);
}

void Uart_SendChar(char c) {
  Serial.write(c);
}

void Uart_SendString(const char* s) {
  Serial.print(s);
}

bool Uart_DataAvailable() {
  return Serial.available() > 0;
}

char Uart_ReadChar() {
  return (char)Serial.read();
}