/**
 * @file InputMux.h
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Manager for handling mixed analog/digital inputs from a CD74HC4067 Mux.
 */

#ifndef INPUT_MUX_H
#define INPUT_MUX_H

#include <BaseDriver.h>
#include "CD74HC4067Driver.h" // Include the Mux driver
#include <array>
#include <Arduino.h>

namespace Managers {

/**
 * @brief Defines the operating mode for a single channel on the Mux.
 */
enum class ChannelMode {
  UNUSED,             ///< The channel is ignored and not read.
  DIGITAL_RAW,        ///< Digital read, no debounce. Edge detection is instant.
  DIGITAL_DEBOUNCED,  ///< Digital read with time debounce.
  ANALOG_RAW,         ///< Analog read, no debounce.
  ANALOG_DEBOUNCED    ///< Analog read with time and value-threshold debounce.
};

/**
 * @brief Defines the configuration for the InputMuxManager.
 */
class InputMuxSetup : public Classes::BaseSetup {
 public:
  ~InputMuxSetup() = default;
  InputMuxSetup() = delete;
  InputMuxSetup(const char* _id, Drivers::CD74HC4067Driver& muxDriver,
                const std::array<ChannelMode, 16>& channelModes)
      : Classes::BaseSetup(_id),
        muxDriver_(muxDriver),
        channelModes_(channelModes) {}

  /// @brief A reference to the Mux driver we will be reading from.
  Drivers::CD74HC4067Driver& muxDriver_;

  /// @brief Configuration for each of the 16 channels.
  const std::array<ChannelMode, 16> channelModes_;
};

// ====================================================================
// ## Manager Class Definition ##
// ====================================================================

/**
 * @brief Manages 16 mixed analog/digital inputs from a CD74HC4067 Mux.
 *
 * This class inherits from BaseDriver so its update() loop can be
 * called regularly. The update() loop reads each channel according
 * to its configuration and performs debouncing (if enabled) and
 * edge detection (for digital modes).
 */
class InputMuxManager : public Classes::BaseDriver {
 public:
  /// @brief How long (in ms) a state must be stable to be official.
  static constexpr unsigned long DEBOUNCE_DELAY_MS = 50;
  /// @brief How much an analog value must change to be considered "new".
  static constexpr int ANALOG_NOISE_THRESHOLD = 5;

  virtual ~InputMuxManager() = default;

  /**
   * @brief Constructor for the InputMux Manager.
   * @param setup A const reference to an InputMuxSetup object.
   */
  InputMuxManager(const InputMuxSetup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  bool init() override;
  const char* getInfo() override;
  void update() override;

  // --- Public API for this manager ---

  /**
   * @brief Returns the current value of a channel (0-1023 for analog, 0/1 for digital).
   * @param channel The channel to read (0-15).
   * @return The debounced value (if enabled) or raw value.
   */
  int getValue(uint8_t channel);

  /**
   * @brief Helper that returns true if a digital channel's value is HIGH.
   * (Equivalent to getValue(channel) == HIGH).
   * @param channel The channel to check (0-15).
   * @return true if HIGH, false otherwise.
   */
  bool isPressed(uint8_t channel);

  /**
   * @brief Returns true *only* on the single update() cycle
   * when a digital channel just changed from LOW to HIGH.
   * @param channel The channel to check (0-15).
   * @return true if a press-edge was detected, otherwise false.
   */
  bool onPress(uint8_t channel);

  /**
   * @brief Returns true *only* on the single update() cycle
   * when a digital channel just changed from HIGH to LOW.
   * @param channel The channel to check (0-15).
   * @return true if a release-edge was detected, otherwise false.
   */
  bool onRelease(uint8_t channel);

 private:
  /// @brief Reference to the setup object (contains pins and modes)
  const InputMuxSetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];

  // --- State Tracking Arrays (for 16 channels) ---
  std::array<int, 16> currentState_;
  std::array<int, 16> lastState_;
  std::array<int, 16> lastReading_;
  std::array<unsigned long, 16> lastDebounceTime_;
  std::array<bool, 16> onPressFlag_;
  std::array<bool, 16> onReleaseFlag_;
};

};  // namespace Managers
#endif // INPUT_MUX_H