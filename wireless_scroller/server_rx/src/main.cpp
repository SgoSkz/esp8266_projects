#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WiFiUdp.h>

#define SSID "hdn"
#define PASS "hdn228989"
// #define PORT 6967
#define rxPORT 6967

IPAddress local(192,168,1,2);
IPAddress gateway(192,168,1,1);
IPAddress subnet(255,255,255,0);

WiFiUDP udp;
char pkt[255];

void setup() { 
    pinMode(12, INPUT_PULLUP);
    pinMode(13, OUTPUT);
    pinMode(14, INPUT_PULLUP);
    Serial.begin(115200);
    GPOC = 1 << 13;
    WiFi.softAPConfig(local, gateway, subnet);
    WiFi.softAP(SSID, PASS);
    delay(500);
    IPAddress IP = WiFi.softAPIP();

    // Serial.printf("Listening on UDP port %d\n", rxPORT);
    udp.begin(rxPORT);
}

void loop() {
    // Listen for incoming UDP packets
    int packetSize = udp.parsePacket();
    if (packetSize) {
      int len = udp.read(pkt, 255);
      if (len > 0) {
        pkt[len] = 0;
      }
      Serial.printf("UDP packet received: %s\r\n", pkt);
    }
}
