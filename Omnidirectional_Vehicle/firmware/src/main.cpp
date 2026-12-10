#include <Arduino.h>
#include "config.hpp"
#include "MecanumRover.hpp"
#include "Motor.hpp"
#include "VelocityVector.hpp"

namespace cfg = dt::config;

namespace {

constexpr float TEST_SPEED = 0.4f;
constexpr unsigned long MOVE_TIME_MS = 1500;
constexpr unsigned long PAUSE_TIME_MS = 1000;

} // namespace

dt::MecanumRover rover(
    dt::Motor(cfg::PIN_PWM_FL, cfg::PIN_IN1_FL, cfg::PIN_IN2_FL, cfg::INV_FL),
    dt::Motor(cfg::PIN_PWM_FR, cfg::PIN_IN1_FR, cfg::PIN_IN2_FR, cfg::INV_FR),
    dt::Motor(cfg::PIN_PWM_RL, cfg::PIN_IN1_RL, cfg::PIN_IN2_RL, cfg::INV_RL),
    dt::Motor(cfg::PIN_PWM_RR, cfg::PIN_IN1_RR, cfg::PIN_IN2_RR, cfg::INV_RR),
    cfg::PIN_STBY
);

void run_test_step(const char* label, const dt::VelocityVector& cmd, bool use_brake) {
    Serial.println(label);

    if (!rover.drive(cmd)) {
        Serial.println("Blad: wartosc predkosci poza zakresem!");
        rover.brake();
        return;
    }

    delay(MOVE_TIME_MS);

    if (use_brake) {
        Serial.println("  -> brake()");
        rover.brake();
    } else {
        Serial.println("  -> coast()");
        rover.coast();
    }

    delay(PAUSE_TIME_MS);
}

void setup() {
    Serial.begin(115200);
    rover.begin();

    Serial.println("Start testu napedu za 2 s...");
    delay(2000);
}

void loop() {
    run_test_step("1. Przod (+vx)", dt::VelocityVector(TEST_SPEED, 0.0f, 0.0f), false);
    run_test_step("2. Tyl (-vx)", dt::VelocityVector(-TEST_SPEED, 0.0f, 0.0f), false);
    run_test_step("3. Bok w lewo (+vy)", dt::VelocityVector(0.0f, TEST_SPEED, 0.0f), false);
    run_test_step("4. Bok w prawo (-vy) + brake", dt::VelocityVector(0.0f, -TEST_SPEED, 0.0f), true);
    run_test_step("5. Obrot w lewo (+wz) + brake", dt::VelocityVector(0.0f, 0.0f, TEST_SPEED), true);
    run_test_step("6. Skos przod-lewo (+vx, +vy)", dt::VelocityVector(TEST_SPEED, TEST_SPEED, 0.0f), true);

    Serial.println("=== Koniec cyklu, pauza 3 s ===");
    delay(3000);
}