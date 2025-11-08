/**
 * @file TCA9548ADriver.h
 * @date 11/7/25
 * @author Aldem Pido (Adapted by Gemini)
 * @brief TCA9548A I2C Mux Wrapper.
 */
#ifndef TCA9548ADRIVER_H
#define TCA9548ADRIVER_H

#include <Arduino.h>
#include <BaseDriver.h>
#include <Wire.h> // Include the I2C library

namespace Drivers {

// Use public inheritance
class TCA9548ASetup : public Classes::BaseSetup {
 public:
  ~TCA9548ASetup() = default;
  TCA9548ASetup() = delete;
  TCA9548ASetup(const char* _id, uint8_t i2cAddress = 0x70)
      : Classes::BaseSetup(_id),
        i2cAddress_(i2cAddress) {}

  /**
   * @brief The 7-bit I2C address of the multiplexer.
   * Default is 0x70, adjustable (0x70-0x77) via A0-A2 pins.
   */
  const uint8_t i2cAddress_;
  
  // You could add a TwoWire* reference here if using multiple I2C buses
  // e.g., TwoWire& wireBus_ = Wire;
};

/**
 * @brief Driver class for the TCA9548A 8-channel I2C multiplexer.
 * * Implements the BaseDriver interface for initialization and updates,
 * and provides public methods to select or deselect I2C channels.
 */
class TCA9548ADriver : public Classes::BaseDriver {
 public:
  /// @brief Default deconstructor
  virtual ~TCA9548ADriver() = default;

  /**
   * @brief Constructor for the I2C Mux driver.
   * @param setup A const reference to a TCA9548ASetup object.
   */
  TCA9548ADriver(const TCA9548ASetup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  /**
   * @brief Initializes the Mux by deselecting all channels.
   * * Note: This assumes Wire.begin() has been called externally.
   * @return true on success (I2C communication successful).
   */
  bool init() override;

  /**
   * @brief Returns a string with info about the driver.
   * @return const char* pointing to an internal info buffer.
   */
  const char* getInfo() override;

  /**
   * @brief Update function required by BaseDriver.
   * (Passive device, so this is empty).
   */
  void update() override;

  // --- Public API for this driver ---

  /**
   * @brief Selects a single I2C channel (0-7).
   * This disconnects all other channels.
   * @param channel The channel to select (0-7).
   * @return true if I2C write was successful, false otherwise.
   */
  bool selectChannel(uint8_t channel);

  /**
   * @brief Deselects all I2C channels.
   * @return true if I2C write was successful, false otherwise.
   */
  bool deselectAll();

 private:
  /**
   * @brief Writes a new value to the Mux's control register.
   * @param controlByte The 8-bit value to write.
   * @return true if I2C write was successful, false otherwise.
   */
  bool writeControlRegister(uint8_t controlByte);

  /// @brief Reference to the setup object to access pins
  const TCA9548ASetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[72];
  
  /// @brief Tracks the last successfully selected channel (255 = none)
  uint8_t currentChannel_;
};

};  // namespace Drivers
#endif