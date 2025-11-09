#ifndef NormalPushRoutine_H
#define NormalPushRoutine_H

#include <Arduino.h>

#include "SumoSubroutine.h"

#define MOTOR_SCALE 3.0f
#define MAX_POWER 255
namespace Classes {

/**
 * @class NormalPushRoutine
 * @brief Pushes opponent off the ring using all 5 distance sensors.
 *
 * Behavior:
 *  - Uses a 5-sensor decision tree to arc, bias, or push forward.
 *
 * Runs indefinitely until interrupted.
 * - If line is detected with < 2 sensors active, triggers line escape.
 * - If line is detected with >= 2 sensors active, stops (assumes push-out).
s*/
class NormalPushRoutine : public SumoSubroutine {
 public:
  NormalPushRoutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : SumoSubroutine(baseSetup, sumoSetup) {}

  virtual ~NormalPushRoutine() = default;

  void start() override {
    SumoSubroutine::reset();
    brakeFlag = false;
  }

  void execute() override {
    // --- Sensor Reading ---
    bool left = m_sumoSetup.tof.getDistance(0) < 700;
    bool left_middle =
        m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::LEFT) ||
        m_sumoSetup.tof.getDistance(1) < 700;
    bool middle =
        m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::MIDDLE) ||
        m_sumoSetup.tof.getDistance(2) < 700;
    bool right_middle =
        m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::RIGHT) ||
        m_sumoSetup.tof.getDistance(3) < 700;
    bool right =
        m_sumoSetup.tof.getDistance(4) < 700;

    // Count all 5 sensors
    int sensorCount = (left ? 1 : 0) + (left_middle ? 1 : 0) +
                      (middle ? 1 : 0) + (right_middle ? 1 : 0) +
                      (right ? 1 : 0);
    bool anyDetected = sensorCount > 0;

    int16_t m1 = 0;
    int16_t m2 = 0;

    bool isOnGround =
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::LEFT_TOP) >
            200 &&
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::RIGHT_TOP) > 200;

    // New line detection logic
    if (!isOnGround) {
      if (sensorCount >= 2) {
        // Line detected AND pushing opponent (>= 2 sensors)
        // Stop and brake, we won.
        m_isFinished = true;
        brakeFlag = true;
      } else {
        // Line detected but opponent lost (< 2 sensors)
        // Trigger line escape interrupt.
        m_lineInterrupt = true;
      }
      stop();
      return;
    }

    if (m_sumoSetup.button.wasPressed()) {
      m_isFinished = true;
      stop();
      return;
    }

// --- Expanded 5-Sensor Decision Tree ---
    if ((left && left_middle && middle && right_middle && right) ||
        (left_middle && middle && right_middle)) {
      // All 5 or strong central 3 — full push
      // This matches the note "full throttle should be center, left center and right center"
      m1 = 100;
      m2 = 100;
      setLed(255, 0, 0);  // red
    } else if (left && left_middle && middle) {
      // Strong left bias — arc left
      m1 = 40;
      m2 = 60;
      setLed(255, 128, 0);  // orange
    } else if (middle && right_middle && right) {
      // Strong right bias — arc right
      m1 = 60;
      m2 = 40;
      setLed(255, 128, 0);  // orange
    } else if (left_middle && middle) {
      // Left + middle — bias left
      m1 = 30;
      m2 = 60;
      setLed(255, 128, 0);  // orange
    } else if (right_middle && middle) {
      // Right + middle — bias right
      m1 = 60;
      m2 = 30;
      setLed(255, 128, 0);  // orange
    } else if (middle) {
      // Center only — straight push
      m1 = 40; // This is a medium-strong push, not full throttle
      m2 = 40;
      setLed(0, 255, 0);  // green
    } else if (left && left_middle) {
      // Far left - strong arc left
      m1 = 10;
      m2 = 50;
      setLed(0, 0, 255);  // blue
    } else if (right && right_middle) {
      // Far right - strong arc right
      m1 = 50;
      m2 = 10;
      setLed(0, 0, 255);  // blue
    } else if (left_middle) {
      // Gentle left arc
      m1 = 20;
      m2 = 50;
      setLed(0, 255, 255);  // cyan
    } else if (right_middle) {
      // Gentle right arc
      m1 = 50;
      m2 = 20;
      setLed(0, 255, 255);  // cyan
    } else if (left) {
      // Left only — stationary turn left to face opponent
      // (This is what "turn stationary" means!!!)
      m1 = -30; // Left motor reverse
      m2 = 30;  // Right motor forward
      setLed(0, 0, 255);  // blue
    } else if (right) {
      // Right only — stationary turn right to face opponent
      m1 = 30;  // Left motor forward
      m2 = -30; // Right motor reverse
      setLed(0, 0, 255);  // blue
    } else {
      // None detected —  move forward slowly to search
      m1 = 6;
      m2 = 6;
      setLed(255, 255, 0);  //+ yellow = searching
    }

    // Clamp to ±100
    m1 = constrain(m1 * MOTOR_SCALE, -MAX_POWER, MAX_POWER);
    m2 = constrain(m2 * MOTOR_SCALE, -MAX_POWER, MAX_POWER);

    driveMotors(m1, m2);
  }

  void stop() override {
    if (brakeFlag) {
      m_sumoSetup.motor1.brake();
      m_sumoSetup.motor2.brake();
    } else {
      m_sumoSetup.motor1.coast();
      m_sumoSetup.motor2.coast();
    }
  }

 private:
  void driveMotors(int16_t m1, int16_t m2) {
    if (m1 > 0)
      m_sumoSetup.motor1.forward(m1);
    else if (m1 < 0)
      m_sumoSetup.motor1.backward(-m1);
    else
      m_sumoSetup.motor1.brake();  // Brake instead of coast if 0

    if (m2 > 0)
      m_sumoSetup.motor2.forward(m2);
    else if (m2 < 0)
      m_sumoSetup.motor2.backward(-m2);
    else
      m_sumoSetup.motor2.brake();  // Brake instead of coast if 0
  }

  void setLed(uint8_t r, uint8_t g, uint8_t b) {
    // quick color on all 3 LEDs for state feedback
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(0, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(1, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(2, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(3, r, g, b));
  }

  bool brakeFlag = false;
};

}  // namespace Classes

#endif  // NormalPushRoutine_H