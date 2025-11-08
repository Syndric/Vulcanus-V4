/**
 * @file VL53L0XManager.cpp
 * @date 11/8/25
 * @author Aldem Pido (Adapted by Gemini)
 * @brief Implementation for the VL53L0X I2C Mux Manager.
 */

#include "VL53L0XManager.h"
#include <stdio.h>  // For snprintf
#include <string.h> // For memset

namespace Managers {

// --- Constructor ---
VL53L0XManager::VL53L0XManager(const VL53L0XManagerSetup& setup)
    : Classes::BaseDriver(setup),
      setup_(setup),
      sensorCount_(setup.channels_.size()) // Get sensor count from setup
{
    memset(infoBuf_, 0, sizeof(infoBuf_));

    // Resize our internal vectors to match the number of sensors
    sensors_.resize(sensorCount_);
    distances_.resize(sensorCount_, 0); // Init all distances to 0
}

// --- BaseDriver Implementation ---

bool VL53L0XManager::init() {
    bool all_ok = true;

    for (size_t i = 0; i < sensorCount_; i++) {
        // 1. Select the I2C channel for this sensor
        if (!setup_.i2cMux_.selectChannel(setup_.channels_[i])) {
            // Failed to talk to mux
            all_ok = false;
            continue; // Skip this sensor
        }

        // 2. Init the sensor (it's now the only one on the bus)
        //    Assumes Wire.begin() was called in main setup.
        if (!sensors_[i].init()) {
            // Sensor did not respond on this channel
            all_ok = false;
            continue; // Skip this sensor
        }

        // --- NEW: SET HIGH-SPEED MODE ---
        // Set the measurement timing budget to 20ms (20000 us).
        // This is the minimum for "High Speed" mode.
        // It's a trade-off: faster speed for slightly less range/accuracy.
        // Perfect for a sumobot.
        sensors_[i].setMeasurementTimingBudget(20000);

        // --- UPDATED: CONFIGURE FAST CONTINUOUS MODE ---
        // Start continuous mode with a 0ms period.
        // This enables "back-to-back" mode, where the sensor
        // starts the next measurement as soon as one finishes.
        sensors_[i].startContinuous(0); // --- WAS 100 ---
    }

    // Deselect all channels when done
    setup_.i2cMux_.deselectAll();

    initSuccess_ = all_ok;
    return initSuccess_;
}

const char* VL53L0XManager::getInfo() {
    // Show ID and number of sensors managed
    snprintf(infoBuf_, sizeof(infoBuf_),
             "VL53L0X Mgr: ID='%s' (%d sensors)",
             setup_.getId(), (int)sensorCount_);
    return infoBuf_;
}

void VL53L0XManager::update() {
    if (!initSuccess()) return;

    // This loop is already very efficient.
    // Each selectChannel() and readRangeContinuous...()
    // is just a quick, non-blocking I2C transaction.
    for (size_t i = 0; i < sensorCount_; i++) {
        // 1. Select the channel
        setup_.i2cMux_.selectChannel(setup_.channels_[i]);

        // 2. Read the distance
        //    This just grabs the *latest* value from the sensor's
        //    internal register, which is being updated
        //    at 50Hz (every 20ms) in the background.
        distances_[i] = sensors_[i].readRangeContinuousMillimeters();
    }

    // Deselect all channels to leave the I2C bus clean
    setup_.i2cMux_.deselectAll();
}

// --- Public API ---

uint16_t VL53L0XManager::getDistance(size_t sensorIndex) {
    if (sensorIndex >= sensorCount_) {
        return 8191; // Invalid index error
    }
    return distances_[sensorIndex];
}

size_t VL53L0XManager::getSensorCount() {
    return sensorCount_;
}

}; // namespace Managers