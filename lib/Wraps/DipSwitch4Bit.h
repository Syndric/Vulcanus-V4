/**
 * @file DipSwitch4Bit.h
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Manager to read a 4-bit value (0-15) from a Mux.
 */

#ifndef DIP_SWITCH_4BIT_H
#define DIP_SWITCH_4BIT_H

#include <BaseDriver.h>
#include "InputMux.h" // Requires the InputMuxManager
#include <array>

namespace Managers {

/**
 * @brief Configuration for the 4-bit DIP Switch Manager.
 */
class DipSwitch4BitSetup : public Classes::BaseSetup {
 public:
  ~DipSwitch4BitSetup() = default;
  DipSwitch4BitSetup() = delete;
  DipSwitch4BitSetup(const char* _id, InputMuxManager& inputMux,
                     uint8_t channelBit0, uint8_t channelBit1,
                     uint8_t channelBit2, uint8_t channelBit3)
      : Classes::BaseSetup(_id),
        inputMux_(inputMux),
        channels_{channelBit0, channelBit1, channelBit2, channelBit3} {}

  /// @brief A reference to the Mux Manager to read from.
  InputMuxManager& inputMux_;

  /// @brief The 4 channels to read (index 0=Bit0/LSB, index 3=Bit3/MSB)
  const std::array<uint8_t, 4> channels_;
};

// ====================================================================
// ## Manager Class Definition ##
// ====================================================================

/**
 * @brief Manages a 4-channel DIP switch from an InputMuxManager.
 *
 * Reads the 4 specified channels and combines them into a
 * single 4-bit (0-15) value. Assumes the channels are configured
 * as DIGITAL_RAW or DIGITAL_DEBOUNCED in the InputMuxManager.
 */
class DipSwitch4BitManager : public Classes::BaseDriver {
 public:
  virtual ~DipSwitch4BitManager() = default;

  /**
   * @brief Constructor for the DipSwitch4Bit Manager.
   * @param setup A const reference to a DipSwitch4BitSetup object.
   */
  DipSwitch4BitManager(const DipSwitch4BitSetup& setup);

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
   * @brief Reads the 4 channels from the InputMuxManager
   * and calculates the new 4-bit value.
   */
  void update() override;

  // --- Public API for this manager ---

  /**
   * @brief Gets the last calculated 4-bit value.
   * @return A number between 0 and 15.
   */
  uint8_t getValue() const;

  /**
   * @brief Checks if the value changed during the last update() call.
   * @return true if the value is different from the previous loop.
   */
  bool hasChanged() const;

 private:
  /// @brief Calculates the 4-bit value from the mux.
  uint8_t readValue();

  /// @brief Reference to the setup object
  const DipSwitch4BitSetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];

  /// @brief The value calculated in the current update() loop
  uint8_t currentValue_;
  /// @brief The value from the previous update() loop (for change detection)
  uint8_t lastValue_;
};

};  // namespace Managers
#endif // DIP_SWITCH_4BIT_H