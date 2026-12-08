
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define ESP_STATUS 2

#define STAGE1 4
#define STAGE2 5
#define STAGE3 18
#define STAGE4 19

// Receiver MAC addresses
uint8_t receiver1[] = {
    0x58, 0x2A, 0xBD, 0xDB, 0xD5, 0x24
};

uint8_t receiver2[] = {
    0xB4, 0xBF, 0xE9, 0x6F, 0xDA, 0x10
};

typedef struct {
    int stage;
    int espSelect;
} Message;

Message incomingMessage;

const int stagePins[] = {
    STAGE1,
    STAGE2,
    STAGE3,
    STAGE4
};

bool isReceiver1;
void updateStage(int stage) {
    for (int i = 0; i < 4; i++) {
        digitalWrite(stagePins[i], LOW);
    }
    if (stage >= 1 && stage <= 4) {
        digitalWrite(stagePins[stage - 1], HIGH);
    }
}

void receivedData(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
    if (len == sizeof(Message)) {
        memcpy(&incomingMessage, data, sizeof(incomingMessage));
        int receivedStage = incomingMessage.stage;
        int selection = incomingMessage.espSelect;
        bool identifiesAsESP1;
        if (isReceiver1) {
            identifiesAsESP1 = (selection == 1);
        }
        else {
            identifiesAsESP1 = (selection == 0);
        }
        Serial.print("My ESP Number: ");
        Serial.println(identifiesAsESP1 ? 1 : 2);
        Serial.print("Received Stage: ");
        Serial.println(receivedStage);
        digitalWrite(ESP_STATUS, identifiesAsESP1 ? HIGH : LOW);
        updateStage(receivedStage);
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(ESP_STATUS, OUTPUT);
    digitalWrite(ESP_STATUS, LOW);
    for (int i = 0; i < 4; i++) {
        pinMode(stagePins[i], OUTPUT);
        digitalWrite(stagePins[i], LOW);
    }

    WiFi.mode(WIFI_STA);
    delay(500);
    esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
    String mac = WiFi.macAddress();
    Serial.print("Receiver MAC: ");
    Serial.println(mac);
    if (mac == "58:2A:BD:DB:D5:24") {
        isReceiver1 = true;
    }
    else if (mac == "B4:BF:E9:6F:DA:10") {
        isReceiver1 = false;
    }
    else {
        Serial.println("Unknown receiver MAC");
        return;
    }

    if (esp_now_init() != ESP_OK) {
        return;
    }

    esp_now_register_recv_cb(receivedData);
    Serial.print("Physical Receiver: ");
    Serial.println(isReceiver1 ? 1 : 2);
    Serial.println("Receiver Ready");
}

void loop() {

}
