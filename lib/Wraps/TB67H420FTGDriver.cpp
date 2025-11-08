/**
 * @file TB67H420FTGDriver.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Implementation for the TB67H420FTG Motor Driver.
 */

#include "TB67H420FTGDriver.h"
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Drivers {

// --- Constructor ---
TB67H420FTGDriver::TB67H420FTGDriver(const TB67H420FTGSetup& setup)
    : Classes::BaseDriver(setup),  // Call base constructor
      setup_(setup) {              // Initialize our local reference
  memset(infoBuf_, 0, sizeof(infoBuf_));
}

// --- BaseDriver Implementation ---

bool TB67H420FTGDriver::init() {
  // Set all pins as output
  pinMode(setup_.pinPWMA_, OUTPUT);
  pinMode(setup_.pinINA1_, OUTPUT);
  pinMode(setup_.pinINA2_, OUTPUT);

  // Start in a safe (coast) state
  coast();

  initSuccess_ = true;  // Set the flag from BaseClass
  return initSuccess_;
}

const char* TB67H420FTGDriver::getInfo() {
  snprintf(infoBuf_, sizeof(infoBuf_), "TB67H420FTG Driver: ID='%s'",
           setup_.getId());
  return infoBuf_;
}

void TB67H420FTGDriver::update() {
  // This driver is controlled by direct public method calls
  // (e.g., forward(), brake()). No periodic update logic is needed.
}

// --- Public API ---

void TB67H420FTGDriver::forward(uint8_t speed) {
  // INA1 high, INA2 low
  digitalWrite(setup_.pinINA1_, HIGH);
  digitalWrite(setup_.pinINA2_, LOW);
  // Set speed
  analogWrite(setup_.pinPWMA_, speed);
}

void TB67H420FTGDriver::backward(uint8_t speed) {
  // INA1 low, INA2 high
  digitalWrite(setup_.pinINA1_, LOW);
  digitalWrite(setup_.pinINA2_, HIGH);
  // Set speed
  analogWrite(setup_.pinPWMA_, speed);
}

void TB67H420FTGDriver::brake() {
  // INA1 high, INA2 high
  digitalWrite(setup_.pinINA1_, HIGH);
  digitalWrite(setup_.pinINA2_, HIGH);
  // Set PWM to 0 for consistency
  analogWrite(setup_.pinPWMA_, 0);
}

void TB67H420FTGDriver::coast() {
  // INA1 low, INA2 low
  digitalWrite(setup_.pinINA1_, LOW);
  digitalWrite(setup_.pinINA2_, LOW);
  // Set PWM to 0 for consistency
  analogWrite(setup_.pinPWMA_, 0);
}

};  // namespace Drivers