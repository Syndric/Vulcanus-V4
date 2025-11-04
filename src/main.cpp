/**
 * @file main.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Main file for sumobot, implementing subroutine-based strategy.
 */

#include <config.h>

// --- Include Strategy & Subroutine Headers ---
// We need these to define the strategy objects
#include "StationaryTrackingRoutine.h"  // Our first concrete routine
#include "SubroutineManager.h"
#include "SumoSubroutine.h"  // The "glue" object
#include "YummyPushRoutine.h"
#include "LineEscapeRoutine.h"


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
// ## 3b. Instantiate Strategy Objects ##
// ====================================================================

// --- 1. Create the shared SumoSetup object ---
// This connects all our hardware managers into one object
// that we can pass to every routine.
// **NOTE**: This requires SumoSetup.h to be updated
// (see notes after this file)
SumoSetup sumoSetup(muxDriver, inputMux, dipSwitch, distSensors, lineSensors,
                    motor1, motor2, imu, leds);

// --- 2. Create the Subroutine Manager ---
BaseSetup strategyManagerSetup("strategyManager");
SubroutineManager strategyManager(strategyManagerSetup);

BaseSetup lineSetupBase("LineEscape");
Classes::LineEscapeRoutine lineEscape(lineSetupBase, sumoSetup);


// --- 3. Create all concrete routines ---
// We pass the same sumoSetup object to every routine.
// BaseSetup trackRoutineSetup("StationaryTrack");
// StationaryTrackingRoutine stationaryTrackRoutine(trackRoutineSetup, sumoSetup);

BaseSetup yummySetup("YummyPush");
YummyPushRoutine yummyRoutine(yummySetup, sumoSetup);


// --- (Add more routines here as you make them) ---
// BaseSetup attackRoutineSetup("Attack");
// AttackRoutine attackRoutine(attackRoutineSetup, sumoSetup);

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
  Serial.println(leds.getInfo());

  // Init Servos
  servo1.attach(SERVO_1_PIN);
  servo2.attach(SERVO_2_PIN);
  servo3.attach(SERVO_3_PIN);
  Serial.println("Servos attached.");

  Serial.println("--- Hardware Initialization Complete. ---");

  // --- NEW: Initialize and Configure Strategy ---
  Serial.println("--- Initializing Strategy ---");

  // 1. Add routines to the manager IN ORDER
  // This is your main "strategy"
  // strategyManager.add(&stationaryTrackRoutine);
  strategyManager.add(&yummyRoutine);
  // strategyManager.add(&attackRoutine); // Next, it would attack
  // ... etc.

  // --- Line interrupt, detect white line and escape ---
strategyManager.setLineProgram(&lineEscape);
strategyManager.setLineDetectCallback([&]() {
  return lineSensors.getValue(LineSensor::LEFT_TOP) ||
         lineSensors.getValue(LineSensor::RIGHT_TOP) ||
         lineSensors.getValue(LineSensor::BACK);
});


  // 2. Initialize the manager (which inits all its routines)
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
  // --- 1. Call Update on All Active Drivers ---
  // This is CRITICAL. Subroutines depend on these managers
  // having fresh data from the sensors.
  imu.update();       // Reads new data from IMU
  inputMux.update();  // Reads all 16 channels
  leds.update();      // Pushes buffered LED data to the strip

  // These managers read from InputMux's state
  dipSwitch.update();
  distSensors.update();
  lineSensors.update();

  // --- 2. Run the Strategy ---
  // This ONE line replaces all your old test code.
  // It will call start(), execute(), and stop() on the
  // correct routines at the correct time.
  strategyManager.run();

  // --- 3. (Optional) Control non-strategy actuators ---
  // The servos aren't part of the strategy (yet),
  // so we can still run their test code.
  float sweep = (sin(millis() / 2000.0) + 1.0) / 2.0;
  int servoPos = (int)(sweep * 180);
  servo1.write(servoPos);
  servo2.write(180 - servoPos);
  servo3.write(90);

  // --- 4. Test Sensors (Periodic) ---
  // This debug printout is still very useful.
  if (millis() - lastPrintTime >= PRINT_INTERVAL_MS) {
    lastPrintTime = millis();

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
  }
}