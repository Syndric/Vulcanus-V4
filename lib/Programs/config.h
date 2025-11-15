#ifndef CONFIG_H
#define CONFIG_H
#include <Arduino.h>
#include <Wire.h>

#include <vector>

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

using namespace Classes;
using namespace Drivers;
using namespace Managers;

// ====================================================================
// ## 1. Define Pins and Configuration ##
// ====================================================================

// --- 1a. Pins from User ---
#define MUX_S0_PIN 23
#define MUX_S1_PIN 25
#define MUX_S2_PIN 27
#define MUX_S3_PIN 26
#define MUX_SIG_PIN 32  // This pin must be an INPUT and an ADC-capable pin

#define SERVO_1_PIN 33
#define SERVO_2_PIN 14
#define SERVO_3_PIN 13

// --- 1b. Mux Channel Assignments from User ---
#define MUX_SWITCH_1 0
#define MUX_SWITCH_2 1
#define MUX_SWITCH_3 2
#define MUX_SWITCH_4 3
#define MUX_LINE_1 4   // Analog
#define MUX_LINE_2 5   // Analog
#define MUX_DIST_1 6   // Digital
#define MUX_DIST_2 7   // Digital
#define MUX_DIST_4 8   // Digital
#define MUX_DIST_3 9   // Digital
#define MUX_DIST_5 10  // Digital
#define MUX_LINE_3 11  // Analog
#define MUX_LINE_4 12  // Analog
#define MUX_BUTTON 13  // Digital
#define MUX_CH_14_UNUSED 14
#define MUX_CH_15_UNUSED 15

// --- 1c. Motor & LED Pins (Corrected per user) ---
// Motor 1: INA1 D15, INA2 D5, PWMA D2
#define MOTOR1_INA1_PIN 5
#define MOTOR1_INA2_PIN 15
#define MOTOR1_PWM_PIN 2

// Motor 2: INA1 D18, INA2 D19, PWMA D4
#define MOTOR2_INA1_PIN 18
#define MOTOR2_INA2_PIN 19
#define MOTOR2_PWM_PIN 4

// (Pin is hardcoded in LEDDriver.cpp per user)
#define NUM_LEDS 4  // Total number of LEDs in the strip

// TOFS
#define TOF_LEFT 3
#define TOF_CENTER_LEFT 2
#define TOF_CENTER 4
#define TOF_CENTER_RIGHT 1
#define TOF_RIGHT 0
// ====================================================================
// ## 2. Create Setup Objects ##
// ====================================================================

// --- Mux Stack ---
// 2.1. Low-Level Mux Driver
CD74HC4067Setup muxSetup("mux", MUX_SIG_PIN, MUX_S0_PIN, MUX_S1_PIN, MUX_S2_PIN,
                         MUX_S3_PIN);

// 2.2. Input Mux Manager (needs channel configuration)
std::array<ChannelMode, 16> channelModes = {
    ChannelMode::DIGITAL_DEBOUNCED,  // CH 0: SWITCH 1
    ChannelMode::DIGITAL_DEBOUNCED,  // CH 1: SWITCH 2
    ChannelMode::DIGITAL_DEBOUNCED,  // CH 2: SWITCH 3
    ChannelMode::DIGITAL_DEBOUNCED,  // CH 3: SWITCH 4
    ChannelMode::ANALOG_RAW,         // CH 4: LINE 1
    ChannelMode::ANALOG_RAW,         // CH 5: LINE 2
    ChannelMode::DIGITAL_RAW,        // CH 6: DIST 1
    ChannelMode::DIGITAL_RAW,        // CH 7: DIST 2
    ChannelMode::UNUSED,             // CH 8: DIST 4
    ChannelMode::DIGITAL_RAW,        // CH 9: DIST 3
    ChannelMode::UNUSED,             // CH 10: DIST 5
    ChannelMode::ANALOG_RAW,         // CH 11: LINE 3
    ChannelMode::UNUSED,  // CH 12: LINE 4 (Unused by LineSensorManager)
    ChannelMode::DIGITAL_DEBOUNCED,  // CH 13: BUTTON
    ChannelMode::UNUSED,             // CH 14: UNUSED
    ChannelMode::UNUSED              // CH 15: UNUSED
};
// Forward declare muxDriver for the setup object
extern Drivers::CD74HC4067Driver muxDriver;
InputMuxSetup inputMuxSetup("inputMux", muxDriver, channelModes);

// 2.3. DIP Switch Manager (uses channels 0-3)
// Forward declare inputMux for the setup object
extern Managers::InputMuxManager inputMux;
DipSwitch4BitSetup dipSwitchSetup("dipSwitch", inputMux, MUX_SWITCH_1,
                                  MUX_SWITCH_2, MUX_SWITCH_3, MUX_SWITCH_4);

// 2.3.1 Button Manager
// Forward declare buttonManager for the setup object
extern Managers::ButtonManager singleButton;
ButtonManagerSetup buttonSetup("button", inputMux, MUX_BUTTON);

// 2.4. Jsumo Distance Manager (uses 3 of the 5 dist channels)
JsumoDistanceSetup distSetup("distSensors", inputMux,
                             MUX_DIST_3,  // Mapped to JsumoSensor::LEFT
                             MUX_DIST_2,  // Mapped to JsumoSensor::MIDDLE
                             MUX_DIST_1   // Mapped to JsumoSensor::RIGHT
);

// 2.5. Line Sensor Manager (uses 3 line channels)
LineSensorSetup lineSetup("lineSensors", inputMux,
                          MUX_LINE_3,  // Mapped to LineSensor::LEFT_TOP
                          MUX_LINE_2,  // Mapped to LineSensor::RIGHT_TOP
                          MUX_LINE_1   // Mapped to LineSensor::BACK
);

// --- Standalone Drivers ---
// 2.6. Motor Drivers (Corrected pins)
// Constructor: (id, PWMA, INA1, INA2)
TB67H420FTGSetup motor1Setup("motor1", MOTOR1_PWM_PIN, MOTOR1_INA1_PIN,
                             MOTOR1_INA2_PIN);
TB67H420FTGSetup motor2Setup("motor2", MOTOR2_PWM_PIN, MOTOR2_INA1_PIN,
                             MOTOR2_INA2_PIN);

// 2.7. IMU Driver (using default 0x68 address and Wire)
MPU6050Setup imuSetup("imu", &Wire);

// 2.8. LED Driver
LEDSetup ledSetup(NUM_LEDS);

// 2.9. Servo Manager
// Create a vector of the pins, using the order you want for
// index 0, 1, and 2.
std::vector<uint8_t> servoPins = {SERVO_1_PIN, SERVO_2_PIN, SERVO_3_PIN};
ServoManagerSetup servoSetup("servos", servoPins);

// 2.10 I2C Mux
static const uint8_t I2C_MUX_ADDRESS = 0x70;
extern Drivers::TCA9548ADriver i2cMux;
Drivers::TCA9548ASetup i2cMuxSetup("i2c_mux", I2C_MUX_ADDRESS);

// 2.11 VL53L0X
std::vector<uint8_t> tofSensorChannels = {TOF_LEFT, TOF_CENTER_LEFT, TOF_CENTER, TOF_CENTER_RIGHT, TOF_RIGHT};
Managers::VL53L0XManagerSetup tofManagerSetup(
    "tof_manager",     // ID
    i2cMux,            // Pass the driver object
    tofSensorChannels  // Pass the channels vector (from config.h)
);

#endif