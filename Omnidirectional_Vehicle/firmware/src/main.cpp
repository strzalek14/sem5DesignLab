//***************************
//TEMPORARY MAIN FOR TESTING
//***************************

#include <Arduino.h>
#include "TB6612Motor.hpp"

constexpr uint8_t PIN_STBY = 33;


TB6612Motor motorFL(23, 21, 22, false); // Front-Left
TB6612Motor motorRL(5, 19, 18, false); // Rear-Left
TB6612Motor motorFR(17, 4, 16, true); // Front-Right
TB6612Motor motorRR(25, 27, 26, true); // Rear-Right

// temporary function for testing
void testMotor(Motor& motor, const char* name) {
    Serial.print("Test: ");
    Serial.println(name);

    motor.setSpeed(0.5f); // 50% power
    delay(2000);
    motor.stop();
    delay(1000);
}

void setup() {
    Serial.begin(115200);

    pinMode(PIN_STBY, OUTPUT);
    digitalWrite(PIN_STBY, LOW);

    motorFL.begin();
    motorFR.begin();
    motorRL.begin();
    motorRR.begin();

    Serial.println("Test starts in 2 seconds...");
    delay(2000);

    digitalWrite(PIN_STBY, HIGH);

    testMotor(motorFL, "Front-Left");
    testMotor(motorRL, "Right-Left");
    testMotor(motorFR, "Front-Right");
    testMotor(motorRR, "Rear-Right");

    digitalWrite(PIN_STBY, LOW);
    Serial.println("Test compledted.");
}

void loop() {
    
}