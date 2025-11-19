#pragma once
#include <Arduino.h>

#define BUZZER_PIN 5

void buzzer_init();
void buzzer_beep(int duration = 100, int times = 1, int gap = 100);
void buzzer_sos();
void buzzer_stop(); // Hàm tắt còi khẩn cấp

extern bool buzzerActive; // Biến điều khiển từ buttonTask