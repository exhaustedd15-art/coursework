#ifndef UART_H
#define UART_H

#include <Arduino.h>

void Uart_Init(unsigned long baud);
void Uart_SendChar(char c);
void Uart_SendString(const char* s);
bool Uart_DataAvailable();
char Uart_ReadChar();

#endif