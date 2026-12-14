#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "MecanumRover";
const char* pass = "12345678";
const int udpPort = 4210;

WiFiUDP udp;

struct __attribute__((packed)) ControlPacket {
  float vx;
  float vy;
  float wz;
};

ControlPacket cmd = {0.0f, 0.0f, 0.0f};
unsigned long lastPacketTime = 0;

void setup() {
  Serial.begin(115200);
  
  WiFi.softAP(ssid, pass); // default: 192.168.4.1
  udp.begin(udpPort);
  
  Serial.print("AP ready. IP ESP32: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  int packetSize = udp.parsePacket();
  
  if (packetSize == sizeof(ControlPacket)) {
    udp.read((uint8_t*)&cmd, sizeof(ControlPacket));
    lastPacketTime = millis();

    // Terminal view only for tests (motor control eventually)
    Serial.printf("Received -> vx: %.2f | vy: %.2f | wz: %.2f\n", cmd.vx, cmd.vy, cmd.wz);
    
    // TODO: ringBuffer.push(cmd);
  }

  // Simple watchdog (300 ms without packet = STOP)
  if (millis() - lastPacketTime > 300) {
    cmd = {0.0f, 0.0f, 0.0f};
    // TODO: digitalWrite(STBY_PIN, LOW);
  }
}