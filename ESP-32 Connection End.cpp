#include <WiFi.h>
#include "esp_wifi.h"

int current_channel = 1;

// The callback function that runs every time a packet is intercepted
void wifi_promiscuous_cb(void* buf, wifi_promiscuous_pkt_type_t type) {
  wifi_promiscuous_pkt_t *pkt = (wifi_promiscuous_pkt_t*)buf;
  
  // Stream the data to the Raspberry Pi over USB Serial
  // Format: Channel, RSSI, Packet Length
  Serial.printf("%d,%d,%d\n", current_channel, pkt->rx_ctrl.rssi, pkt->rx_ctrl.sig_len);
}

void setup() {
  Serial.begin(115200);
  
  // Set Wi-Fi to station mode and disconnect to free the radio
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // Enable promiscuous mode to see all traffic
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(&wifi_promiscuous_cb);
}

void loop() {
  // Channel hop every second Channels 1-14
  esp_wifi_set_channel(current_channel, WIFI_SECOND_CHAN_NONE);
  delay(1000); 
  
  current_channel++;
  if (current_channel > 14) {
    current_channel = 1;
  }
}