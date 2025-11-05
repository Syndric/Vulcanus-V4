
#ifndef LINEESCAPEROUTINE_H
#define LINEESCAPEROUTINE_H

#include <Arduino.h>

#include "SumoSubroutine.h"

namespace Classes {

/**
 * @class LineEscapeRoutine
 * @brief Emergency routine that backs off from the white line and pivots back
 * in.
 *
 * Behavior (simple state machine):
 *   0) Reverse for a short duration to get off the line
 *   1) Pivot until line sensors report "safe"
 *   2) Stop and finish
 */
class LineEscapeRoutine : public SumoSubroutine {
 public:
  LineEscapeRoutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : SumoSubroutine(baseSetup, sumoSetup) {}

  virtual ~LineEscapeRoutine() = default;

  // life-cycle
  void start() override {
    SumoSubroutine::reset();
    stage_ = 0;
    stage_start_ms_ = millis();
    // Immediate reaction: start backing up
    m_sumoSetup.motor1.backward(20);
    m_sumoSetup.motor2.backward(20);
  }

  void execute() override {
    // treating getValue(...) as boolean "white detected" as implied by
    // StationaryTrackingRoutine
    /*bool line_white =
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::BACK) > 100 ||
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::LEFT_TOP) > 100 ||
        m_sumoSetup.lineSensors.getValue(Managers::LineSensor::RIGHT_TOP) > 100;*/

    switch (stage_) {
      case 0: {
        // back up for ~750ms
        if (millis() - stage_start_ms_ >= 750) {
          stage_ = 1;
          stage_start_ms_ = millis();
        }
        break;
      }
      case 1: {
        // keep pivoting
        if (millis() - stage_start_ms_ >= 400) {
          stage_ = 2;
          // fallthrough to stage 2 stop on next loop
        } else {
          // keep pivoting
          m_sumoSetup.motor1.forward(10);
          m_sumoSetup.motor2.backward(10);
        }
        break;
      }
      case 2: {
        m_sumoSetup.motor1.coast();
        m_sumoSetup.motor2.coast();
        m_isFinished = true;
        break;
      }
    }
  }

  void stop() override {
    m_sumoSetup.motor1.coast();
    m_sumoSetup.motor2.coast();
  }

 private:
  uint8_t stage_ = 0;
  unsigned long stage_start_ms_ = 0;
};

}  // namespace Classes

#endif  // LINEESCAPEROUTINE_H
