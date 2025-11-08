#ifndef LEDDRIVER_H
#define LEDDRIVER_H

#include <FastLED.h>
#include <BaseDriver.h>
#include <memory>
// #include <string> // No longer needed

namespace Drivers {
  /**
    * @brief Configuration structure for the LEDDriver.
    */
  class LEDSetup : public Classes::BaseSetup {
    public:
    ~LEDSetup() = default;
    LEDSetup() = delete;
    LEDSetup(uint16_t numLeds) : numLeds_(numLeds) {}
    uint16_t const numLeds_;
  };

  /**
    * @brief Data structure for setting a single LED.
    */
  class LEDInfo {
    public:
    ~LEDInfo() = default;
    LEDInfo() = delete;
    LEDInfo(uint16_t index, uint8_t r, uint8_t g, uint8_t b) : index_(index), r_(r), g_(g), b_(b) {} 
    uint8_t r_, g_, b_;
    uint16_t index_;
  };

  /**
    * @brief A FastLED driver wrapper that conforms to the BaseDriver interface.
    */
  class LEDDriver : public Classes::BaseDriver {
    public:
    ~LEDDriver() override = default;
    LEDDriver(const LEDSetup&);
    bool init() override;
    void update() override;
    
    /**
      * @brief Returns a string with info about the driver. (FIXED)
      * @return const char* pointing to an internal info buffer.
      */
    const char* getInfo() override;
    
    /**
      * @brief Sets the color of a specific LED in the buffer.
      * @note Call update() to push changes to the strip.
      * @param info LEDInfo object containing index and RGB values.
      */
    void setLed(LEDInfo info);

    void setAll(LEDInfo info);

    private:
    const LEDSetup setup_; // Stores the configuration
    std::unique_ptr<CRGB[]> leds_; // Smart pointer to manage the LED array

    /// @brief Buffer for getInfo() string (FIXED)
    char infoBuf_[64]; 
  };
};

#endif // LEDDRIVER_H