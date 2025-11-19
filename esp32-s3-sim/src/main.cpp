#include "main.h"
#include "DATA/A7680C.h"     // <-- ĐÚNG ĐƯỜNG DẪN CỦA BẠN
#include "GPS/gps.h"

// KHÔNG khai báo lại xHandle_* ở đây
// Vì đã được khai báo trong main.h

// =========================================================
// Task đọc UART modem liên tục
// =========================================================

void setup()
{
  Serial.begin(115200);
  delay(200);

  Serial.println("\n=== SYSTEM START ===");

  initStorage();
  loadDataFromRom();
  buzzer_init();
  initFriendlyNamePortal();

  // =====================================================
  // KHỞI TẠO MODEM – ĐÚNG TÊN TASK + ĐÚNG HANDLE
  // =====================================================
  xTaskCreatePinnedToCore(
      task_init_A7680C,            // đúng tên hàm
      "task_init_A7680C",
      8192,
      NULL,
      1,
      &xHandle_a7680c,             // đúng tên biến handle
      0);

  // Task GPS (core 1)
  xTaskCreatePinnedToCore(
      gpsTask,
      "gpsTask",
      8192,
      NULL,
      1,
      &xHandle_gps,
      1);

  // Task Button
  xTaskCreate(
      buttonTask,
      "buttonTask",
      8192,
      NULL,
      1,
      &xHandle_button);
}

void loop()
{
  loopFriendlyNamePortal();
  vTaskDelay(pdMS_TO_TICKS(16));
}
