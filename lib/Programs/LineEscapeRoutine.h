#ifndef LINEESCAPEROUTINE_H
#define LINEESCAPEROUTINE_H

#include <Arduino.h>

#include "SumoSubroutine.h"

namespace Classes {

/**
 * @class LineEscapeRoutine
 * @brief Emergency routine that backs off from the white line and pivots back
 *        in a random direction.
 *
 * Behavior (simple state machine):
 *   0) [RED LED]    Reverse for 150ms
 *   1) [ORANGE LED] Pivot (random direction) for 275ms
 *   2) [GREEN LED]  Stop and finish
 */
class LineEscapeRoutine : public SumoSubroutine {
 private:
  // --- Constants for Behavior ---
  static constexpr unsigned long REVERSE_DURATION_MS = 150;
  static constexpr unsigned long PIVOT_DURATION_MS = 275;
  static constexpr uint8_t REVERSE_SPEED = 100;
  static constexpr uint8_t PIVOT_SPEED = 50;

 public:
  LineEscapeRoutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : SumoSubroutine(baseSetup, sumoSetup) {}

  virtual ~LineEscapeRoutine() = default;

  // life-cycle
  void start() override {
    SumoSubroutine::reset();
    stage_ = 0;
    stage_start_ms_ = millis();

    // Randomly choose pivot direction (0 or 1)
    pivot_right_ = (random(2) == 0);

    // Stage 0: Immediate reaction: start backing up
    m_sumoSetup.motor1.backward(REVERSE_SPEED);
    m_sumoSetup.motor2.backward(REVERSE_SPEED);
    setLed(255, 0, 0); // Red: Reversing
  }

  void execute() override {
    // --- State Machine ---
    switch (stage_) {
      case 0: { // Reversing
        // Wait for the reverse duration to complete
        if (millis() - stage_start_ms_ >= REVERSE_DURATION_MS) {
          stage_ = 1;
          stage_start_ms_ = millis(); // Reset timer for pivot stage
          setLed(255, 128, 0);       // Orange: Pivoting
        }
        // Motors are already set from start()
        break;
      }

      case 1: { // Pivoting
        // ** Reverted to time-based logic as requested **
        if (millis() - stage_start_ms_ >= PIVOT_DURATION_MS) {
          // Time is up, transition to stop stage
          stage_ = 2;
          // Let case 2 handle the motor stop and LED change
        } else {
          // Time is not up, keep pivoting
          if (pivot_right_) {
            // Pivot right
            m_sumoSetup.motor1.forward(PIVOT_SPEED);
            m_sumoSetup.motor2.backward(PIVOT_SPEED);
          } else {
            // Pivot left
            m_sumoSetup.motor1.backward(PIVOT_SPEED);
            m_sumoSetup.motor2.forward(PIVOT_SPEED);
          }
        }
        break;
      }

      case 2: { // Stop and Finish
        m_sumoSetup.motor1.coast();
        m_sumoSetup.motor2.coast();
        m_isFinished = true;
        setLed(0, 255, 0); // Green: Finished/Safe
        break;
      }
    }
  }

  void stop() override {
    // Hard stop
    m_sumoSetup.motor1.coast();
    m_sumoSetup.motor2.coast();
    setLed(0, 0, 0); // Off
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
  bool pivot_right_ = false;
};

}  // namespace Classes

#endif  // LINEESCAPEROUTINE_H