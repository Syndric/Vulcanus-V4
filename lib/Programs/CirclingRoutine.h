#ifndef CIRCLINGROUTINE_H
#define CIRCLINGROUTINE_H

#include <Arduino.h>

#include "SumoSubroutine.h"

namespace Classes {

/**
 * @class CirclingRoutine.h
 */
class CirclingRoutine : public SumoSubroutine {
 private:
  // --- Constants for Behavior ---
  static constexpr unsigned long CURVE_DURATION_MS = 275;
  static constexpr unsigned long PIVOT_DURATION_MS = 150;
  static constexpr uint8_t REVERSE_SPEED = 100;
  static constexpr uint8_t PIVOT_SPEED = 80;

 public:
  CirclingRoutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : SumoSubroutine(baseSetup, sumoSetup) {}

  virtual ~CirclingRoutine() = default;

  // life-cycle
  void start() override {
    SumoSubroutine::reset();
    stage_ = 0;
    stage_start_ms_ = millis();

    // Stage 0: Immediate reaction: start backing up
    m_sumoSetup.motor1.forward(220);
    m_sumoSetup.motor2.forward(255);
    setLed(255, 0, 0);  // Red: Reversing
  }

  void execute() override {
    // --- State Machine ---
    switch (stage_) {
      case 0: {  // Reversing
        // Wait for the reverse duration to complete
        if (millis() - stage_start_ms_ >= CURVE_DURATION_MS) {
          stage_ = 1;
          stage_start_ms_ = millis();  // Reset timer for pivot stage
          setLed(255, 128, 0);         // Orange: Pivoting
        }
        // Motors are already set from start()
        break;
      }

      case 1: {  // Pivoting
        // ** Reverted to time-based logic as requested **
        if (millis() - stage_start_ms_ >= PIVOT_DURATION_MS) {
          // Time is up, transition to stop stage
          stage_ = 2;
          // Let case 2 handle the motor stop and LED change
        } else {
          // Time is not up, keep pivoting
          m_sumoSetup.motor1.backward(PIVOT_SPEED);
          m_sumoSetup.motor2.forward(PIVOT_SPEED);
        }
        break;
      }

      case 2: {  // Stop and Finish
        m_sumoSetup.motor1.coast();
        m_sumoSetup.motor2.coast();
        m_isFinished = true;
        setLed(0, 255, 0);  // Green: Finished/Safe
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
};

}  // namespace Classes

#endif  // CirclingRoutine_H