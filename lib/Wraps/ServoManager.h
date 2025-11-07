/**
 * @file ServoManager.h
 * @date 11/7/25
 * @author Aldem Pido
 * @brief Manager to control one or more servos on ESP32 pins using ESP32Servo.
 * (Hardcoded for standard 1000-2000us servos)
 */

#ifndef SERVO_MANAGER_H
#define SERVO_MANAGER_H

#include <BaseDriver.h>
#include <ESP32Servo.h>
#include <vector>

namespace Managers {

/**
 * @brief Configuration for the ServoManager.
 */
class ServoManagerSetup : public Classes::BaseSetup {
public:
    ~ServoManagerSetup() = default;
    ServoManagerSetup() = delete;

    /**
     * @brief Constructor for the ServoManager setup.
     * @param _id A unique ID string for the manager.
     * @param pins A vector of ESP32 pin numbers, one for each servo.
     */
    ServoManagerSetup(const char* _id,
                      const std::vector<uint8_t>& pins)
        : Classes::BaseSetup(_id),
          servoPins_(pins) {}

    /// @brief Holds the pin configuration for all servos this manager controls.
    const std::vector<uint8_t> servoPins_;
};

// ====================================================================
// ## Manager Class Definition ##
// ====================================================================

/**
 * @brief Manages one or more servos attached to ESP32 pins.
 *
 * This class encapsulates Servo objects from ESP32Servo.h and provides
 * a common interface for controlling them and reading their state.
 * Assumes all servos are standard 9g (1000-2000us pulse width).
 */
class ServoManager : public Classes::BaseDriver {
public:
    virtual ~ServoManager() = default;

    /**
     * @brief Constructor for the ServoManager.
     * @param setup A const reference to a ServoManagerSetup object.
     */
    ServoManager(const ServoManagerSetup& setup);

    // --- Implement BaseClass/BaseDriver virtual functions ---

    /**
     * @brief Initializes the manager by attaching all configured servos.
     * @return true on success.
     */
    bool init() override;

    /**
     * @brief Returns a string with info about the manager and servo states.
     * @return const char* pointing to an internal info buffer.
     */
    const char* getInfo() override;

    /**
     * @brief Update loop function (not required for ESP32Servo).
     */
    void update() override;

    // --- Public API for this manager ---

    /**
     * @brief Writes an angle to a specific servo.
     * @param index The index of the servo (from the setup vector).
     * @param angle The angle to write (typically 0-180).
     */
    void writeAngle(uint8_t index, int angle);

    /**
     * @brief Writes a pulse width in microseconds to a specific servo.
     * @param index The index of the servo.
     * @param us The pulse width in microseconds.
     */
    void writeMicroseconds(uint8_t index, int us);

    /**
     * @brief Gets the last commanded angle for a servo.
     * @param index The index of the servo.
     * @return The last angle written (int).
     */
    int getAngle(uint8_t index) const;

    /**
     * @brief Gets the last commanded pulse width for a servo.
     * @param index The index of the servo.
     * @return The last pulse width written (int).
     */
    int getMicroseconds(uint8_t index) const;

    /**
     * @brief Gets the number of servos managed.
     * @return size_t count of servos.
     */
    size_t getServoCount() const;

private:
    /// @brief Reference to the setup object
    const ServoManagerSetup& setup_;

    /// @brief Buffer for getInfo() string
    char infoBuf_[96];

    /// @brief Vector to hold all the ESP32Servo objects
    std::vector<Servo> servos_;

    /// @brief Stores the current commanded angle of each servo
    std::vector<int> currentAngles_;

    /// @brief Stores the current commanded pulse width of each servo
    std::vector<int> currentUs_;

    /// @brief Hardcoded pulse width min for "normal 9g servo"
    static constexpr int SERVO_MIN_US = 550;
    
    /// @brief Hardcoded pulse width max for "normal 9g servo"
    static constexpr int SERVO_MAX_US = 2400;
};

};  // namespace Managers
#endif // SERVO_MANAGER_H