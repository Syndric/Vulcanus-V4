#include "LedDriver.h"
// #include <sstream> // No longer needed
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

/**
 * @brief This macro is used by the FastLED.addLeds template.
 * ... (rest of your comment) ...
 */
#define LED_PIN 12

namespace Drivers {

LEDDriver::LEDDriver(const LEDSetup& setup)
    : BaseDriver(setup), setup_(setup), leds_(std::make_unique<CRGB[]>(setup.numLeds_)) {
    // The initializer list handles all setup.
}

bool LEDDriver::init() {
    FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds_.get(), setup_.numLeds_);
    
    // Clear all LEDs and push the "off" state to the strip immediately.
    FastLED.clear(true); 
    return true; // Assume initialization is always successful
}

void LEDDriver::setLed(LEDInfo info) {
    // Safety check to avoid writing out of bounds
    if (info.index_ < setup_.numLeds_) {
        // Set the color in the memory buffer
        leds_[info.index_] = CRGB(info.r_, info.g_, info.b_);
    }
}

void LEDDriver::setAll(LEDInfo info) {
    for(uint16_t i = 0; i < setup_.numLeds_; i++) {
        leds_[i] = CRGB(info.r_, info.g_, info.b_);
    }
}

void LEDDriver::update() {
    FastLED.show();
}

/**
 * @brief Returns a string with info about the driver. (FIXED)
 * @return const char* pointing to an internal info buffer.
 */
const char* LEDDriver::getInfo() {
    // Clear the buffer
    memset(infoBuf_, 0, sizeof(infoBuf_));
    
    // Format the info string into the internal buffer
    // Using %u for uint16_t (numLeds_)
    snprintf(infoBuf_, sizeof(infoBuf_),
             "LEDDriver: %u LEDs on Pin %d (Macro)",
             setup_.numLeds_, LED_PIN);
    
    // Return a pointer to our persistent internal buffer
    return infoBuf_;
}

} // namespace Drivers