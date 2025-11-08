/**
 * @file InputMux.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Implementation for the mixed-signal Mux Input Manager.
 */

#include "InputMux.h"
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset
#define MINTHRESH 200

namespace Managers {

// --- Constructor ---
InputMuxManager::InputMuxManager(const InputMuxSetup& setup)
    : Classes::BaseDriver(setup), setup_(setup) {
  memset(infoBuf_, 0, sizeof(infoBuf_));
}

// --- BaseDriver Implementation ---

bool InputMuxManager::init() {
  for (int i = 0; i < 16; i++) {
    ChannelMode mode = setup_.channelModes_[i];
    int initialState = 0;

    // Read the initial state according to the mode
    if (mode == ChannelMode::DIGITAL_RAW ||
        mode == ChannelMode::DIGITAL_DEBOUNCED) {
      initialState = setup_.muxDriver_.readDigital(i);
    } else if (mode == ChannelMode::ANALOG_RAW ||
               mode == ChannelMode::ANALOG_DEBOUNCED) {
      initialState = setup_.muxDriver_.readAnalog(i);
    }

    // Initialize all states to this starting value
    currentState_[i] = initialState;
    lastState_[i] = initialState;
    lastReading_[i] = initialState;
    lastDebounceTime_[i] = 0;
    onPressFlag_[i] = false;
    onReleaseFlag_[i] = false;
  }

  initSuccess_ = true;
  return initSuccess_;
}

const char* InputMuxManager::getInfo() {
  snprintf(infoBuf_, sizeof(infoBuf_), "InputMux Manager: ID='%s'",
           setup_.getId());
  return infoBuf_;
}

void InputMuxManager::update() {
  if (!initSuccess()) return;

  unsigned long currentTime = millis();

  for (int i = 0; i < 16; i++) {
    // 1. Get the mode for this channel
    ChannelMode mode = setup_.channelModes_[i];

    // 2. Clear all edge-detection flags for this channel
    onPressFlag_[i] = false;
    onReleaseFlag_[i] = false;

    // 3. Process the channel based on its mode
    switch (mode) {
      case ChannelMode::UNUSED:
        break; // Do nothing

      case ChannelMode::DIGITAL_RAW: {
        int reading = (setup_.muxDriver_.readAnalog(i) > MINTHRESH) ? HIGH : LOW;
        // Edge detection is instant, based on change from lastState_
        onPressFlag_[i] = (reading == HIGH && lastState_[i] == LOW);
        onReleaseFlag_[i] = (reading == LOW && lastState_[i] == HIGH);
        currentState_[i] = reading;
        break;
      }

      case ChannelMode::DIGITAL_DEBOUNCED: {
        int rawReading = (setup_.muxDriver_.readAnalog(i) > MINTHRESH) ? HIGH : LOW;

        if (rawReading != lastReading_[i]) {
          lastDebounceTime_[i] = currentTime; // Reset timer
        }

        if ((currentTime - lastDebounceTime_[i]) > DEBOUNCE_DELAY_MS) {
          // State is stable, update the official state
          currentState_[i] = rawReading;
        }

        // Edge detection is based on the *debounced* state
        onPressFlag_[i] =
            (currentState_[i] == HIGH && lastState_[i] == LOW);
        onReleaseFlag_[i] =
            (currentState_[i] == LOW && lastState_[i] == HIGH);

        lastReading_[i] = rawReading;
        break;
      }

      case ChannelMode::ANALOG_RAW: {
        currentState_[i] = setup_.muxDriver_.readAnalog(i);
        break;
      }

      case ChannelMode::ANALOG_DEBOUNCED: {
        int rawReading = setup_.muxDriver_.readAnalog(i);

        // Check if change is outside the noise threshold
        if (abs(rawReading - lastReading_[i]) > ANALOG_NOISE_THRESHOLD) {
          lastDebounceTime_[i] = currentTime; // Reset timer
          lastReading_[i] = rawReading; // Update the 'last reading'
        }

        // If stable for long enough, update the official state
        if ((currentTime - lastDebounceTime_[i]) > DEBOUNCE_DELAY_MS) {
          currentState_[i] = lastReading_[i];
        }
        break;
      }
    } // End switch

    // 4. Save the current state as the "last state" for the next loop
    lastState_[i] = currentState_[i];

  } // End for loop
}

// --- Public API Implementation ---

int InputMuxManager::getValue(uint8_t channel) {
  if (channel >= 16) return 0;
  return currentState_[channel];
}

bool InputMuxManager::isPressed(uint8_t channel) {
  if (channel >= 16) return false;
  // This works for digital, and will be false for any analog val > 1
  return currentState_[channel] == HIGH;
}

bool InputMuxManager::onPress(uint8_t channel) {
  if (channel >= 16) return false;
  return onPressFlag_[channel];
}

bool InputMuxManager::onRelease(uint8_t channel) {
  if (channel >= 16) return false;
  return onReleaseFlag_[channel];
}

};  // namespace Managers