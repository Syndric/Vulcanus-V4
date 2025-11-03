/**
 * @file main.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Main test file for all robot drivers and managers.
 */

#include <Arduino.h>
#include <Wire.h>          // For I2C (MPU6050)
#include <ESP32Servo.h>    // For Servos

// --- Include all driver and manager headers ---
#include "CD74HC4067Driver.h"
#include "InputMux.h"
#include "DipSwitch4Bit.h"
#include "JsumoDistance.h"
#include "LineSensor.h"
#include "MPU6050Driver.h"
#include "TB67H420FTGDriver.h"
#include "LEDDriver.h"

// --- Use the namespaces for cleaner code ---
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
#define MUX_SIG_PIN 32 // This pin must be an INPUT and an ADC-capable pin

#define SERVO_1_PIN 13
#define SERVO_2_PIN 14
#define SERVO_3_PIN 33

// --- 1b. Mux Channel Assignments from User ---
#define MUX_CH_0_SWITCH_1 0
#define MUX_CH_1_SWITCH_2 1
#define MUX_CH_2_SWITCH_3 2
#define MUX_CH_3_SWITCH_4 3
#define MUX_CH_4_LINE_1 4   // Analog
#define MUX_CH_5_LINE_2 5   // Analog
#define MUX_CH_6_DIST_1 6   // Digital
#define MUX_CH_7_DIST_2 7   // Digital
#define MUX_CH_8_DIST_4 8   // Digital
#define MUX_CH_9_DIST_3 9   // Digital
#define MUX_CH_10_DIST_5 10 // Digital
#define MUX_CH_11_LINE_3 11 // Analog
#define MUX_CH_12_LINE_4 12 // Analog
#define MUX_CH_13_BUTTON 13 // Digital
#define MUX_CH_14_UNUSED 14
#define MUX_CH_15_UNUSED 15

// --- 1c. Motor & LED Pins (Corrected per user) ---
// Motor 1: INA1 D15, INA2 D5, PWMA D2
#define MOTOR1_INA1_PIN 15
#define MOTOR1_INA2_PIN 5
#define MOTOR1_PWM_PIN  2

// Motor 2: INA1 D18, INA2 D19, PWMA D4
#define MOTOR2_INA1_PIN 18
#define MOTOR2_INA2_PIN 19
#define MOTOR2_PWM_PIN  4

// (Pin is hardcoded in LEDDriver.cpp per user)
#define NUM_LEDS 10     // Total number of LEDs in the strip


// ====================================================================
// ## 2. Create Setup Objects ##
// ====================================================================

// --- Mux Stack ---
// 2.1. Low-Level Mux Driver
CD74HC4067Setup muxSetup("mux", MUX_SIG_PIN, MUX_S0_PIN, MUX_S1_PIN, MUX_S2_PIN, MUX_S3_PIN);

// 2.2. Input Mux Manager (needs channel configuration)
std::array<ChannelMode, 16> channelModes = {
    ChannelMode::DIGITAL_DEBOUNCED, // CH 0: SWITCH 1
    ChannelMode::DIGITAL_DEBOUNCED, // CH 1: SWITCH 2
    ChannelMode::DIGITAL_DEBOUNCED, // CH 2: SWITCH 3
    ChannelMode::DIGITAL_DEBOUNCED, // CH 3: SWITCH 4
    ChannelMode::ANALOG_RAW,        // CH 4: LINE 1
    ChannelMode::ANALOG_RAW,        // CH 5: LINE 2
    ChannelMode::DIGITAL_RAW,       // CH 6: DIST 1
    ChannelMode::DIGITAL_RAW,       // CH 7: DIST 2
    ChannelMode::UNUSED,       // CH 8: DIST 4
    ChannelMode::DIGITAL_RAW,       // CH 9: DIST 3
    ChannelMode::UNUSED,       // CH 10: DIST 5
    ChannelMode::ANALOG_RAW,        // CH 11: LINE 3
    ChannelMode::UNUSED,            // CH 12: LINE 4 (Unused by LineSensorManager)
    ChannelMode::DIGITAL_DEBOUNCED, // CH 13: BUTTON
    ChannelMode::UNUSED,            // CH 14: UNUSED
    ChannelMode::UNUSED             // CH 15: UNUSED
};
// Forward declare muxDriver for the setup object
extern Drivers::CD74HC4067Driver muxDriver; 
InputMuxSetup inputMuxSetup("inputMux", muxDriver, channelModes);

