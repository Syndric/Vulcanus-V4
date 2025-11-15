#ifndef SUMOSUBROUTINE_H
#define SUMOSUBROUTINE_H
#include "BaseSubroutine.h"

// --- Include all driver and manager headers ---
#include "ButtonManager.h"
#include "CD74HC4067Driver.h"
#include "DipSwitch4Bit.h"
#include "InputMux.h"
#include "JsumoDistance.h"
#include "LEDDriver.h"
#include "LineSensor.h"
#include "MPU6050Driver.h"
#include "ServoManager.h"
#include "TB67H420FTGDriver.h"
#include "TCA9548ADriver.h"
#include "VL53L0XManager.h"

namespace Classes {
/**
 * @struct SumoSetup
 * @brief A shared object containing references to all core robot managers.
 *
 * This struct is created *once* in your main robot code and passed
 * by reference to every SumoSubroutine.
 */
class SumoSetup {
 public:
  ~SumoSetup() = default;
  SumoSetup() = delete;

  /**
   * @brief Constructor for the SumoSetup dependency injection container.
   * * Since all class members are references, they must be initialized
   * in the member initializer list. This constructor accepts references
   * to all required driver and manager instances.
   */
  SumoSetup(Drivers::CD74HC4067Driver& muxDrive_in,
            Managers::InputMuxManager& inputMux_in,
            Managers::DipSwitch4BitManager& dipSwitch_in,
            Managers::ButtonManager& button_in,
            Managers::JsumoDistanceManager& distSensors_in,
            Managers::LineSensorManager& lineSensors_in,
            Drivers::TB67H420FTGDriver& motor1_in,
            Drivers::TB67H420FTGDriver& motor2_in,
            Drivers::MPU6050Driver& imu_in, Drivers::LEDDriver& leds_in,
            Managers::ServoManager& servo_in,
            Drivers::TCA9548ADriver& i2cmux_in,
            Managers::VL53L0XManager& tof_in)
      : muxDrive(muxDrive_in),
        inputMux(inputMux_in),
        dipSwitch(dipSwitch_in),
        button(button_in),
        distSensors(distSensors_in),
        lineSensors(lineSensors_in),
        motor1(motor1_in),
        motor2(motor2_in),
        imu(imu_in),
        leds(leds_in),
        servos(servo_in),
        i2cmux(i2cmux_in),
        tof(tof_in) {
    // Constructor body is empty, as all initialization
    // is handled in the initializer list above.
  }

  // --- Mux Stack ---
  Drivers::CD74HC4067Driver& muxDrive;
  Managers::InputMuxManager& inputMux;
  Managers::DipSwitch4BitManager& dipSwitch;
  Managers::ButtonManager& button;
  Managers::JsumoDistanceManager& distSensors;
  Managers::LineSensorManager& lineSensors;

  // --- I2C Mux Stack
  Managers::ServoManager& servos;
  Drivers::TCA9548ADriver& i2cmux;
  Managers::VL53L0XManager& tof;

  // --- Standalone Drivers ---
  Drivers::TB67H420FTGDriver& motor1;
  Drivers::TB67H420FTGDriver& motor2;
  Drivers::MPU6050Driver& imu;
  Drivers::LEDDriver& leds;
};

/**
 * @class SumoSubroutine
 * @brief An intermediate abstract class for all sumobot-specific routines.
 *
 * This class inherits from BaseSubroutine and:
 * 1. Stores a reference to the shared SumoSetup object.
 * 2. Provides default implementations for init(), getInfo(), and isFinished().
 * 3. Leaves the core logic (start, execute, stop) as pure virtual.
 */
class SumoSubroutine : public BaseSubroutine {
 public:
  /**
   * @brief Constructor for a Sumo-specific subroutine.
   *
   * @param baseSetup The standard BaseSetup (for the routine's ID)
   * @param sumoSetup A reference to the shared SumoSetup (for hardware access)
   */
  SumoSubroutine(const BaseSetup& baseSetup, const SumoSetup& sumoSetup)
      : BaseSubroutine(baseSetup),  // Call parent constructor
        m_sumoSetup(sumoSetup),     // Store reference to managers
        m_isFinished(false),
        m_lineInterrupt(false) {}

  /// @brief Default deconstructor
  virtual ~SumoSubroutine() = default;

  // --- Default Implementations (from BaseSubroutine) ---

  /**
   * @brief Default init(). Assumes managers are valid.
   * Concrete classes can override this if they have specific init needs.
   */
  virtual bool init() override {
    initSuccess_ = true;  // initSuccess_ is from BaseClass
    return initSuccess_;
  }

  /**
   * @brief Default getInfo(). Returns the ID from BaseClass.
   */
  virtual const char* getInfo() override {
    return setup_.getId();  // setup_ is from BaseClass
  }

  /**
   * @brief Default isFinished(). Returns the state of a protected member.
   * Concrete classes will set m_isFinished = true; when they are done.
   */
  virtual bool isFinished() override { return m_isFinished; }

  virtual bool isInterrupt() override { return m_lineInterrupt; }

  // --- Pure Virtual Functions (must be implemented by concrete classes) ---

  /// @brief Called once when the routine starts.
  virtual void start() = 0;

  /// @brief The main logic loop, called repeatedly.
  virtual void execute() = 0;

  /// @brief Called once to clean up (e.g., stop motors).
  virtual void stop() = 0;

  /**
   * @brief Resets the routine's state so it can run again.
   * A default implementation is provided that just resets the 'finished' flag.
   */
  virtual void reset() override {
    m_isFinished = false;
    m_lineInterrupt = false;
  }

 protected:
  /**
   * @brief A reference to the shared object containing all robot managers.
   * Concrete classes (e.g., AttackRoutine) will use this to
   * access hardware: m_sumoSetup.motors.drive(100);
   */
  const SumoSetup& m_sumoSetup;

  /**
   * @brief Tracks the completion state of this routine.
   * Concrete classes should set this to true in their execute()
   * method when their task is complete.
   */
  bool m_isFinished;

  /**
   * @brief Tracks line interrupt.
   */
  bool m_lineInterrupt;
};
};  // namespace Classes

#endif