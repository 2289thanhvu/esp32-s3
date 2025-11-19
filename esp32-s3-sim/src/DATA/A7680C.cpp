#include "A7680C.h"

HardwareSerial simSerial(2);

// ===========================================================
// READ ALL UART WITHOUT BLOCKING
// ===========================================================
void readUART(uint32_t timeout = 1000)
{
    uint32_t start = millis();
    while (millis() - start < timeout)
    {
        while (simSerial.available())
        {
            char c = simSerial.read();
            Serial.print(c);
        }
        delay(2);
    }
}
void A7680C_loop()
{
    while (simSerial.available())
    {
        char c = simSerial.read();
        Serial.print(c);
    }
}
// ===========================================================
// SEND AT AND PRINT EVERYTHING
// ===========================================================
void sendAT(const char *cmd, uint32_t wait)
{
    Serial.print("[A7680C] → ");
    Serial.println(cmd);

    simSerial.println(cmd);
    delay(50);

    readUART(wait);
    Serial.println();
}

// ===========================================================
// AUTO-DETECT BAUD AND SET TO 115200
// ===========================================================
bool autoBaud()
{
    int baudList[] = {115200, 9600, 57600, 38400};

    for (int b = 0; b < 4; b++)
    {
        int baud = baudList[b];
        Serial.printf("[A7680C] Try baud %d...\n", baud);

        simSerial.begin(baud, SERIAL_8N1, SIM_RX_PIN, SIM_TX_PIN);
        delay(300);

        simSerial.println("AT");
        delay(100);

        // check if ANYTHING came from module
        bool received = false;
        uint32_t start = millis();

        while (millis() - start < 500)
        {
            if (simSerial.available())
            {
                char c = simSerial.read();
                Serial.print(c);
                received = true;
            }
        }

        Serial.println();

        if (received)
        {
            Serial.printf("[A7680C] ✔ Baud detected = %d\n", baud);

            // set to 115200 for stable comm
            simSerial.println("AT+IPR=115200");
            delay(300);

            simSerial.begin(115200, SERIAL_8N1, SIM_RX_PIN, SIM_TX_PIN);
            delay(200);

            return true;
        }
    }

    return false;
}
bool isRegistered()
{
    simSerial.println("AT+CREG?");
    delay(200);

    String resp = "";
    uint32_t t = millis();
    while (millis() - t < 500)
    {
        while (simSerial.available())
            resp += (char)simSerial.read();
    }

    Serial.print(resp);

    // +CREG: 0,1  → registered (home)
    // +CREG: 0,5  → registered (roaming)
    if (resp.indexOf(",1") >= 0 || resp.indexOf(",5") >= 0)
        return true;

    return false;
}

// ===========================================================
// WAIT UNTIL NETWORK UP
// ===========================================================
bool A7680C_waitForNetwork(uint32_t timeout = 15000)
{
    uint32_t t0 = millis();
    bool simOK = false;
    bool rfOK  = false;
    bool regOK = false;

    while (millis() - t0 < timeout)
    {
        // Clear buffer
        while (simSerial.available()) simSerial.read();

        // Check SIM
        simSerial.println("AT+CPIN?");
        delay(300);
        String r = "";
        while (simSerial.available()) r += char(simSerial.read());

        if (r.indexOf("READY") != -1)
            simOK = true;

        // Check RF mode
        simSerial.println("AT+CFUN?");
        delay(300);
        r = "";
        while (simSerial.available()) r += char(simSerial.read());

        if (r.indexOf("+CFUN: 1") != -1)
            rfOK = true;

        // Check network registration
        simSerial.println("AT+CREG?");
        delay(300);
        r = "";
        while (simSerial.available()) r += char(simSerial.read());

        if (r.indexOf(",1") != -1 || r.indexOf(",5") != -1)
            regOK = true;

        // Print status
        Serial.printf("[A7680C] SIM: %s | RF: %s | NET: %s\n",
                      simOK ? "OK" : "NO",
                      rfOK  ? "ON" : "OFF",
                      regOK ? "READY" : "NO");

        // All OK → return success
        if (simOK && rfOK && regOK)
        {
            Serial.println("[A7680C] ✔ Network READY");
            return true;
        }

        Serial.println("[A7680C] ...not yet");
        delay(1000);
    }

    Serial.println("[A7680C] ❌ Timeout waiting for network");
    return false;
}

void A7680C_sendSMS(const String &msg)
{
    if (!A7680C_waitForNetwork())
    {
        Serial.println("[A7680C] ❌ Cannot send SMS (no network)");
        return;
    }

    simSerial.printf("AT+CMGS=\"%s\"\r\n", PHONE);
    delay(600);
    simSerial.println(msg);
    delay(200);
    simSerial.write(26);
    delay(300);
    Serial.println("[A7680C] ✔ SMS Sent");
}

void A7680C_call(const String &phone)
{
    if (!A7680C_waitForNetwork())
    {
        Serial.println("[A7680C] ❌ Cannot call (no network)");
        return;
    }

    simSerial.printf("ATD%s;\r\n", phone.c_str());
    delay(300);
    Serial.println("[A7680C] ✔ Dialing...");
}
