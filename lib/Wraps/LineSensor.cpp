/**
 * @file LineSensor.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Implementation for the 3-sensor LineSensor Manager.
 */

#include "LineSensor.h"
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Managers {

// --- Constructor ---
LineSensorManager::LineSensorManager(const LineSensorSetup& setup)
    : Classes::BaseDriver(setup), setup_(setup) {
  memset(infoBuf_, 0, sizeof(infoBuf_));
  sensorValues_.fill(0); // Initialize all to 0
}

// --- BaseDriver Implementation ---

bool LineSensorManager::init() {
  // Read the initial state of all 3 sensors
  for (int i = 0; i < 3; i++) {
    sensorValues_[i] =
        setup_.inputMux_.getValue(setup_.channels_[i]);
  }
  initSuccess_ = true;
  return initSuccess_;
}

const char* LineSensorManager::getInfo() {
  snprintf(infoBuf_, sizeof(infoBuf_), "LineSensor Mgr: ID='%s' [LT:%d RT:%d B:%d]",
           setup_.getId(), sensorValues_[0], sensorValues_[1],
           sensorValues_[2]);
  return infoBuf_;
}

void LineSensorManager::update() {
  if (!initSuccess()) return;

  // Read the analog value for all 3 sensors from the InputMuxManager.
  // This relies on InputMuxManager::update() being called first.
  for (int i = 0; i < 3; i++) {
    sensorValues_[i] =
        setup_.inputMux_.getValue(setup_.channels_[i]);
  }
}

// --- Public API ---

int LineSensorManager::getValue(LineSensor sensor) {
  // static_cast converts the enum class to its underlying int (0, 1, or 2)
  return sensorValues_[static_cast<int>(sensor)];
}

};  // namespace Managers