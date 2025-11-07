/**
 * @file main.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Main test file for all robot drivers and managers.
 */

#include <config.h>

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

// --- Servo Manager ---
ServoManager servoManager(servoSetup);


// Informer (for periodic printing)
unsigned long lastPrintTime = 0;
const long PRINT_INTERVAL_MS = 100;

// Servo Test Globals
unsigned long lastServoTestTime = 0;
const long SERVO_TEST_INTERVAL = 2000; // 2 seconds
int servoTestAngle = 0;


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
    Serial.println(leds.getInfo());

    // Init Servo Manager
    servoManager.init();
    Serial.println(servoManager.getInfo());

    // Write initial servo positions
    servoManager.writeAngle(0, servoTestAngle);
    servoManager.writeAngle(1, 180 - servoTestAngle);
    servoManager.writeAngle(2, 90);
    lastServoTestTime = millis(); // Set timer

    Serial.println("--- Initialization Complete. Starting loop. ---");
    lastPrintTime = millis();
}


// ====================================================================
// ## 5. Arduino loop() Function ##
// ====================================================================

void loop() {
    // --- 1. Call Update on All Active Drivers ---
    imu.update();           // Reads new data from IMU
    inputMux.update();      // Reads all 16 channels, handles debounce/edge-detect
    leds.update();          // Pushes buffered LED data to the strip
    servoManager.update();  // Included for completeness (is empty)

    // These managers read from InputMux's state, so call update() after it
    dipSwitch.update();
    distSensors.update();
    lineSensors.update();


    // --- 2. Test Actuators (Continuous) ---
    
    // Creates a sine wave between 0.0 and 1.0 for motors
    float speedFraction = (sin(millis() / 2000.0) + 1.0) / 2.0; 
    
    // Make motors sweep back and forth
    if (speedFraction > 0.5) {
        uint8_t fwdSpeed = (speedFraction - 0.5) * 2 * 255;
        motor1.forward(fwdSpeed);
        motor2.backward(fwdSpeed);
    } else {
        uint8_t revSpeed = (0.5 - speedFraction) * 2 * 255;
        motor1.backward(revSpeed);
        motor2.forward(revSpeed);
    }
    
    // **Simple 0/180 Servo Test**
    if (millis() - lastServoTestTime >= SERVO_TEST_INTERVAL) {
        lastServoTestTime = millis();

        // Toggle the angle
        if (servoTestAngle == 0) {
            servoTestAngle = 180;
        } else {
            servoTestAngle = 0;
        }

        Serial.print("--- SERVO TEST: Writing angle ");
        Serial.println(servoTestAngle);

        // Write the new angle to the servos
        servoManager.writeAngle(0, servoTestAngle);       // Servo 0 moves to new angle
        servoManager.writeAngle(1, 180 - servoTestAngle); // Servo 1 does the opposite
        // Servo 2 stays static
        // servoManager.writeAngle(2, 90); 
    }


    // Make a simple LED Cylon/Scanner effect
    int ledIndex = (millis() / 100) % NUM_LEDS;
    int prevLedIndex = (ledIndex == 0) ? (NUM_LEDS - 1) : (ledIndex - 1);
    LEDInfo ledOff(prevLedIndex, 0, 0, 0);
    leds.setLed(ledOff);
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

        // Test Mux Button
        if (inputMux.onPress(MUX_BUTTON)) {
            Serial.println("EVENT: Button PRESSED");
        }
        if (inputMux.onRelease(MUX_BUTTON)) {
            Serial.println("EVENT: Button RELEASED");
        }
        Serial.print("Button State: ");
        Serial.println(inputMux.isPressed(MUX_BUTTON) ? "HIGH" : "LOW");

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
        
        // Print servo info
        Serial.println(servoManager.getInfo());
    }
}