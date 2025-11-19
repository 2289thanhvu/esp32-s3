#include "gps.h"

HardwareSerial SerialGPS(1);
TinyGPSPlus gps;

float currentLat = 0.0f;
float currentLng = 0.0f;

static void sendPMTK(const char *cmd)
{
    SerialGPS.println(cmd);
    Serial.printf("[GPS] %s\n", cmd);
    delay(120);
}
void gps_fastFix()
{
    SerialGPS.println("$PMTK353,1,1,1,1,1*2A");      // enable ALL GNSS
    SerialGPS.println("$PMTK313,1*2E");              // SBAS ON
    SerialGPS.println("$PMTK301,2*2E");              // DGPS
    SerialGPS.println("$PMTK220,1000*1F");           // 1Hz
    SerialGPS.println("$PMTK314,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0*28");
}

void gpsTask(void *pvParameters)
{
    SerialGPS.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
    Serial.println("[GPS] NEO-10M initialized");

    // ───────────────────────────────────────────────────────────────
    // CẤU HÌNH NEO-10M FIX NHANH NHẤT
    // ───────────────────────────────────────────────────────────────

    sendPMTK("$PMTK251,9600*17");              // Baud rate 9600
    sendPMTK("$PMTK220,1000*1F");              // 1Hz update
    sendPMTK("$PMTK300,1000,0,0,0,0*1C");      // Fix interval 1s

    sendPMTK("$PMTK314,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0*28");
    sendPMTK("$PMTK353,1,1,1,1,1*2A");         // GPS + GLONASS + GALILEO + BEIDOU + QZSS

    sendPMTK("$PMTK301,2*2E");                 // SBAS
    sendPMTK("$PMTK313,1*2E");                 // Enable SBAS search

    sendPMTK("$PMTK101*32");                   // Hot Start

    setColor(255, 0, 0); // LED đỏ khi chưa có tín hiệu
    gps_fastFix();

    // ───────────────────────────────────────────────────────────────
    // VÒNG LẶP GPS
    // ───────────────────────────────────────────────────────────────
    while (true)
    {
        while (SerialGPS.available())
            gps.encode(SerialGPS.read());

        if (gps.location.isUpdated())
        {
            currentLat = gps.location.lat();
            currentLng = gps.location.lng();

            Serial.printf("[GPS] FIX: %.6f, %.6f\n", currentLat, currentLng);

            setColor(0, 255, 0); // LED xanh khi có tín hiệu
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

String getGPSLink()
{
    char buff[128];

    if (currentLat == 0 || currentLng == 0)
    {
        double lat = atof(GPS_LOCAL_LAT);
        double lng = atof(GPS_LOCAL_LNG);

        sprintf(buff, "https://maps.google.com/?q=%.6f,%.6f", lat, lng);
        Serial.println("[GPS] No fix - using fallback local location");
        setColor(255, 0, 0);

        GPS_LAT = lat;
        GPS_LNG = lng;
    }
    else
    {
        sprintf(buff, "https://maps.google.com/?q=%.6f,%.6f", currentLat, currentLng);
        GPS_LAT = currentLat;
        GPS_LNG = currentLng;

        esp_err_t err;

        err = nvs_set_blob(nvsHandle, "GPS_LAT", &GPS_LAT, sizeof(GPS_LAT));
        err = nvs_set_blob(nvsHandle, "GPS_LNG", &GPS_LNG, sizeof(GPS_LNG));
        nvs_commit(nvsHandle);

        Serial.printf("[NVS] Saved GPS: %.6f, %.6f\n", GPS_LAT, GPS_LNG);
    }

    return String(buff);
}
