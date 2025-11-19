#ifndef GPS_H
#define GPS_H

#include <Arduino.h>
#include <TinyGPSPlus.h>
#include "strip/strip.h"
#include "../Config/Config.h"
#include "../server.h"

#define GPS_RX_PIN 17
#define GPS_TX_PIN 18

extern TinyGPSPlus gps;
extern HardwareSerial SerialGPS;
 
void gps_fastFix();
void gpsTask(void *pvParameters);
String getGPSLink();

extern float currentLat;
extern float currentLng;

#endif
