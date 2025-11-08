/**
 * @file VL53L0XManager.h
 * @date 11/7/25
 * @author Aldem Pido (Adapted by Gemini)
 * @brief Manager to read N VL53L0X sensors from a TCA9548A I2C Mux.
 */

#ifndef VL53L0X_MANAGER_H
#define VL53L0X_MANAGER_H

#include <BaseDriver.h>
#include "TCA9548ADriver.h" // Requires the I2C Mux Driver
#include <VL53L0X.h>         // Pololu VL53L0X Library
#include <vector>            // Use std::vector

namespace Managers {

/**
 * @brief Configuration for the VL53L0XManager.
 */
class VL53L0XManagerSetup : public Classes::BaseSetup {
 public:
  ~VL53L0XManagerSetup() = default;
  VL53L0XManagerSetup() = delete;
  VL53L0XManagerSetup(const char* _id,
                        Drivers::TCA9548ADriver& i2cMux,
                        const std::vector<uint8_t>& channels)
      : Classes::BaseSetup(_id),
        i2cMux_(i2cMux),
        channels_(channels) {}

  /// @brief A reference to the I2C Mux Driver to use.
  Drivers::TCA9548ADriver& i2cMux_;

  /// @brief The Mux channels to read (e.g., {0, 1, 7})
  const std::vector<uint8_t> channels_;
};

// ====================================================================
// ## Manager Class Definition ##
// ====================================================================

/**
 * @brief Manages a dynamic number of VL53L0X sensors from a TCA9548ADriver.
 *
 * Assumes all sensors are using the default I2C address (0x29).
 * The manager handles selecting the I2C channel before
 * initializing and reading each sensor.
 */
class VL53L0XManager : public Classes::BaseDriver {
 public:
  virtual ~VL53L0XManager() = default;

  /**
   * @brief Constructor for the VL53L0X Manager.
   * @param setup A const reference to a VL53L0XManagerSetup object.
   */
  VL53L0XManager(const VL53L0XManagerSetup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  /**
   * @brief Initializes the manager by initializing each sensor
   * on its respective I2C channel.
   * @return true if all sensors initialize correctly.
   */
  bool init() override;

  /**
   * @brief Returns a string with info about the manager.
   * @return const char* pointing to an internal info buffer.
   */
  const char* getInfo() override;

  /**
   * @brief Reads the distance from all sensors
   * and updates the internal state.
   */
  void update() override;

  // --- Public API for this manager ---

  /**
   * @brief Gets the last read distance for the specified sensor.
   * @param sensorIndex The index of the sensor (matches channels_ vector).
   * @return Distance in millimeters. 8191 on invalid index.
   * (Returns 8190 or similar on sensor-level timeout).
   */
  uint16_t getDistance(size_t sensorIndex);

  /**
   * @brief Gets the total number of sensors this manager handles.
   * @return The number of sensors.
   */
  size_t getSensorCount();

 private:
  /// @brief Reference to the setup object
  const VL53L0XManagerSetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[72];

  /// @brief Stores the sensor library objects
  std::vector<VL53L0X> sensors_;

  /// @brief Stores the current distance (in mm) for the sensors
  std::vector<uint16_t> distances_;

  /// @brief The number of sensors being managed
  size_t sensorCount_;
};

};  // namespace Managers
#endif  // VL53L0X_MANAGER_H