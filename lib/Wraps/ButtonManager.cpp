/**
 * @file ButtonManager.cpp
 * @date 11/4/25
 * @author Aldem Pido
 * @brief Implementation for the single Button Manager.
 */

#include "ButtonManager.h"
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Managers {

// --- Constructor ---
ButtonManager::ButtonManager(const ButtonManagerSetup& setup)
    : Classes::BaseDriver(setup),
      setup_(setup),
      currentState_(false),
      lastState_(false) {
  memset(infoBuf_, 0, sizeof(infoBuf_));
}

// --- BaseDriver Implementation ---

bool ButtonManager::init() {
  // Read the initial state
  currentState_ = readState();
  lastState_ = currentState_;

  initSuccess_ = true;
  return initSuccess_;
}

const char* ButtonManager::getInfo() {
  snprintf(infoBuf_, sizeof(infoBuf_), "Button Manager: ID='%s', State=%s",
           setup_.getId(), currentState_ ? "PRESSED" : "RELEASED");
  return infoBuf_;
}

void ButtonManager::update() {
  if (!initSuccess()) return;

  // Store the last known state
  lastState_ = currentState_;

  // Calculate the new state
  currentState_ = readState();
}

// --- Public API ---

bool ButtonManager::isPressed() const {
  return currentState_;
}

bool ButtonManager::hasChanged() const {
  return currentState_ != lastState_;
}

bool ButtonManager::wasPressed() const {
  // Was not pressed before, but is pressed now
  return currentState_ && !lastState_;
}

bool ButtonManager::wasReleased() const {
  // Was pressed before, but is not pressed now
  return !currentState_ && lastState_;
}

// --- Private Helper ---

bool ButtonManager::readState() {
  // Read the debounced state of the channel from the InputMuxManager
  return setup_.inputMux_.isPressed(setup_.channel_);
}

};  // namespace Managers