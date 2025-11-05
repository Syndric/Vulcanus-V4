/**
 * @file ButtonManager.h
 * @date 11/4/25
 * @author Aldem Pido
 * @brief Manager to read a single button state from a Mux.
 */

#ifndef BUTTON_MANAGER_H
#define BUTTON_MANAGER_H

#include <BaseDriver.h>
#include "InputMux.h" // Requires the InputMuxManager

namespace Managers {

/**
 * @brief Configuration for the Button Manager.
 */
class ButtonManagerSetup : public Classes::BaseSetup {
 public:
  ~ButtonManagerSetup() = default;
  ButtonManagerSetup() = delete;
  ButtonManagerSetup(const char* _id, InputMuxManager& inputMux,
                     uint8_t channel)
      : Classes::BaseSetup(_id),
        inputMux_(inputMux),
        channel_(channel) {}

  /// @brief A reference to the Mux Manager to read from.
  InputMuxManager& inputMux_;

  /// @brief The single channel to read for the button.
  const uint8_t channel_;
};

// ====================================================================
// ## Manager Class Definition ##
// ====================================================================

/**
 * @brief Manages a single button from an InputMuxManager.
 *
 * Reads the specified channel and provides its state.
 * Assumes the channel is configured as DIGITAL_RAW or 
 * DIGITAL_DEBOUNCED in the InputMuxManager.
 */
class ButtonManager : public Classes::BaseDriver {
 public:
  virtual ~ButtonManager() = default;

  /**
   * @brief Constructor for the Button Manager.
   * @param setup A const reference to a ButtonManagerSetup object.
   */
  ButtonManager(const ButtonManagerSetup& setup);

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
   * @brief Reads the channel from the InputMuxManager
   * and updates the button state.
   */
  void update() override;

  // --- Public API for this manager ---

  /**
   * @brief Gets the current state of the button.
   * @return true if the button is currently pressed, false otherwise.
   */
  bool isPressed() const;

  /**
   * @brief Checks if the state changed during the last update() call.
   * @return true if the state is different from the previous loop.
   */
  bool hasChanged() const;

  /**
   * @brief Checks if the button was just pressed (transitioned from
   * released to pressed).
   * @return true on the single update() frame this transition occurs.
   */
  bool wasPressed() const;

  /**
   * @brief Checks if the button was just released (transitioned from
   * pressed to released).
   * @return true on the single update() frame this transition occurs.
   */
  bool wasReleased() const;

 private:
  /// @brief Calculates the button state from the mux.
  bool readState();

  /// @brief Reference to the setup object
  const ButtonManagerSetup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];

  /// @brief The state calculated in the current update() loop
  bool currentState_;
  /// @brief The state from the previous update() loop (for change detection)
  bool lastState_;
};

};  // namespace Managers
#endif // BUTTON_MANAGER_H