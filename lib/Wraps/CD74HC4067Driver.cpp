/**
 * @file CD74HC4067.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Implementation for the CD74HC4067 Mux Driver.
 */

#include "CD74HC4067Driver.h"

#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Drivers {

// --- Constructor ---
CD74HC4067Driver::CD74HC4067Driver(const CD74HC4067Setup& setup)
    : Classes::BaseDriver(setup),  // Call base constructor with setup
      setup_(setup) {              // Initialize our local reference
  // Clear the info buffer
  memset(infoBuf_, 0, sizeof(infoBuf_));
}

// --- BaseDriver Implementation ---

bool CD74HC4067Driver::init() {
  // Set S0-S3 pins as output
  for (uint8_t pin : setup_.sPins_) {
    pinMode(pin, OUTPUT);
  }

  // Set SIG pin as input
  pinMode(setup_.sigPin_, INPUT);

  // Set to channel 0 by default
  setChannel(0);

  initSuccess_ = true;  // Set the flag from BaseClass
  return initSuccess_;
}

const char* CD74HC4067Driver::getInfo() {
  // Use snprintf to safely format the string
  snprintf(infoBuf_, sizeof(infoBuf_), "CD74HC4067 Mux Driver: ID='%s'",
           setup_.getId());
  return infoBuf_;
}

void CD74HC4067Driver::update() {
  // This is a passive device.
  // Update() is not required unless we were, for example,
  // polling a specific channel into an internal buffer.
  // For now, do nothing.
}

// --- Public API ---

int CD74HC4067Driver::readAnalog(uint8_t channel) {
  // Set the channel
  setChannel(channel);
  // Read the analog value from the SIG pin
  return analogRead(setup_.sigPin_);
}

int CD74HC4067Driver::readDigital(uint8_t channel) {
  // Set the channel
  setChannel(channel);
  // Read the digital value from the SIG pin
  return digitalRead(setup_.sigPin_);
}

// --- Private Helper ---

void CD74HC4067Driver::setChannel(uint8_t channel) {
  // Use bitRead to check the i-th bit of the channel
  // and write that (0 or 1) to the corresponding S-pin.
  for (int i = 0; i < 4; i++) {
    digitalWrite(setup_.sPins_[i], bitRead(channel, i));
  }
  delayMicroseconds(10);
}

};  // namespace Drivers