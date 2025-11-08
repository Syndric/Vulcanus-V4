#ifndef MAINMENU_H
#define MAINMENU_H

#include <Arduino.h>

#include <functional>

#include "SumoSubroutine.h"

namespace Classes {

/**
 * @class MainMenu
 * @brief Main Menu for program selection.
 */
class MainMenu : public SumoSubroutine {
 public:
  MainMenu(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : SumoSubroutine(baseSetup, sumoSetup) {}

  virtual ~MainMenu() = default;

  void start() override { SumoSubroutine::reset(); m_sumoSetup.servos.writeAngle(0,0);}

  void execute() override {
    uint8_t selector = m_sumoSetup.dipSwitch.getValue();
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;
    for (int i = 0; i < 4; i++) {
      if ((selector >> i) & 0x01) {
        m_sumoSetup.leds.setLed(Drivers::LEDInfo(i, r, g, b));
      } else {
        m_sumoSetup.leds.setLed(Drivers::LEDInfo(i, 0, 0, 0));
      }
    }
    if (m_sumoSetup.button.wasPressed()) {
      if (callback_) {
        setLed(0, 255, 0);
        delay(250);
        callback_(selector);
      }
      m_isFinished = true;
      stop();
    }
  }

  void stop() override {}

  void setCallback(std::function<void(uint8_t)> callback) {
    callback_ = callback;
  }

 private:
  void setLed(uint8_t r, uint8_t g, uint8_t b) {
    // quick color on all 4 LEDs for state feedback
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(0, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(1, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(2, r, g, b));
    m_sumoSetup.leds.setLed(Drivers::LEDInfo(3, r, g, b));
  }

  std::function<void(uint8_t)> callback_;
};

}  // namespace Classes

#endif  // YUMMYPUSHROUTINE_H
