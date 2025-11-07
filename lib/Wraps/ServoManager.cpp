/**
 * @file ServoManager.cpp
 * @date 11/7/25
 * @author Aldem Pido
 * @brief Implementation for the ServoManager.
 */

#include "ServoManager.h"
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Managers {

// --- Constructor ---
ServoManager::ServoManager(const ServoManagerSetup& setup)
    : Classes::BaseDriver(setup),
      setup_(setup) {
    memset(infoBuf_, 0, sizeof(infoBuf_));

    // Resize our internal vectors to match the number of servos
    // specified in the setup config.
    size_t count = setup_.servoPins_.size();
    servos_.resize(count);
    currentAngles_.resize(count, 0); // Default to 0
    currentUs_.resize(count, 0);     // Default to 0
}

// --- BaseDriver Implementation ---

bool ServoManager::init() {
    // Loop through each pin in the setup
    for (size_t i = 0; i < setup_.servoPins_.size(); ++i) {
        const uint8_t pin = setup_.servoPins_[i];

        // Attach the servo using the hardcoded min/max pulse widths
        // for a standard "9g" servo (e.g., SG90).
        servos_[i].attach(pin, SERVO_MIN_US, SERVO_MAX_US);

        // Set a default initial state (e.g., 90 degrees)
        int initialAngle = 90;
        servos_[i].write(initialAngle);

        // Store this initial state
        currentAngles_[i] = initialAngle;
        currentUs_[i] = servos_[i].readMicroseconds();
    }

    initSuccess_ = true;
    return initSuccess_;
}

const char* ServoManager::getInfo() {
    // Create a dynamic info string showing the state of the first few servos
    char* bufPtr = infoBuf_;
    int remaining = sizeof(infoBuf_);
    int written = 0;

    written = snprintf(bufPtr, remaining, "Servo Mgr: ID='%s' [", setup_.getId());
    bufPtr += written;
    remaining -= written;

    // Add state for (up to) the first 3 servos to avoid buffer overflow
    for (size_t i = 0; i < servos_.size() && i < 3; ++i) {
        if (remaining <= 1) break; // Stop if buffer is full
        written = snprintf(bufPtr, remaining, "S%d:%d° ", i, currentAngles_[i]);
        bufPtr += written;
        remaining -= written;
    }
    
    // Add ellipsis if there are more servos not shown
    if (servos_.size() > 3 && remaining > 4) {
        snprintf(bufPtr, remaining, "... ");
    }

    // Find the end of the string and replace the last space with a ']'
    char* end = strrchr(infoBuf_, ' ');
    if (end != nullptr && end > infoBuf_) {
        *end = ']';
    } else if (remaining > 1) {
        // Handle case where no servos were added
        snprintf(bufPtr, remaining, "]");
    }

    return infoBuf_;
}

void ServoManager::update() {
    if (!initSuccess()) return;

    // The ESP32Servo library handles all PWM updates in the background
    // using interrupts or RMT. No continuous polling is required from
    // this manager's update() function.
}

// --- Public API ---

void ServoManager::writeAngle(uint8_t index, int angle) {
    if (!initSuccess() || index >= servos_.size()) return;

    servos_[index].write(angle);
    currentAngles_[index] = angle;
    currentUs_[index] = servos_[index].readMicroseconds();
}

void ServoManager::writeMicroseconds(uint8_t index, int us) {
    if (!initSuccess() || index >= servos_.size()) return;

    servos_[index].writeMicroseconds(us);
    currentAngles_[index] = servos_[index].read();
    currentUs_[index] = us;
}

int ServoManager::getAngle(uint8_t index) const {
    if (!initSuccess() || index >= servos_.size()) return -1;
    return currentAngles_[index];
}

int ServoManager::getMicroseconds(uint8_t index) const {
    if (!initSuccess() || index >= servos_.size()) return -1;
    return currentUs_[index];
}

size_t ServoManager::getServoCount() const {
    return servos_.size();
}

};  // namespace Managers