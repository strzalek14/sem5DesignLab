#include "Motor.hpp"
#include <Arduino.h>
#include <cmath>

namespace dt {

void Motor::begin() {
    pinMode(m_pin_pwm, OUTPUT);
    pinMode(m_pin_in1, OUTPUT);
    pinMode(m_pin_in2, OUTPUT);

    coast();
}

bool Motor::set_speed(float speed) {
    if (speed < MIN_SPEED || speed > MAX_SPEED) {
        return false;
    }

    if (m_is_inverted) {
        speed = -speed;
    }

    if (std::fabs(speed) < DEADZONE) {
        coast();
        return true;
    }

    if (speed > 0.0f) {
        digitalWrite(m_pin_in1, HIGH);
        digitalWrite(m_pin_in2, LOW);
    }
    else {
        digitalWrite(m_pin_in1, LOW);
        digitalWrite(m_pin_in2, HIGH);
    }

    float pwm = std::fabs(speed) * MAX_PWM;

    analogWrite(m_pin_pwm, static_cast<int>(pwm));

    return true;
}

void Motor::coast() {
    digitalWrite(m_pin_in1, LOW);
    digitalWrite(m_pin_in2, LOW);
    analogWrite(m_pin_pwm, 0);
}

void Motor::brake() {
    digitalWrite(m_pin_in1, HIGH);
    digitalWrite(m_pin_in2, HIGH);
    analogWrite(m_pin_pwm, 0);
}

} // namespace dt