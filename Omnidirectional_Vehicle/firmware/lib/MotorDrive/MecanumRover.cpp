#include "MecanumRover.hpp"
#include <Arduino.h>
#include <algorithm>
#include <cmath>

namespace dt {

void MecanumRover::begin() {
    m_front_left.begin();
    m_front_right.begin();
    m_rear_left.begin();
    m_rear_right.begin();
    
    pinMode(m_pin_stby, OUTPUT);
    set_enabled(true);
}

void MecanumRover::set_enabled(bool enabled) {
    if (enabled) {
        digitalWrite(m_pin_stby, HIGH);
    } else {
        digitalWrite(m_pin_stby, LOW);
    }
}

bool MecanumRover::drive(const VelocityVector& cmd) {
    float vx = cmd.get_vx();
    float vy = cmd.get_vy();
    float wz = cmd.get_wz();

    float v_fl = vx - vy - wz;
    float v_fr = vx + vy + wz;
    float v_rl = vx + vy - wz;
    float v_rr = vx - vy + wz;

    float mag_max = std::max({std::fabs(v_fl), std::fabs(v_fr), std::fabs(v_rl), std::fabs(v_rr)});
    
    if (mag_max > 1.0f) {
        v_fl /= mag_max;
        v_fr /= mag_max;
        v_rl /= mag_max;
        v_rr /= mag_max;
    }

    bool fl_ok = m_front_left.set_speed(v_fl);
    bool fr_ok = m_front_right.set_speed(v_fr);
    bool rl_ok = m_rear_left.set_speed(v_rl);
    bool rr_ok = m_rear_right.set_speed(v_rr);

    return fl_ok && fr_ok && rl_ok && rr_ok;
}

void MecanumRover::coast() {
    m_front_left.coast();
    m_front_right.coast();
    m_rear_left.coast();
    m_rear_right.coast();
}

void MecanumRover::brake() {
    m_front_left.brake();
    m_front_right.brake();
    m_rear_left.brake();
    m_rear_right.brake();
}

} // namespace dt