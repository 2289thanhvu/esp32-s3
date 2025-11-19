#include "button.h"
#include "../DATA/A7680C.h"

TaskHandle_t buttonTaskHandle = NULL;
bool buzzerActive = false;

void buttonTask(void *pvParameters)
{
    Serial.println("[Button] Task started!");
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    bool lastState = HIGH;
    unsigned long pressStart = 0;

    while (true)
    {
        bool state = digitalRead(BUTTON_PIN);

        // Bắt đầu nhấn
        if (state == LOW && lastState == HIGH)
            pressStart = millis();

        // Nhả nút
        if (state == HIGH && lastState == LOW)
        {
            unsigned long duration = millis() - pressStart;

            // ─────────────────────────────────────────
            // 1–3 GIÂY → GỬI SMS + GỌI ĐIỆN (KHÔNG CÒI)
            // ─────────────────────────────────────────
            if (duration >= 1000 && duration <= 3000)
            {
                Serial.println("[Button] Short press (1-3s) => SMS + CALL (no beep)");

                String link = getGPSLink();

                xTaskCreatePinnedToCore([](void *param)
                {
                    String msg = *(String *)param;

                    A7680C_sendSMS(msg);
                    vTaskDelay(pdMS_TO_TICKS(500)); // Đợi SMS gửi xong
                    A7680C_call(PHONE);

                    delete (String *)param;
                    vTaskDelete(NULL);

                }, "smsCallTask", 8192, new String(link), 1, NULL, 1);

                // ✅ BỎ TIẾNG BÍP
                // buzzer_beep(200, 1, 50); // ← đã xóa
            }

            // ─────────────────────────────────────────
            // >3 GIÂY → BÁO CÒI SOS + GỬI SMS + GỌI
            // ─────────────────────────────────────────
            else if (duration > 3000)
            {
                Serial.println("[Button] Long press (>3s) => SOS BEEP + SMS + CALL");

                // ✅ BẬT CÒI SOS NGAY
                buzzerActive = true;

                String link = getGPSLink();

                // Task gửi SMS + Call
                xTaskCreatePinnedToCore([](void *param)
                {
                    String msg = *(String *)param;

                    A7680C_sendSMS(msg);
                    vTaskDelay(pdMS_TO_TICKS(500));
                    A7680C_call(PHONE);

                    delete (String *)param;
                    vTaskDelete(NULL);

                }, "smsCallTask", 8192, new String(link), 1, NULL, 1);

                // ✅ Task báo còi SOS (chạy song song)
                xTaskCreatePinnedToCore([](void *)
                {
                    buzzer_sos(); // Sẽ chạy liên tục cho đến khi buzzerActive = false
                    vTaskDelete(NULL);
                }, "buzzerSOS", 4096, NULL, 1, NULL, 0);
            }
        }

        lastState = state;
        vTaskDelay(pdMS_TO_TICKS(40));
    }
}