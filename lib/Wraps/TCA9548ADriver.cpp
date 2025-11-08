/**
 * @file TCA9548A.cpp
 * @date 11/7/25
 * @author Aldem Pido (Adapted by Gemini)
 * @brief Implementation for the TCA9548A I2C Mux Driver.
 */

#include "TCA9548ADriver.h"

#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Drivers {

// --- Constructor ---
TCA9548ADriver::TCA9548ADriver(const TCA9548ASetup& setup)
    : Classes::BaseDriver(setup),  // Call base constructor with setup
      setup_(setup),               // Initialize our local reference
      currentChannel_(255) {       // 255 represents "no channel selected"
  // Clear the info buffer
  memset(infoBuf_, 0, sizeof(infoBuf_));
}

// --- BaseDriver Implementation ---

bool TCA9548ADriver::init() {
  // Attempt to deselect all channels on init to start from a known state.
  // This also implicitly checks if the device is connected.
  initSuccess_ = deselectAll();
  return initSuccess_;
}

const char* TCA9548ADriver::getInfo() {
  // Use snprintf to safely format the string
  snprintf(infoBuf_, sizeof(infoBuf_),
           "TCA9548A Mux Driver: ID='%s', Addr=0x%02X",
           setup_.getId(), setup_.i2cAddress_);
  return infoBuf_;
}

void TCA9548ADriver::update() {
  // This is a passive device. No update needed.
}

// --- Public API ---

bool TCA9548ADriver::selectChannel(uint8_t channel) {
  if (channel > 7) {
    return false;  // Invalid channel
  }

  // Control byte: 1 bit for each channel.
  // 0b00000001 for channel 0, 0b10000000 for channel 7.
  uint8_t controlByte = (1 << channel);
  
  bool success = writeControlRegister(controlByte);
  if (success) {
    currentChannel_ = channel;
  }
  return success;
}

bool TCA9548ADriver::deselectAll() {
  bool success = writeControlRegister(0x00); // Write 0 to disable all
  if (success) {
    currentChannel_ = 255; // 255 = none
  }
  return success;
}

// --- Private Helper ---

bool TCA9548ADriver::writeControlRegister(uint8_t controlByte) {
  // Assumes Wire.begin() was called in main setup()
  Wire.beginTransmission(setup_.i2cAddress_);
  Wire.write(controlByte);
  uint8_t error = Wire.endTransmission();
  
  // endTransmission returns 0 on success
  return (error == 0);
}

};  // namespace Drivers