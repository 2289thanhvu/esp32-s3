#include "server.h"
#include <nvs_flash.h>
#include <nvs.h>

// ═══════════════════════════════════════════════════════════════
// GLOBAL VARIABLES - Được sử dụng bởi nhiều module
// ═══════════════════════════════════════════════════════════════

// Storage handle
nvs_handle_t nvsHandle;

// Phone & SMS config (có thể thay đổi qua web portal)
char PHONE[32] = PHONE_NUMBER;
char SMS[200] = SMS_TEXT;

// GPS coordinates
double GPS_LAT = 0.0;
double GPS_LNG = 0.0;