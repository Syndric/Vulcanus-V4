#include "StationaryTrackingRoutine.h"

using namespace Drivers;
using namespace Managers;

namespace Classes {

// --- Constructor ---
StationaryTrackingRoutine::StationaryTrackingRoutine(const BaseSetup& baseSetup,
                                                     const SumoSetup& sumoSetup)
    : SumoSubroutine(baseSetup, sumoSetup),  // Pass arguments to parent
      m_startHeading(0.0f)                   // Init private members
{}

// --- Life-Cycle Methods ---

void StationaryTrackingRoutine::start() {
  // Use the 'reset' logic from the parent to set m_isFinished = false
  SumoSubroutine::reset();
  m_startHeading = m_sumoSetup.imu.getZ();
}
void StationaryTrackingRoutine::execute() {
  if (m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::MIDDLE)) {
    m_sumoSetup.motor1.brake();
    m_sumoSetup.motor2.brake();
    m_sumoSetup.leds.setLed(LEDInfo(0, 0, 0, 0));
    m_sumoSetup.leds.setLed(LEDInfo(1, 0, 255, 0));
    m_sumoSetup.leds.setLed(LEDInfo(2, 0, 0, 0));
    return;
  }
  if (m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::LEFT)) {
    m_sumoSetup.motor1.backward(50);
    m_sumoSetup.motor2.forward(50);
    m_sumoSetup.leds.setLed(LEDInfo(0, 255, 0, 0));
    m_sumoSetup.leds.setLed(LEDInfo(1, 0, 0, 0));
    m_sumoSetup.leds.setLed(LEDInfo(2, 0, 0, 0));
    return;
  }
  if (m_sumoSetup.distSensors.isDetecting(Managers::JsumoSensor::RIGHT)) {
    m_sumoSetup.motor1.forward(50);
    m_sumoSetup.motor2.backward(50);
    m_sumoSetup.leds.setLed(LEDInfo(0, 0, 0, 0));
    m_sumoSetup.leds.setLed(LEDInfo(1, 0, 0, 0));
    m_sumoSetup.leds.setLed(LEDInfo(2, 0, 0, 255));
    return;
  }
  m_sumoSetup.motor1.coast();
  m_sumoSetup.motor2.coast();
  m_sumoSetup.leds.setLed(LEDInfo(0, 0, 0, 0));
  m_sumoSetup.leds.setLed(LEDInfo(1, 0, 0, 0));
  m_sumoSetup.leds.setLed(LEDInfo(2, 0, 0, 0));

  /*bool lineDetected =
      m_sumoSetup.lineSensors.getValue(Managers::LineSensor::BACK) ||
      m_sumoSetup.lineSensors.getValue(Managers::LineSensor::LEFT_TOP) ||
      m_sumoSetup.lineSensors.getValue(Managers::LineSensor::RIGHT_TOP);
  if (lineDetected) {
    m_isFinished = true;
  }*/
}

void StationaryTrackingRoutine::stop() {
  m_sumoSetup.motor1.coast();
  m_sumoSetup.motor2.coast();
}

}  // namespace Classes