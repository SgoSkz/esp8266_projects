#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

#define SSID "hdn"
#define PASS "hdn228989"
// #define PORT 6967
#define rxIP "192.168.1.2"
#define rxPORT 6967

IPAddress local(192,168,1,69);
IPAddress gateway(192,168,1,1);
IPAddress subnet(255,255,255,0);

uint8 state, last_state;
void setup() { 
    pinMode(12, INPUT_PULLUP);
    pinMode(13, OUTPUT);
    pinMode(14, INPUT_PULLUP);
    Serial.begin(115200);
    GPOC = 1 << 13;
    WiFi.config(local, gateway, subnet);
    WiFi.begin(SSID, PASS);
    while(WiFi.status() != WL_CONNECTED) {
      delay(500);
    }
    delay(500);
    IPAddress IP = WiFi.localIP();
}

WiFiUDP udp;
void loop() {
  // delay(250);
  // GPOC = 1 << 2;
  // delay(250);
  state = GPIP(14) << 1 | GPIP(12);
  // Serial.printf("%d,%d\r\n", GPIP(14), GPIP(12));
  if (state != last_state) {
    // udp.begin(PORT);
    if(udp.beginPacket(rxIP, rxPORT)) {
      Serial.printf("OK\r\n");
    } else {
      Serial.printf("Failed!\r\n");
    }
    switch (state) {
    case 0b00:
      if (last_state == 0b11) { // clockwise
        Serial.printf("Clockwise\r\n");
        udp.printf("Clockwise\r\n");
      } else {
        Serial.printf("Counter-Clockwise\r\n");
        udp.printf("Counter-Clockwise\r\n");
      }
      break;
    case 0b01:
      if (last_state == 0b00) { // clockwise
        Serial.printf("Clockwise\r\n");
        udp.printf("Clockwise\r\n");
      } else {
        Serial.printf("Counter-Clockwise\r\n");
        udp.printf("Counter-Clockwise\r\n");
      }
      break;
    case 0b11:
      if (last_state == 0b01) { // clockwise
        Serial.printf("Clockwise\r\n");
        udp.printf("Clockwise\r\n");
      } else {
        Serial.printf("Counter-Clockwise\r\n");
        udp.printf("Counter-Clockwise\r\n");
      }
      break;
    default:
      break;
    }
    udp.endPacket();
  }
  last_state = state;
}
