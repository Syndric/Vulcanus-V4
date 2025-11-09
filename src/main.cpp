/**
 * @file main.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Main file for sumobot, implementing subroutine-based strategy.
 */

#include <config.h>

// --- Include Strategy & Subroutine Headers ---
// We need these to define the strategy objects
#include <functional>

#include "LineEscapeRoutine.h"
#include "MainMenu.h"
#include "StationaryTrackingRoutine.h"  // Our first concrete routine
#include "SubroutineManager.h"
#include "SumoSubroutine.h"  // The "glue" object
#include "YummyPushRoutine.h"
#include "EmptyRoutine.h"
#include "NormalPushRoutine.h"
#include "CirclingRoutine.h"
#include "PreStartRoutine.h"

// ====================================================================
// ## 3. Instantiate All Driver and Manager Objects ##
// ====================================================================

// --- Mux Stack ---
CD74HC4067Driver muxDriver(muxSetup);
InputMuxManager inputMux(inputMuxSetup);
DipSwitch4BitManager dipSwitch(dipSwitchSetup);
ButtonManager button(buttonSetup);
JsumoDistanceManager distSensors(distSetup);
LineSensorManager lineSensors(lineSetup);

// --- Standalone Drivers ---
TB67H420FTGDriver motor1(motor1Setup);
TB67H420FTGDriver motor2(motor2Setup);
MPU6050Driver imu(imuSetup);
LEDDriver leds(ledSetup);
ServoManager servos(servoSetup);

// --- I2C Mux Stack ---
TCA9548ADriver i2cMux(i2cMuxSetup);
VL53L0XManager tof(tofManagerSetup);

// Informer (for periodic printing)
unsigned long lastPrintTime = 0;
const long PRINT_INTERVAL_MS = 100;

// --- NEW: Driver Update Timers ---
unsigned long lastSensorUpdateTime = 0;
const long SENSOR_UPDATE_INTERVAL_MS = 10;  // 10ms for most sensors

unsigned long lastLedUpdateTime = 0;
const long LED_UPDATE_INTERVAL_MS = 100;    // 100ms for LEDs

// ====================================================================
// ## 3b. Instantiate Strategy Objects ##
// ====================================================================

// --- 1. Create the shared SumoSetup object ---
// This connects all our hardware managers into one object
// that we can pass to every routine.
// **NOTE**: This requires SumoSetup.h to be updated
// (see notes after this file)
SumoSetup sumoSetup(muxDriver, inputMux, dipSwitch, button, distSensors,
                    lineSensors, motor1, motor2, imu, leds, servos, i2cMux, tof);

// --- 2. Create the Subroutine Manager ---
BaseSetup strategyManagerSetup("strategyManager");
SubroutineManager strategyManager(strategyManagerSetup);

// --- 3. Create all concrete routines ---
// We pass the same sumoSetup object to every routine.

BaseSetup trackRoutineSetup("StationaryTrack");
StationaryTrackingRoutine stationaryTrackRoutine(trackRoutineSetup, sumoSetup);

BaseSetup lineSetupBase("LineEscape");
Classes::LineEscapeRoutine lineEscape(lineSetupBase, sumoSetup);

BaseSetup yummySetup("YummyPush");
YummyPushRoutine yummyRoutine(yummySetup, sumoSetup);

BaseSetup normalSetup("NormalPush");
NormalPushRoutine normalRoutine(normalSetup, sumoSetup);

BaseSetup mainMenuSetup("Main Menu");
MainMenu menu(mainMenuSetup, sumoSetup);

BaseSetup postProgramSetup("Post Program");
EmptyRoutine postProgram(postProgramSetup, sumoSetup);

BaseSetup circlingSetup("CirclingRoutine");
CirclingRoutine circlingProgram(circlingSetup, sumoSetup);

BaseSetup prestartSetup("Prestart");
PreStartRoutine prestart(prestartSetup, sumoSetup, false);

BaseSetup prestartLaunchSetup("PrestartLaunch");
PreStartRoutine prestartLaunch(prestartLaunchSetup, sumoSetup, true);

void addFunctions(uint8_t val);

// ====================================================================
// ## 4. Arduino setup() Function ##
// ====================================================================

