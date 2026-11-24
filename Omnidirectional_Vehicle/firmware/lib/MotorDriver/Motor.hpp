#pragma once

class Motor {
public:
    virtual void begin() = 0;
    virtual void setSpeed(float speed) = 0;
    virtual void stop() = 0;

    virtual ~Motor() = default;
};