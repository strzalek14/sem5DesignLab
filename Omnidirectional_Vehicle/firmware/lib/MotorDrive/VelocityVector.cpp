#include "VelocityVector.hpp"
#include <cmath>

namespace dt {

bool VelocityVector::set_vx(float vx) {
    if (vx < MIN_VAL || vx > MAX_VAL) {
        return false;
    }
    m_vx = vx;
    return true;
}

bool VelocityVector::set_vy(float vy) {
    if (vy < MIN_VAL || vy > MAX_VAL) {
        return false;
    }
    m_vy = vy;
    return true;
}

bool VelocityVector::set_wz(float wz) {
    if (wz < MIN_VAL || wz > MAX_VAL) {
        return false;
    }
    m_wz = wz;
    return true;
}

VelocityVector VelocityVector::operator+(const VelocityVector& other) const {
    return VelocityVector(m_vx + other.m_vx, m_vy + other.m_vy, m_wz + other.m_wz);
}

VelocityVector VelocityVector::operator-(const VelocityVector& other) const {
    return VelocityVector(m_vx - other.m_vx, m_vy - other.m_vy, m_wz - other.m_wz);
}

VelocityVector VelocityVector::operator*(float scalar) const {
    return VelocityVector(m_vx * scalar, m_vy * scalar, m_wz * scalar);
}

VelocityVector& VelocityVector::operator+=(const VelocityVector& other) {
    m_vx += other.m_vx;
    m_vy += other.m_vy;
    m_wz += other.m_wz;
    return *this;
}

bool VelocityVector::operator==(const VelocityVector& other) const {
    return std::fabs(m_vx - other.m_vx) < EPSILON 
        && std::fabs(m_vy - other.m_vy) < EPSILON 
        && std::fabs(m_wz - other.m_wz) < EPSILON;
        
}

bool VelocityVector::operator!=(const VelocityVector& other) const {
    return !(*this == other);
}

} // namespace dt