/**
 * @file LineSensor.h
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Manager to read 3 analog line sensors from a Mux.
 */

#ifndef LINE_SENSOR_H
#define LINE_SENSOR_H

#include <BaseDriver.h>
#include "InputMux.h" // Requires the InputMuxManager
#include <array>

namespace Managers {

/**
 * @brief Defines the 3 sensor positions for clarity.
 * The int value maps to the array index.
 */
enum class LineSensor {
  LEFT_TOP = 0,
  RIGHT_TOP = 1,
  BACK = 2
};

/**
 * @brief Configuration for the LineSensor Manager.
 */
class LineSensorSetup : public Classes::BaseSetup {
 public:
  ~LineSensorSetup() = default;
  LineSensorSetup() = delete;
  LineSensorSetup(const char* _id, InputMuxManager& inputMux,
                  uint8_t channelLeftTop, uint8_t channelRightTop,
                  uint8_t channelBack)
      : Classes::BaseSetup(_id),
        inputMux_(inputMux),
        // Store channels in an array indexed by the LineSensor enum
        channels_{channelLeftTop, channelRightTop, channelBack} {}

  /// @brief A reference to the Mux Manager to read from.
  InputMuxManager& inputMux_;

  /// @brief The 3 channels to read (index 0=LEFT_TOP, 1=RIGHT_TOP, 2=BACK)
  const std::array<uint8_t, 3> channels_;
};

// ====================================================================
// ## Manager Class Definition ##
// ====================================================================

/**
 * @brief Manages 3 analog sensors from an InputMuxManager.
 *
 * Assumes the channels are configured as ANALOG_RAW in the
 * InputMuxManager for no-debounce behavior.
 */
class LineSensorManager : public Classes::BaseDriver {
 public:
  virtual ~LineSensorManager() = default;

  /**
   * @brief Constructor for the LineSensor Manager.
   * @param setup A const reference to a LineSensorSetup object.
   */
  LineSensorManager(const LineSensorSetup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  /**
   * @brief Initializes the manager by reading the first value.
   * @return true on success.
   */
  bool init() override;

  /**
   * @brief Returns a string with info about the manager.
   * @return const char* pointing to an internal info buffer.
   */
  const char* getInfo() override;

  /**
   * @brief Reads the 3 channels from the InputMuxManager
   * and updates the internal value array.
   */
  void update() override;

  // --- Public API for this manager ---

  /**
   * @brief Gets the last read analog value of the specified sensor.
   * @param sensor The sensor to check (LEFT_TOP, RIGHT_TOP, or BACK).
   * @return The analog value (e.g., 0-1023).
   */
  int getValue(LineSensor sensor);

 private:
  /// @brief Reference to the setup object
  const LineSensorSetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];

  /// @brief Stores the current analog value of the 3 sensors
  std::array<int, 3> sensorValues_;
};

};  // namespace Managers
#endif // LINE_SENSOR_H