#include "buzzer.h"

void buzzer_init()
{
    pinMode(BUZZER_PIN, OUTPUT);   
    digitalWrite(BUZZER_PIN, LOW);
}

void buzzer_beep(int duration, int times, int gap)
{
    for (int i = 0; i < times; i++)
    {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(duration);
        digitalWrite(BUZZER_PIN, LOW);
        if (i < times - 1) // Không delay sau tiếng beep cuối
            delay(gap);
    }
}

void buzzer_sos()
{
    Serial.println("[Buzzer] SOS mode started - Press button <1s to stop");
    
    while (buzzerActive)
    {
        // ... (3 tiếng ngắn - chữ S trong morse)
        for (int i = 0; i < 3 && buzzerActive; i++) {
            buzzer_beep(100, 1, 100);
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        if (!buzzerActive) break;
        vTaskDelay(pdMS_TO_TICKS(200));

        // --- (3 tiếng dài - chữ O trong morse)
        for (int i = 0; i < 3 && buzzerActive; i++) {
            buzzer_beep(400, 1, 200);
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        if (!buzzerActive) break;
        vTaskDelay(pdMS_TO_TICKS(200));

        // ... (3 tiếng ngắn - chữ S trong morse)
        for (int i = 0; i < 3 && buzzerActive; i++) {
            buzzer_beep(100, 1, 100);
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        // Nghỉ 1.5 giây rồi lặp lại
        vTaskDelay(pdMS_TO_TICKS(1500));
    }

    // Khi thoát vòng lặp, đảm bảo tắt còi
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("[Buzzer] SOS mode stopped");
}

// ═══════════════════════════════════════════════════════════════
// HÀM TẮT CÒI (gọi từ button task nếu cần)
// ═══════════════════════════════════════════════════════════════
void buzzer_stop()
{
    buzzerActive = false;
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("[Buzzer] Force stopped");
}