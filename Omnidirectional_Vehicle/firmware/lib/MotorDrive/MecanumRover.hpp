#pragma once

#include "Motor.hpp"
#include "VelocityVector.hpp"
#include <cstdint>

namespace dt {

class MecanumRover {
private:
    Motor m_front_left;
    Motor m_front_right;
    Motor m_rear_left;
    Motor m_rear_right;
    uint8_t m_pin_stby;

public:
    constexpr MecanumRover(const Motor& fl, const Motor& fr, const Motor& rl, const Motor& rr, uint8_t pin_stby) :
        m_front_left(fl), m_front_right(fr), m_rear_left(rl), m_rear_right(rr), m_pin_stby(pin_stby) {}
    
    void begin();
    void set_enabled(bool enabled);
    bool drive(const VelocityVector& cmd);
    void coast();
    void brake();
};

} // namespace dt