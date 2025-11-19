#pragma once
#include <Arduino.h>
#include <HardwareSerial.h>
#include "../Config/Config.h"
#include "../buzzer/buzzer.h"

extern HardwareSerial simSerial;

// YOUR UART PINS
// According to your usage:
#define SIM_TX_PIN 16     // ESP32 TX → module RXD
#define SIM_RX_PIN 15     // ESP32 RX ← module TXD

void A7680C_init();
void A7680C_sendSMS(const String &mapLink);
void A7680C_call(const String &phone);
void task_init_A7680C(void *pv);
void A7680C_loop();

void sendAT(const char *cmd, uint32_t wait = 800);
void readUART(uint32_t timeout);
bool autoBaud();
