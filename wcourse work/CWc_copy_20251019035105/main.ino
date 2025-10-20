#include "uart.h"
#include "dio.h"
#include <string.h>
#include <stdbool.h>

static char cmd[24];
static uint8_t cmd_idx = 0;
const unsigned long DEBOUNCE_MS = 30;
static bool btn1_stable = false;
static bool btn2_stable = false;
static unsigned long t1_last = 0, t2_last = 0;

static inline void handleCommand(const char* c) {
  if      (strcmp(c, "led1_on")  == 0) { LED1_On();  Uart_SendString("LED1 ON\r\n"); }
  else if (strcmp(c, "led1_off") == 0) { LED1_Off(); Uart_SendString("LED1 OFF\r\n"); }
  else if (strcmp(c, "led2_on")  == 0) { LED2_On();  Uart_SendString("LED2 ON\r\n"); }
  else if (strcmp(c, "led2_off") == 0) { LED2_Off(); Uart_SendString("LED2 OFF\r\n"); }
  else                                  Uart_SendString("Unknown command\r\n");
}

static inline void readSerialCommands() {
  while (Uart_DataAvailable()) {
    char c = Uart_ReadChar();
    if (c == '\r') continue;
    if (c == '\n') {
      cmd[cmd_idx] = '\0';
      if (cmd_idx > 0) handleCommand(cmd);
      cmd_idx = 0;
    } else if (cmd_idx < sizeof(cmd) - 1) {
      cmd[cmd_idx++] = c;
    } else {
      cmd_idx = 0;
    }
  }
}

static inline void readButtonsAndReport() {
  unsigned long now = millis();
  bool raw1 = BTN1_ReadRaw();
  if (raw1 != btn1_stable && (now - t1_last) >= DEBOUNCE_MS) {
    btn1_stable = raw1; t1_last = now;
    if (btn1_stable) { Uart_SendString("button1_pressed\r\n");  LED1_On();  Buzzer_Beep(70); }
    else             { Uart_SendString("button1_released\r\n"); LED1_Off(); }
  }
  if (raw1 == btn1_stable) t1_last = now;

  bool raw2 = BTN2_ReadRaw();
  if (raw2 != btn2_stable && (now - t2_last) >= DEBOUNCE_MS) {
    btn2_stable = raw2; t2_last = now;
    if (btn2_stable) { Uart_SendString("button2_pressed\r\n");  LED2_On();  Buzzer_Beep(70); }
    else             { Uart_SendString("button2_released\r\n"); LED2_Off(); }
  }
  if (raw2 == btn2_stable) t2_last = now;
}

void setup() {
  DIO_Init();
  Uart_Init(9600);
  btn1_stable = BTN1_ReadRaw();
  btn2_stable = BTN2_ReadRaw();
  Uart_SendString("System Ready\r\n");
  Uart_SendString("Commands: led1_on, led1_off, led2_on, led2_off\r\n");
}

void loop() {
  readButtonsAndReport();
  readSerialCommands();
  delay(10);
}