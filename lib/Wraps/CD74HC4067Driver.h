/**
 * @file CD74HC4067Driver.h
 * @date 11/2/25
 * @author Aldem Pido
 * @brief CD74HC4067Driver Analog/Digital In Mux Wrapper.
 */
#ifndef CD74HC4067DRIVER_H
#define CD74HC4067DRIVER_H
#include <Arduino.h>
#include <BaseDriver.h>

#include <array>
namespace Drivers {

// Use public inheritance
class CD74HC4067Setup : public Classes::BaseSetup {
 public:
  ~CD74HC4067Setup() = default;
  CD74HC4067Setup() = delete;
  CD74HC4067Setup(const char* _id, uint8_t sigPin, uint8_t pin0, uint8_t pin1,
                  uint8_t pin2, uint8_t pin3)
      : Classes::BaseSetup(_id),
        sigPin_(sigPin),
        sPins_{pin0, pin1, pin2, pin3} {}

  const uint8_t sigPin_;
  const std::array<uint8_t, 4> sPins_;
};

/**
 * @brief Driver class for the CD74HC4067 16-channel multiplexer.
 * * Implements the BaseDriver interface for initialization and updates,
 * and provides public methods to read analog/digital values from
 * a specific channel.
 */
class CD74HC4067Driver : public Classes::BaseDriver {
 public:
  /// @brief Default deconstructor
  virtual ~CD74HC4067Driver() = default;

  /**
   * @brief Constructor for the Mux driver.
   * @param setup A const reference to a CD74HC4067Setup object.
   */
  CD74HC4067Driver(const CD74HC4067Setup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  /**
   * @brief Initializes the Mux pins (S0-S3 as OUTPUT, SIG as INPUT).
   * @return true on success.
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
   * @brief Reads the analog value from the specified channel.
   * @param channel The channel to read (0-15).
   * @return The analog value (0-1023 for standard Arduino).
   */
  int readAnalog(uint8_t channel);

  /**
   * @brief Reads the digital value from the specified channel.
   * @param channel The channel to read (0-15).
   * @return HIGH (1) or LOW (0).
   */
  int readDigital(uint8_t channel);

 private:
  /**
   * @brief Sets the multiplexer to the specified channel.
   * @param channel The channel to select (0-15).
   */
  void setChannel(uint8_t channel);

  /// @brief Reference to the setup object to access pins
  const CD74HC4067Setup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];
};

};  // namespace Drivers
#endif