/**
 * @file JsumoDistance.h
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Manager to read 3 digital line/distance sensors from a Mux.
 */

#ifndef JSUMO_DISTANCE_H
#define JSUMO_DISTANCE_H

#include <BaseDriver.h>
#include "InputMux.h" // Requires the InputMuxManager
#include <array>

namespace Managers {

/**
 * @brief Defines the 3 sensor positions for clarity.
 * The int value maps to the array index.
 */
enum class JsumoSensor {
  LEFT = 0,
  MIDDLE = 1,
  RIGHT = 2
};

/**
 * @brief Configuration for the JsumoDistance Manager.
 */
class JsumoDistanceSetup : public Classes::BaseSetup {
 public:
  ~JsumoDistanceSetup() = default;
  JsumoDistanceSetup() = delete;
  JsumoDistanceSetup(const char* _id, InputMuxManager& inputMux,
                     uint8_t channelLeft, uint8_t channelMiddle,
                     uint8_t channelRight)
      : Classes::BaseSetup(_id),
        inputMux_(inputMux),
        // Store channels in an array indexed by the JsumoSensor enum
        channels_{channelLeft, channelMiddle, channelRight} {}

  /// @brief A reference to the Mux Manager to read from.
  InputMuxManager& inputMux_;

  /// @brief The 3 channels to read (index 0=LEFT, 1=MIDDLE, 2=RIGHT)
  const std::array<uint8_t, 3> channels_;
};

// ====================================================================
// ## Manager Class Definition ##
// ====================================================================

/**
 * @brief Manages 3 digital sensors from an InputMuxManager.
 *
 * Assumes the channels are configured as DIGITAL_RAW in the
 * InputMuxManager for no-debounce behavior.
 */
class JsumoDistanceManager : public Classes::BaseDriver {
 public:
  virtual ~JsumoDistanceManager() = default;

  /**
   * @brief Constructor for the JsumoDistance Manager.
   * @param setup A const reference to a JsumoDistanceSetup object.
   */
  JsumoDistanceManager(const JsumoDistanceSetup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  /**
   * @brief Initializes the manager by reading the first state.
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
   * and updates the internal state.
   */
  void update() override;

  // --- Public API for this manager ---

  /**
   * @brief Gets the state of the specified sensor.
   * @param sensor The sensor to check (LEFT, MIDDLE, or RIGHT).
   * @return true if the sensor is HIGH, false if LOW.
   */
  bool isDetecting(JsumoSensor sensor);

 private:
  /// @brief Reference to the setup object
  const JsumoDistanceSetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];

  /// @brief Stores the current state of the 3 sensors
  std::array<bool, 3> sensorStates_;
};

};  // namespace Managers
#endif // JSUMO_DISTANCE_H