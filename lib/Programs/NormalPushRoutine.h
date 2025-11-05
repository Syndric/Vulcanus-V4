#ifndef NormalPushRoutine_H
#define NormalPushRoutine_H

#include <Arduino.h>

#include "SumoSubroutine.h"

namespace Classes {

/**
 * @class NormalPushRoutine
 * @brief Pushes opponent off the ring using distance sensors.
 *
 * Assumption: opponent will eventually be detected, so no search spinning for
 * now.. Behavior:
 *  - Middle: push forward
 *  - Left: arc left
 *  - Right: arc right
 *  - Left + Middle: bias left push
 *  - Right + Middle: bias right push
 *  - All: full forward charge
 *  - None: stay still and wait
 *
 * Runs indefinitely until interrupted by SubroutineManager (e.g., line
 * detected).
 */
class NormalPushRoutine : public SumoSubroutine {
 public:
  NormalPushRoutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : SumoSubroutine(baseSetup, sumoSetup) {}

  virtual ~NormalPushRoutine() = default;

  void start() override { SumoSubroutine::reset(); }

  void execute() override {
    bool left =
        m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::LEFT);
    bool middle =
        m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::MIDDLE);
    bool right =
        m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::RIGHT);
    bool anyDetected = left || middle || right;

    int16_t m1 = 0;
    int16_t m2 = 0;

    bool isOnGround =
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::LEFT_TOP) >
            200 &&
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::RIGHT_TOP) >
            200 &&
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::BACK) > 200;

    if (!isOnGround && !anyDetected) {
      m_lineInterrupt = true;
      stop();
      return;
    } else if(!isOnGround && anyDetected) {
        m_isFinished = true;
        stop();
    }

    if(m_sumoSetup.button.wasPressed()) {
      m_isFinished = true;
      stop();
      return;
    }

    // --- Decision tree ---
    if (left && middle && right) {
      // All sensors — opponent dead center, go full push
      m1 = 255;
      m2 = 255;
      setLed(255, 0, 0);  // red
    } else if (left && middle) {
      // Left + middle — push left bias
      m1 = 10;
      m2 = 20;
      setLed(255, 128, 0);  // orange
    } else if (right && middle) {
      // Right + middle — push right bias
      m1 = 20;
      m2 = 10;
      setLed(255, 128, 0);  // orange
    } else if (middle) {
      // Center only — straight push
      m1 = 20;
      m2 = 20;
      setLed(0, 255, 0);  // green
    } else if (left) {
      // Left only — arc left to re-center
      m1 = 0;
      m2 = 10;
      setLed(0, 0, 255);  // blue
    } else if (right) {
      // Right only — arc right to re-center
      m1 = 10;
      m2 = 0;
      setLed(0, 0, 255);  // blue
    } else {
      // None detected —  move fowrard
      m1 = 10;
      m2 = 10;
      setLed(255, 255, 0);  // yellow = idle
    }

    // Clamp to ±100
    m1 = constrain(m1, -255, 255);
    m2 = constrain(m2, -255, 255);

    driveMotors(m1, m2);
  }

  void stop() override {
    m_sumoSetup.motor1.coast();
    m_sumoSetup.motor2.coast();
  }

 private:
  void driveMotors(int16_t m1, int16_t m2) {
    if (m1 > 0)
      m_sumoSetup.motor1.forward(m1);
    else if (m1 < 0)
      m_sumoSetup.motor1.backward(-m1);
    else
      m_sumoSetup.motor1.brake();

    if (m2 > 0)
      m_sumoSetup.motor2.forward(m2);
    else if (m2 < 0)
      m_sumoSetup.motor2.backward(-m2);
    else
      m_sumoSetup.motor2.brake();
  }

  void setLed(uint8_t r, uint8_t g, uint8_t b) {
    // quick color on all 3 LEDs for state feedback
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(0, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(1, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(2, r, g, b));
  }
};

}  // namespace Classes

#endif  // NormalPushRoutine_H
