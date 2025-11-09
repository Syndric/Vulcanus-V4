#ifndef PRESTARTROUTINE_H
#define PRESTARTROUTINE_H

#include <Arduino.h>

#include "SumoSubroutine.h"

namespace Classes {

/**
 * @class PreStartRoutine.h
 */
class PreStartRoutine : public SumoSubroutine {
 private:
  // --- Constants for Behavior ---
  static constexpr unsigned long START_TIMER = 5000;
  static constexpr unsigned long START_WAIT = 150;

 public:
  PreStartRoutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup, const bool launch)
      : SumoSubroutine(baseSetup, sumoSetup), launch(launch) {}

  virtual ~PreStartRoutine() = default;

  // life-cycle
  void start() override {
    SumoSubroutine::reset();
    stage_ = 0;
    stage_start_ms_ = millis();
    setLed(0, 255, 0);  // Green: 
  }

  void execute() override {
    // --- State Machine ---
    switch (stage_) {
      case 0: {  // Reversing
        if (millis() - stage_start_ms_ >= START_TIMER) {
          stage_ = 1;
          stage_start_ms_ = millis();
          m_sumoSetup.servos.writeAngle(0,180);
          if(launch) {
            m_sumoSetup.motor1.forward(150);
            m_sumoSetup.motor2.forward(150);
          }
          setLed(255, 255, 0);
        }
        break;
      }

      case 1: {  // Waiting for servo to drop
        if (millis() - stage_start_ms_ >= START_WAIT) {
          // Time is up, transition to stop stage
          stage_ = 2;
          // Let case 2 handle the motor stop and LED change
        }
        break;
      }

      case 2: {  // Stop and Finish
        m_sumoSetup.motor1.coast();
        m_sumoSetup.motor2.coast();
        m_isFinished = true;
        setLed(0, 0, 0);  // Green: Finished/Safe
        break;
      }
    }
  }

  void stop() override {
    // Hard stop
    m_sumoSetup.motor1.coast();
    m_sumoSetup.motor2.coast();
    setLed(0, 0, 0);  // Off
  }

 private:
  /**
   * @brief Helper to set all LEDs to the same color.
   */
  void setLed(uint8_t r, uint8_t g, uint8_t b) {
    // quick color on all 4 LEDs for state feedback
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(0, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(1, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(2, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(3, r, g, b));
  }

  uint8_t stage_ = 0;
  unsigned long stage_start_ms_ = 0;
  bool launch = false;
};

}  // namespace Classes

#endif  // PreStartRoutine_H