// 2.3. DIP Switch Manager (uses channels 0-3)
// Forward declare inputMux for the setup object
extern Managers::InputMuxManager inputMux; 
DipSwitch4BitSetup dipSwitchSetup("dipSwitch", inputMux, 
    MUX_CH_0_SWITCH_1, MUX_CH_1_SWITCH_2, MUX_CH_2_SWITCH_3, MUX_CH_3_SWITCH_4);

// 2.4. Jsumo Distance Manager (uses 3 of the 5 dist channels)
JsumoDistanceSetup distSetup("distSensors", inputMux,
    MUX_CH_6_DIST_1, // Mapped to JsumoSensor::LEFT
    MUX_CH_7_DIST_2, // Mapped to JsumoSensor::MIDDLE
    MUX_CH_9_DIST_3  // Mapped to JsumoSensor::RIGHT
);

// 2.5. Line Sensor Manager (uses 3 line channels)
LineSensorSetup lineSetup("lineSensors", inputMux,
    MUX_CH_4_LINE_1,  // Mapped to LineSensor::LEFT_TOP
    MUX_CH_5_LINE_2,  // Mapped to LineSensor::RIGHT_TOP
    MUX_CH_11_LINE_3  // Mapped to LineSensor::BACK
);

// --- Standalone Drivers ---
// 2.6. Motor Drivers (Corrected pins)
// Constructor: (id, PWMA, INA1, INA2)
TB67H420FTGSetup motor1Setup("motor1", MOTOR1_PWM_PIN, MOTOR1_INA1_PIN, MOTOR1_INA2_PIN);
TB67H420FTGSetup motor2Setup("motor2", MOTOR2_PWM_PIN, MOTOR2_INA1_PIN, MOTOR2_INA2_PIN);


// 2.7. IMU Driver (using default 0x68 address and Wire)
MPU6050Setup imuSetup("imu", &Wire);

// 2.8. LED Driver
LEDSetup ledSetup(NUM_LEDS);

// ====================================================================
// ## 3. Instantiate All Driver and Manager Objects ##
// ====================================================================

// --- Mux Stack ---
CD74HC4067Driver muxDriver(muxSetup);
InputMuxManager inputMux(inputMuxSetup);
DipSwitch4BitManager dipSwitch(dipSwitchSetup);
JsumoDistanceManager distSensors(distSetup);
LineSensorManager lineSensors(lineSetup);

// --- Standalone Drivers ---
TB67H420FTGDriver motor1(motor1Setup);
TB67H420FTGDriver motor2(motor2Setup);
MPU6050Driver imu(imuSetup);
LEDDriver leds(ledSetup);

// --- Non-Driver Objects (Servos) ---
Servo servo1;
Servo servo2;
Servo servo3;


// Informer (for periodic printing)
unsigned long lastPrintTime = 0;
const long PRINT_INTERVAL_MS = 100;


// ====================================================================
// ## 4. Arduino setup() Function ##
// ====================================================================

void setup() {
    Serial.begin(115200);
    while (!Serial) { delay(10); } // Wait for Serial Monitor
    Serial.println("\n--- Initializing All Drivers ---");

    // Start I2C
    Wire.begin();

    // Init Mux Stack (order matters: low-level first)
    muxDriver.init();
    Serial.println(muxDriver.getInfo());

    inputMux.init();
    Serial.println(inputMux.getInfo());

    dipSwitch.init();
    Serial.println(dipSwitch.getInfo());

    distSensors.init();
    Serial.println(distSensors.getInfo());
    
    lineSensors.init();
    Serial.println(lineSensors.getInfo());

    // Init Standalone Drivers
    motor1.init();
    Serial.println(motor1.getInfo());
    motor2.init();
    Serial.println(motor2.getInfo());
    
    imu.init();
    Serial.println(imu.getInfo());

    leds.init();
    Serial.println(leds.getInfo()); // This now works!

    // Init Servos
    servo1.attach(SERVO_1_PIN);
    servo2.attach(SERVO_2_PIN);
    servo3.attach(SERVO_3_PIN);
    Serial.println("Servos attached.");

    Serial.println("--- Initialization Complete. Starting loop. ---");
    lastPrintTime = millis();
}


