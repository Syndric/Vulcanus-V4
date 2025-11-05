#ifndef EMPTYROUTINE_H
#define EMPTYROUTINE_H

#include <Arduino.h>

#include <functional>

#include "SumoSubroutine.h"

namespace Classes {

/**
 * @class EmptyRoutine
 * @brief A placeholder routine that just waits for a button press to exit.
 *
 * This routine is intended to be a simple state that does nothing
 * until the user presses the button, at which point it calls its
 * callback (e.g., to return to the MainMenu).
 */
class EmptyRoutine : public SumoSubroutine {
 public:
  EmptyRoutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : SumoSubroutine(baseSetup, sumoSetup) {}

  virtual ~EmptyRoutine() = default;

  /**
   * @brief Resets the routine's state when it's started.
   */
  void start() override { SumoSubroutine::reset(); }

  /**
   * @brief Main execution loop for the routine.
   *
   * Sets all LEDs to blue and waits for a button press.
   * When pressed, it calls the callback and finishes.
   */
  void execute() override {
    // Set all LEDs to blue to indicate this "empty" state
    setLed(0, 0, 255);

    if (m_sumoSetup.button.wasPressed()) {
      if (callback_) {
        // Flash green to acknowledge
        setLed(0, 255, 0);
        delay(500);
        // Call the callback (e.g., to go back to the main menu)
        callback_();
      }
      m_isFinished = true;
      stop();
    }
  }

  /**
   * @brief Cleans up when the routine stops (no-op here).
   */
  void stop() override {}

  /**
   * @brief Sets the callback function to be executed when the routine finishes.
   * @param callback The function to call.
   */
  void setCallback(std::function<void(void)> callback) {
    callback_ = callback;
  }

 private:
  /**
   * @brief Helper function to set all 4 LEDs to the same color.
   */
  void setLed(uint8_t r, uint8_t g, uint8_t b) {
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(0, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(1, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(2, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(3, r, g, b));
  }

  /// @brief The callback function to execute on completion.
  std::function<void(void)> callback_;
};

}  // namespace Classes

#endif  // EMPTYROUTINE_H