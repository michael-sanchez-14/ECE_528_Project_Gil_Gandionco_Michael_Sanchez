
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define POTENTIOMETER_PIN 34
#define ESP_SELECTOR_PIN 35

#define LED1 13
#define LED2 12
#define LED3 14
#define LED4 27
#define LED5 26

// Receiver 1 MAC address
uint8_t receiver1[] = {
    0x58, 0x2A, 0xBD, 0xDB, 0xD5, 0x24
};

// Receiver 2 MAC address
uint8_t receiver2[] = {
    0xB4, 0xBF, 0xE9, 0x6F, 0xDA, 0x10
};

typedef struct {
    int stage;
    int espSelect;
} Message;

Message msg;

int previousStage = 0;
int previousSelection = -1;

const int ledPins[] = {
    LED1, LED2, LED3, LED4
};

void updateLEDs(int stage) {
    for (int i = 0; i < 4; i++) {
        digitalWrite(ledPins[i], i < stage ? HIGH : LOW);
    }
}

void sendCallback(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
    Serial.print("Send Status: ");
    if (status == ESP_NOW_SEND_SUCCESS) {
        Serial.println("SUCCESS");
    }
    else {
        Serial.println("FAILED");
    }
}

void addPeer(uint8_t *receiver) {
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, receiver, 6);
    peer.channel = 1;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;
    if (esp_now_add_peer(&peer) == ESP_OK) {
        Serial.println("Receiver registered");
    }
    else {
        Serial.println("Failed to register receiver");
    }
}

void sendToBothReceivers(int stage, int selection) {
    msg.stage = stage;
    msg.espSelect = selection;
    Serial.print("Stage: ");
    Serial.println(msg.stage);
    Serial.print("ESP 1 Selection: ");
    Serial.println(msg.espSelect);
    esp_now_send(receiver1, (uint8_t *)&msg, sizeof(msg));
    esp_now_send(receiver2, (uint8_t *)&msg, sizeof(msg));
}

void setup() {
    Serial.begin(115200);
    pinMode(POTENTIOMETER_PIN, INPUT);
    pinMode(ESP_SELECTOR_PIN, INPUT);
    analogReadResolution(12);
    analogSetPinAttenuation(POTENTIOMETER_PIN, ADC_11db);
    analogSetPinAttenuation(ESP_SELECTOR_PIN, ADC_11db);

    for (int i = 0; i < 4; i++) {
        pinMode(ledPins[i], OUTPUT);
        digitalWrite(ledPins[i], LOW);
    }
    
    pinMode(LED5, OUTPUT);
    digitalWrite(LED5, LOW);
    WiFi.mode(WIFI_STA);
    delay(500);
    esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
    if (esp_now_init() != ESP_OK) {
        return;
    }

    esp_now_register_send_cb(sendCallback);
    addPeer(receiver1);
    addPeer(receiver2);
    Serial.println("Transmitter Ready");
}

void loop() {
    int potValue = analogRead(POTENTIOMETER_PIN);
    int currentStage = (potValue * 4) / 4096 + 1;

    if (currentStage > 4) {
        currentStage = 4;
    }

    int selectorValue = analogRead(ESP_SELECTOR_PIN);
    int currentSelection;

    if (selectorValue < 2048) {
        currentSelection = 1;
        digitalWrite(LED5, HIGH);

    }
    else {
        currentSelection = 0;
        digitalWrite(LED5, LOW);
    }

    if (currentStage != previousStage || currentSelection != previousSelection) {
        updateLEDs(currentStage);
        sendToBothReceivers(currentStage, currentSelection);
        previousStage = currentStage;
        previousSelection = currentSelection;
    }
    delay(50);
}
