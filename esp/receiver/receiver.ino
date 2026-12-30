// ESP32 #2: PC (USB serial) <-> ESP-NOW
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define CHANNEL 1            // must match on both ESPs
#define MAX_LEN 200          // same as UART_MSG_MAX_LEN on STM32

struct Message {
  int len;
  uint8_t data[MAX_LEN];
};

uint8_t peerAddress[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};  // broadcast
QueueHandle_t rxQueue;

char buffer[MAX_LEN];
size_t length = 0;
bool tooLong = false;

// Runs in the Wi-Fi task, so only copy the data to a queue
void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len <= 0 || len > MAX_LEN) return;
  Message msg;
  msg.len = len;
  memcpy(msg.data, data, len);
  xQueueSend(rxQueue, &msg, 0);
}

void setup() {
  Serial.begin(115200);
  rxQueue = xQueueCreate(8, sizeof(Message));

  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    while (true) delay(1000);
  }
  esp_now_register_recv_cb(onReceive);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, peerAddress, 6);
  peer.channel = CHANNEL;
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) Serial.println("Failed to add peer");

  Serial.println("Ready");
}

void loop() {
  // PC -> ESP-NOW
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;

    if (c == '\n') {
      if (tooLong) {
        Serial.println("Message too long, dropped");
      } else if (length > 0) {
        esp_err_t result = esp_now_send(peerAddress, (uint8_t *)buffer, length);
        if (result != ESP_OK) Serial.println(esp_err_to_name(result));
      }
      length = 0;
      tooLong = false;
    } else if (length < MAX_LEN) {
      buffer[length++] = c;
    } else {
      tooLong = true;
    }
  }

  // ESP-NOW -> PC
  Message msg;
  while (xQueueReceive(rxQueue, &msg, 0)) {
    Serial.write(msg.data, msg.len);
    Serial.write('\n');
  }
  delay(1);
}
