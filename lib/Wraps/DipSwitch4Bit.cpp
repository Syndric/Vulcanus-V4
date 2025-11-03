/**
 * @file DipSwitch4Bit.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Implementation for the 4-bit DIP Switch Manager.
 */

#include "DipSwitch4Bit.h"
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Managers {

// --- Constructor ---
DipSwitch4BitManager::DipSwitch4BitManager(const DipSwitch4BitSetup& setup)
    : Classes::BaseDriver(setup),
      setup_(setup),
      currentValue_(0),
      lastValue_(0) {
  memset(infoBuf_, 0, sizeof(infoBuf_));
}

// --- BaseDriver Implementation ---

bool DipSwitch4BitManager::init() {
  // Read the initial value
  currentValue_ = readValue();
  lastValue_ = currentValue_;

  initSuccess_ = true;
  return initSuccess_;
}

const char* DipSwitch4BitManager::getInfo() {
  snprintf(infoBuf_, sizeof(infoBuf_), "DipSwitch4Bit Manager: ID='%s', Value=%d",
           setup_.getId(), currentValue_);
  return infoBuf_;
}

void DipSwitch4BitManager::update() {
  if (!initSuccess()) return;

  // Store the last known value
  lastValue_ = currentValue_;

  // Calculate the new value
  currentValue_ = readValue();
}

// --- Public API ---

uint8_t DipSwitch4BitManager::getValue() const {
  return currentValue_;
}

bool DipSwitch4BitManager::hasChanged() const {
  return currentValue_ != lastValue_;
}

// --- Private Helper ---

uint8_t DipSwitch4BitManager::readValue() {
  // Read the debounced state of each channel from the InputMuxManager
  bool b0 = setup_.inputMux_.isPressed(setup_.channels_[0]);
  bool b1 = setup_.inputMux_.isPressed(setup_.channels_[1]);
  bool b2 = setup_.inputMux_.isPressed(setup_.channels_[2]);
  bool b3 = setup_.inputMux_.isPressed(setup_.channels_[3]);

  // Perform the binary calculation
  // (bit0 * 1) + (bit1 * 2) + (bit2 * 4) + (bit3 * 8)
  
  uint8_t value = 0;
  if (b0) value |= 1;  // bit 0
  if (b1) value |= 2;  // bit 1
  if (b2) value |= 4;  // bit 2
  if (b3) value |= 8;  // bit 3

  return value;
}

};  // namespace Managers