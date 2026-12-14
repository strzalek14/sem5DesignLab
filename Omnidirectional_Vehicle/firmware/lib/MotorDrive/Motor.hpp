#pragma once

#include <cstdint>

namespace dt {

class Motor {
private:
    uint8_t m_pin_pwm;
    uint8_t m_pin_in1;
    uint8_t m_pin_in2;
    bool m_is_inverted;

    static constexpr float DEADZONE = 0.05f;
    static constexpr float MIN_SPEED = -1.0f;
    static constexpr float MAX_SPEED = 1.0f;
    static constexpr float MAX_PWM = 255.0f;

public:
    constexpr Motor(uint8_t pin_pwm, uint8_t pin_in1, uint8_t pin_in2, bool is_inverted) :
        m_pin_pwm(pin_pwm), m_pin_in1(pin_in1), m_pin_in2(pin_in2), m_is_inverted(is_inverted) {}
  
    void begin();
    bool set_speed(float speed);
    void coast();
    void brake();
};

} // namespace dt