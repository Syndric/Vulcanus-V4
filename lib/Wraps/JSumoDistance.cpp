/**
 * @file JsumoDistance.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Implementation for the 3-sensor JsumoDistance Manager.
 */

#include "JSumoDistance.h"
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Managers {

// --- Constructor ---
JsumoDistanceManager::JsumoDistanceManager(const JsumoDistanceSetup& setup)
    : Classes::BaseDriver(setup), setup_(setup) {
  memset(infoBuf_, 0, sizeof(infoBuf_));
  sensorStates_.fill(false); // Initialize all to false
}

// --- BaseDriver Implementation ---

bool JsumoDistanceManager::init() {
  // Read the initial state of all 3 sensors
  sensorStates_[0] =
      setup_.inputMux_.isPressed(setup_.channels_[0]); // LEFT
  sensorStates_[1] =
      setup_.inputMux_.isPressed(setup_.channels_[1]); // MIDDLE
  sensorStates_[2] =
      setup_.inputMux_.isPressed(setup_.channels_[2]); // RIGHT

  initSuccess_ = true;
  return initSuccess_;
}

const char* JsumoDistanceManager::getInfo() {
  snprintf(infoBuf_, sizeof(infoBuf_), "JsumoDist Mgr: ID='%s' [L:%d M:%d R:%d]",
           setup_.getId(), sensorStates_[0], sensorStates_[1],
           sensorStates_[2]);
  return infoBuf_;
}

void JsumoDistanceManager::update() {
  if (!initSuccess()) return;

  // Read the state for all 3 sensors from the InputMuxManager.
  // This relies on InputMuxManager::update() being called first.
  // We use the array indices that match the JsumoSensor enum values.
  sensorStates_[0] =
      setup_.inputMux_.isPressed(setup_.channels_[0]); // LEFT
  sensorStates_[1] =
      setup_.inputMux_.isPressed(setup_.channels_[1]); // MIDDLE
  sensorStates_[2] =
      setup_.inputMux_.isPressed(setup_.channels_[2]); // RIGHT
}

// --- Public API ---

bool JsumoDistanceManager::isDetecting(JsumoSensor sensor) {
  // static_cast converts the enum class to its underlying int (0, 1, or 2)
  return sensorStates_[static_cast<int>(sensor)];
}

};  // namespace Managers