#include "WiFiManager.h"

void WiFiEvent(WiFiEvent_t event)
{
    printf("[WiFi-event] %d\n", event);
    switch (event)
    {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
        printf("[WiFi] Connected! IP: %s\n", WiFi.localIP().toString().c_str());
        setColor(0, 255, 0); // Xanh lá = đã kết nối
        break;

    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
        setColor(255, 0, 0); // Đỏ = mất kết nối
        break;

    default:
        break;
    }
}

void initWiFi()
{
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(WIFI_PS_NONE);
    WiFi.persistent(false);
    WiFi.setAutoReconnect(true);
    WiFi.onEvent(WiFiEvent);

    printf("[initWiFi] Connecting to SSID: %s\n", SSID_Name);

    WiFi.config(
        IPAddress(192, 168, 1, 180), // IP tĩnh mong muốn
        IPAddress(192, 168, 1, 1),   // Gateway (thường là router)
        IPAddress(255, 255, 255, 0)  // Subnet mask
    );

    WiFi.begin(SSID_Name, SSID_Password);

    setColor(0, 0, 255); // Xanh dương = đang kết nối

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 10000)
    {
        delay(500);
        printf(".");
    }

    if (WiFi.status() == WL_CONNECTED)
    {
        printf("\n[WiFi] Connected! IP: %s\n", WiFi.localIP().toString().c_str());
        setColor(0, 255, 0);
    }
    else
    {
        printf("\n[WiFi] Failed to connect!\n");
        setColor(255, 0, 0);
    }
}
