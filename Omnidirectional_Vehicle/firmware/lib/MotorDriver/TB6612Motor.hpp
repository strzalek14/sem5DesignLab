#pragma once

#include "Motor.hpp"
#include <cstdint>

class TB6612Motor : public Motor {
private:
    static constexpr float DEADZONE = 0.05f;    

    uint8_t pinPwm, pinIn1, pinIn2;
    bool isInverted;

public:
    TB6612Motor(uint8_t pinPwm, uint8_t pinIn1, uint8_t pinIn2, bool isInverted = false);

    void begin() override;
    void setSpeed(float speed) override;
    void stop() override;

};