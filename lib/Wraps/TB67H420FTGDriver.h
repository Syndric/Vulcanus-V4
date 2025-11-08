/**
 * @file TB67H420FTG.h
 * @date 11/3/25
 * @author Aldem Pido
 * @brief TB67H420FTG H-Bridge Motor Driver Wrapper.
 */
#ifndef TB67H420FTG_H
#define TB67H420FTG_H
#include <Arduino.h>
#include <BaseDriver.h> // Assumes BaseDriver.h is in the include path

namespace Drivers {

/**
 * @brief Setup class for the TB67H420FTG.
 * Stores the required pins for one motor channel.
 */
class TB67H420FTGSetup : public Classes::BaseSetup {
 public:
  ~TB67H420FTGSetup() = default;
  TB67H420FTGSetup() = delete;
  TB67H420FTGSetup(const char* _id, uint8_t pinPWMA, uint8_t pinINA1,
                    uint8_t pinINA2)
      : Classes::BaseSetup(_id),
        pinPWMA_(pinPWMA),
        pinINA1_(pinINA1),
        pinINA2_(pinINA2) {}

  const uint8_t pinPWMA_;
  const uint8_t pinINA1_;
  const uint8_t pinINA2_;
};

// ====================================================================
// ## Driver Class Definition ##
// ====================================================================

/**
 * @brief Driver class for the TB67H420FTG H-Bridge.
 * * Implements the BaseDriver interface and provides public
 * methods to control a DC motor.
 */
class TB67H420FTGDriver : public Classes::BaseDriver {
 public:
  /// @brief Default deconstructor
  virtual ~TB67H420FTGDriver() = default;

  /**
   * @brief Constructor for the Motor driver.
   * @param setup A const reference to a TB67H420FTGSetup object.
   */
  TB67H420FTGDriver(const TB67H420FTGSetup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  /**
   * @brief Initializes the motor pins as OUTPUT and sets to coast.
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
   * (This driver uses direct methods, so update() is empty).
   */
  void update() override;

  // --- Public API for this driver ---

  /**
   * @brief Drives the motor forward at a given speed.
   * @param speed The PWM duty cycle (0-255).
   */
  void forward(uint8_t speed);

  /**
   * @brief Drives the motor backward at a given speed.
   * @param speed The PWM duty cycle (0-255).
   */
  void backward(uint8_t speed);

  /**
   * @brief Brakes the motor (active stop).
   * INA1 = HIGH, INA2 = HIGH
   */
  void brake();

  /**
   * @brief Coasts the motor (free-wheeling stop).
   * INA1 = LOW, INA2 = LOW
   */
  void coast();

 private:
  /// @brief Reference to the setup object to access pins
  const TB67H420FTGSetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];
};

};  // namespace Drivers
#endif // TB67H420FTG_H