void setup()
{
  Serial.begin(115200);
  
  delay(1000);
  
  // Transmission test (ESP32 -> PC)
  Serial.println("\nESP32 Transmission test START");
  Serial.println("\nInput 'T' to test data reception");
}

void loop()
{
  // Reception test (PC -> ESP32)
  if (Serial.available() > 0) {
    char incomingByte = Serial.read();
    
    if (incomingByte != '\n' && incomingByte != '\r') {
      Serial.print("\nReceived command from PC: ");
      Serial.println(incomingByte);
      
      if (incomingByte == 'T' || incomingByte == 't') {
        Serial.println("\nSUCCESS! Two-way communication is working correctly.");
      } else {
        Serial.println("\nUnrecognized command, but the connection is working..");
      }
    }
  }
}