void setup() {
  Serial.begin(115200);
  /*while (!Serial) {
    delay(10);
  }*/  // Wait for Serial Monitor
  Serial.println("\n--- Initializing All Drivers ---");

  // Start I2C
  Wire.begin();
  Wire.setClock(400000L);

  // Init Mux Stack (order matters: low-level first)
  muxDriver.init();
  Serial.println(muxDriver.getInfo());

  i2cMux.init();
  Serial.println(i2cMux.getInfo());

  inputMux.init();
  Serial.println(inputMux.getInfo());

  dipSwitch.init();
  Serial.println(dipSwitch.getInfo());

  button.init();
  Serial.println(button.getInfo());

  distSensors.init();
  Serial.println(distSensors.getInfo());

  lineSensors.init();
  Serial.println(lineSensors.getInfo());

  // Init Standalone Drivers
  motor1.init();
  Serial.println(motor1.getInfo());
  motor2.init();
  Serial.println(motor2.getInfo());

  leds.init();
  Serial.println(leds.getInfo());
  
  imu.init();
  Serial.println(imu.getInfo());

  tof.init();
  Serial.println(tof.getInfo());

  servos.init();
  Serial.println(servos.getInfo());

  Serial.println("--- Hardware Initialization Complete. ---");

  // --- NEW: Initialize and Configure Strategy ---
  Serial.println("--- Initializing Main Menu ---");

  // 1. Add menu
  strategyManager.add(&menu);

  // 2. Initialize the manager (which inits all its routines)
  menu.setCallback(addFunctions);
  if (strategyManager.init()) {
    Serial.println("SubroutineManager initialized successfully.");
  } else {
    Serial.println("!!! FATAL: SubroutineManager FAILED to init!");
    // Halt with a red light if strategy fails
    while (1) {
      LEDInfo ledOn(0, 255, 0, 0);
      leds.setAll(ledOn);  // Solid red error
      leds.update();
      delay(100);
    }
  }

  Serial.println("--- Starting main loop. ---");
  lastPrintTime = millis();
}

// ====================================================================
// ## 5. Arduino loop() Function ##
// ====================================================================

void loop() {
    // Get the current time once at the start of the loop
    unsigned long currentTime = millis();

    // --- 1. Call Update on All Active Drivers (Timed) ---

    // --- 1a. 10ms Sensor Update Group ---
    if (currentTime - lastSensorUpdateTime >= SENSOR_UPDATE_INTERVAL_MS) {
        lastSensorUpdateTime = currentTime;

        imu.update();       // Reads new data from IMU
        inputMux.update();  // Reads all 16 channels

        // --- ADDED: Update TOF and Servo managers ---
        tof.update();    // Reads all TOF sensors via I2C Mux
        servos.update();  // (For completeness, even if empty)
        
        // These managers read from InputMux's state
        dipSwitch.update();
        button.update();
        distSensors.update();
        lineSensors.update();
    }

    // --- 1b. 100ms LED Update Group ---
    if (currentTime - lastLedUpdateTime >= LED_UPDATE_INTERVAL_MS) {
        lastLedUpdateTime = currentTime;
        leds.update(); // Pushes buffered LED data to the strip
    }


    // --- 2. Run the Strategy ---
    // This ONE line replaces all your old test code.
    strategyManager.run();

    // --- 4. Test Sensors (Periodic) ---
    if (currentTime - lastPrintTime >= PRINT_INTERVAL_MS) {
        lastPrintTime = currentTime;

        Serial.println("--- Sensor Readout ---");

        // NEW: Print which routine is currently active
        Serial.print("Active Routine: ");
        Serial.println(strategyManager.getInfo());

        // Test DIP Switch
        Serial.print("DIP Switch Value: ");
        Serial.print(dipSwitch.getValue());
        if (dipSwitch.hasChanged()) {
            Serial.print(" (CHANGED!)");
        }
        Serial.println();

        // Test Button
        Serial.print("Button: ");
        Serial.println(inputMux.getValue(MUX_BUTTON));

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
        Serial.print("IMU Gyro (z): ");
        Serial.println(imu.getZ());

        // --- ADDED: Test TOF Sensors ---
        Serial.print("TOF Sensors (mm): ");
        for (size_t i = 0; i < tof.getSensorCount(); i++) {
            uint16_t dist = tof.getDistance(i);
            if (dist >= 8190) { // 8190+ is a timeout/error
                Serial.print("T/O");
            } else {
                Serial.print(dist);
            }
            if (i < tof.getSensorCount() - 1) {
                Serial.print(", "); // Add comma between values
            }
        }
        Serial.println(); // Newline at the end

        // --- ADDED: Servo Info ---
        Serial.println(servos.getInfo());
    }
}


void addFunctions(uint8_t val) {
  switch (val) {
    case 0:
      strategyManager.add(&stationaryTrackRoutine);
      break;
    case 1:
      strategyManager.add(&yummyRoutine);
      /*strategyManager.add(&lineEscape);
      strategyManager.setLineProgram(&lineEscape);*/
      break;
    case 2:
      strategyManager.add(&prestart);
      strategyManager.add(&normalRoutine);
      strategyManager.add(&lineEscape);
      strategyManager.setLineProgram(&lineEscape);
      break;
    case 3:
      strategyManager.add(&prestart);
      strategyManager.add(&circlingProgram);
      strategyManager.add(&normalRoutine);
      strategyManager.add(&lineEscape);
      strategyManager.setLineProgram(&lineEscape);
      break;
    case 4:
      strategyManager.add(&prestartLaunch);
      strategyManager.add(&normalRoutine);
      strategyManager.add(&lineEscape);
      strategyManager.setLineProgram(&lineEscape);
      break;
  }
}