// ====================================================================
// ## 5. Arduino loop() Function ##
// ====================================================================

void loop() {
    // --- 1. Call Update on All Active Drivers ---
    // (Passive drivers like motors and muxDriver have empty updates)
    imu.update();           // Reads new data from IMU
    inputMux.update();      // Reads all 16 channels, handles debounce/edge-detect
    leds.update();          // Pushes buffered LED data to the strip

    // These managers read from InputMux's state, so call update() after it
    dipSwitch.update();
    distSensors.update();
    lineSensors.update();


    // --- 2. Test Actuators (Continuous) ---
    
    // Make motors sweep back and forth
    // Creates a sine wave between 0.0 and 1.0
    float speedFraction = (sin(millis() / 2000.0) + 1.0) / 2.0; 
    
    if (speedFraction > 0.5) {
        // Map (0.5 -> 1.0) to (0 -> 255)
        uint8_t fwdSpeed = (speedFraction - 0.5) * 2 * 255;
        motor1.forward(fwdSpeed);
        motor2.backward(fwdSpeed); // Run motor 2 in reverse for a spin test
    } else {
        // Map (0.0 -> 0.5) to (255 -> 0)
        uint8_t revSpeed = (0.5 - speedFraction) * 2 * 255;
        motor1.backward(revSpeed);
        motor2.forward(revSpeed); // Run motor 2 in reverse for a spin test
    }
    
    // Make servos sweep
    int servoPos = (int)(speedFraction * 180);
    servo1.write(servoPos);
    servo2.write(180 - servoPos);
    servo3.write(90); // Keep one static for testing

    // Make a simple LED Cylon/Scanner effect
    int ledIndex = (millis() / 100) % NUM_LEDS;
    // Turn off the previous LED
    int prevLedIndex = (ledIndex == 0) ? (NUM_LEDS - 1) : (ledIndex - 1);
    LEDInfo ledOff(prevLedIndex, 0, 0, 0);
    leds.setLed(ledOff);
    // Turn on the current LED
    LEDInfo ledOn(ledIndex, 255, 0, 0);
    leds.setLed(ledOn);


    // --- 3. Test Sensors (Periodic) ---
    if (millis() - lastPrintTime >= PRINT_INTERVAL_MS) {
        lastPrintTime = millis();
        
        Serial.println("--- Sensor Readout ---");

        // Test DIP Switch
        Serial.print("DIP Switch Value: ");
        Serial.print(dipSwitch.getValue());
        if (dipSwitch.hasChanged()) {
            Serial.print(" (CHANGED!)");
        }
        Serial.println();

        // Test Mux Button (using InputMux directly)
        if (inputMux.onPress(MUX_CH_13_BUTTON)) {
            Serial.println("EVENT: Button PRESSED");
        }
        if (inputMux.onRelease(MUX_CH_13_BUTTON)) {
            Serial.println("EVENT: Button RELEASED");
        }
        Serial.print("Button State: ");
        Serial.println(inputMux.isPressed(MUX_CH_13_BUTTON) ? "HIGH" : "LOW");

        // Test Line Sensors
        Serial.print("Line Sensors (L, R, B): ");
        Serial.print(lineSensors.getValue(LineSensor::LEFT_TOP));
        Serial.print(", ");
        Serial.print(lineSensors.getValue(LineSensor::RIGHT_TOP));
        Serial.print(", ");
        Serial.println(lineSensors.getValue(LineSensor::BACK));

        // Test Distance Sensors
        Serial.print("Dist Sensors (L, M, R): ");
        Serial.print(distSensors.isDetecting(JsumoSensor::LEFT) ? "1" : "0");
        Serial.print(", ");
        Serial.print(distSensors.isDetecting(JsumoSensor::MIDDLE) ? "1" : "0");
        Serial.print(", ");
        Serial.println(distSensors.isDetecting(JsumoSensor::RIGHT) ? "1" : "0");

        // Test IMU
        Serial.print("IMU Gyro (x, y, z): ");
        Serial.print(imu.getX());
        Serial.print(", ");
        Serial.print(imu.getY());
        Serial.print(", ");
        Serial.println(imu.getZ());
    }
}