#ifndef STATIONARYTRACKINGROUTINE_H
#define STATIONARYTRACKINGROUTINE_H

#include "SumoSubroutine.h"
#include "CD74HC4067Driver.h"
#include "InputMux.h"
#include "DipSwitch4Bit.h"
#include "JsumoDistance.h"
#include "LineSensor.h"
#include "MPU6050Driver.h"
#include "TB67H420FTGDriver.h"
#include "LEDDriver.h"

namespace Classes {

/**
 * @class StationaryTrackingRoutine
 * @brief A concrete routine that turns the robot in place to find an opponent.
 *
 * This routine will:
 * 1. Start turning at a set speed.
 * 2. In its execute() loop, check for an opponent.
 * 3. If an opponent is found, it finishes.
 * 4. If it turns more than 360 degrees, it finishes.
 * 5. When it stops, it stops the motors.
 */
class StationaryTrackingRoutine : public SumoSubroutine {
 public:
  /**
   * @brief Constructor for the routine.
   *
   * @param baseSetup The standard BaseSetup (for the ID "StationaryTrack")
   * @param sumoSetup A reference to the shared SumoSetup (for hardware access)
   */
  StationaryTrackingRoutine(const BaseSetup& baseSetup,
                            const SumoSetup& sumoSetup);

  /// @brief Default deconstructor
  virtual ~StationaryTrackingRoutine() = default;

  // --- Implemented Life-Cycle Methods ---

  /// @brief Called once to start the turn and record the starting angle.
  virtual void start() override;

  /// @brief Called repeatedly to check sensors while turning.
  virtual void execute() override;

  /// @brief Called once to stop the motors.
  virtual void stop() override;

 private:
  // --- Routine-Specific Members ---

  /// @brief The heading (in degrees) when the routine started.
  float m_startHeading;
};

}  // namespace Classes

#endif  // STATIONARYTRACKINGROUTINE_H