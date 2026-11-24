#include "TB6612Motor.hpp"
#include <Arduino.h>
#include <cmath>

TB6612Motor::TB6612Motor(uint8_t pinPwm, uint8_t pinIn1, uint8_t pinIn2, bool isInverted) : pinPwm(pinPwm), pinIn1(pinIn1), pinIn2(pinIn2), isInverted(isInverted) {}

void TB6612Motor::begin() {
    pinMode(pinPwm, OUTPUT);
    pinMode(pinIn1, OUTPUT);
    pinMode(pinIn2, OUTPUT);

    stop();
}

void TB6612Motor::setSpeed(float speed) {
    speed = constrain(speed, -1.0f, 1.0f);

    if (isInverted) {
        speed = -speed;
    }

    if (std::fabs(speed) < DEADZONE) {
        stop();
        return;
    }

    if (speed > 0.0f) {
        digitalWrite(pinIn1, HIGH);
        digitalWrite(pinIn2, LOW);
    }
    else {
        digitalWrite(pinIn1, LOW);
        digitalWrite(pinIn2, HIGH);
    }

    float pwm = std::fabs(speed) * 255.0f;

    analogWrite(pinPwm, static_cast<int>(pwm));
}

void TB6612Motor::stop() {
    digitalWrite(pinIn1, LOW);
    digitalWrite(pinIn2, LOW);

    analogWrite(pinPwm, 0);
}