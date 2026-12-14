#pragma once

namespace dt {
    
class VelocityVector {
private:
    float m_vx;
    float m_vy;
    float m_wz;

    static constexpr float MIN_VAL = -1.0f;
    static constexpr float MAX_VAL = 1.0f;
    static constexpr float EPSILON = 1e-4f;

public:
    constexpr VelocityVector() : m_vx(0.0f), m_vy(0.0f), m_wz(0.0f) {};

    constexpr VelocityVector(float vx, float vy, float wz) : 
        m_vx(vx), m_vy(vy), m_wz(wz) {}

    constexpr float get_vx() const {
        return m_vx;
    }
    
    constexpr float get_vy() const {
        return m_vy;
    }

    constexpr float get_wz() const {
        return m_wz;
    }


    bool set_vx(float vx);
    bool set_vy(float vy);
    bool set_wz(float wz);

    VelocityVector operator+(const VelocityVector& other) const;
    VelocityVector operator-(const VelocityVector& other) const;
    VelocityVector operator*(float scalar) const;
    VelocityVector& operator+=(const VelocityVector& other);
    bool operator==(const VelocityVector& other) const;
    bool operator!=(const VelocityVector& other) const;

};

} // namespace dt