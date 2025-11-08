/**
 * @file main.cpp
 * @date 11/7/25
 * @author Aldem Pido
 * @brief Main test file for all robot drivers and managers.
 */

#include <config.h>

// ====================================================================
// ## 3. Instantiate All Driver and Manager Objects ##
// ====================================================================

// --- Analog Mux Stack ---
// These definitions fulfill the 'extern' declarations in config.h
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
ServoManager servoManager(servoSetup);

// --- I2C Mux Stack ---
TCA9548ADriver i2cMux(i2cMuxSetup);
VL53L0XManager tofManager(tofManagerSetup);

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

    // --- Init I2C Mux FIRST ---
    // (In case any I2C devices like the IMU are on it)
    i2cMux.init();
    Serial.println(i2cMux.getInfo());

    // Init Analog Mux Stack (order matters: low-level first)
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
    
    imu.init(); // Assumes IMU is on the *main* I2C bus
    Serial.println(imu.getInfo());

    leds.init();
    Serial.println(leds.getInfo());

    // Init Servo Manager
    servoManager.init();
    Serial.println(servoManager.getInfo());

    // --- Init TOF Manager ---
    tofManager.init();
    Serial.println(tofManager.getInfo());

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
    
    // --- NEW ---
    tofManager.update();    // Reads all TOF sensors via the I2C Mux

    // These managers read from InputMux's state, so call update() after it
    dipSwitch.update();
    distSensors.update();
    lineSensors.update();


    // --- 2. Test Actuators (Continuous) ---
    // (Motor Sine Wave code remains the same)
    float speedFraction = (sin(millis() / 2000.0) + 1.0) / 2.0; 
    if (speedFraction > 0.5) {
        uint8_t fwdSpeed = (speedFraction - 0.5) * 2 * 255;
        motor1.forward(fwdSpeed);
        motor2.backward(fwdSpeed);
    } else {
        uint8_t revSpeed = (0.5 - speedFraction) * 2 * 255;
        motor1.backward(revSpeed);
        motor2.forward(revSpeed);
    }
    
    // (Servo Test code remains the same)
    if (millis() - lastServoTestTime >= SERVO_TEST_INTERVAL) {
        lastServoTestTime = millis();
        if (servoTestAngle == 0) {
            servoTestAngle = 180;
        } else {
            servoTestAngle = 0;
        }
        Serial.print("--- SERVO TEST: Writing angle ");
        Serial.println(servoTestAngle);
        servoManager.writeAngle(0, servoTestAngle);
        servoManager.writeAngle(1, 180 - servoTestAngle);
    }

    // (LED Cylon code remains the same)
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

        // (DIP Switch print code remains the same)
        Serial.print("DIP Switch Value: ");
        Serial.print(dipSwitch.getValue());
        if (dipSwitch.hasChanged()) {
            Serial.print(" (CHANGED!)");
        }
        Serial.println();

        // (Button print code remains the same)
        if (inputMux.onPress(MUX_BUTTON)) {
            Serial.println("EVENT: Button PRESSED");
        }
        if (inputMux.onRelease(MUX_BUTTON)) {
            Serial.println("EVENT: Button RELEASED");
        }
        Serial.print("Button State: ");
        Serial.println(inputMux.isPressed(MUX_BUTTON) ? "HIGH" : "LOW");

        // (Line Sensor print code remains the same)
        Serial.print("Line Sensors (L, R, B): ");
        Serial.print(lineSensors.getValue(LineSensor::LEFT_TOP));
        Serial.print(", ");
        Serial.print(lineSensors.getValue(LineSensor::RIGHT_TOP));
        Serial.print(", ");
        Serial.println(lineSensors.getValue(LineSensor::BACK));

        // (Dist Sensor print code remains the same)
        Serial.print("Dist Sensors (L, M, R): ");
        Serial.print(distSensors.isDetecting(JsumoSensor::LEFT) ? "1" : "0");
        Serial.print(", ");
        Serial.print(distSensors.isDetecting(JsumoSensor::MIDDLE) ? "1" : "0");
        Serial.print(", ");
        Serial.println(distSensors.isDetecting(JsumoSensor::RIGHT) ? "1" : "0");

        // (IMU print code remains the same)
        Serial.print("IMU Gyro (x, y, z): ");
        Serial.print(imu.getX());
        Serial.print(", ");
        Serial.print(imu.getY());
        Serial.print(", ");
        Serial.println(imu.getZ());
        
        // (Servo info print code remains the same)
        Serial.println(servoManager.getInfo());

        // --- NEW: Test TOF Sensors ---
        Serial.print("TOF Sensors (mm): ");
        for (size_t i = 0; i < tofManager.getSensorCount(); i++) {
            uint16_t dist = tofManager.getDistance(i);
            if (dist >= 8190) { // 8190+ is a timeout/error
                Serial.print("T/O");
            } else {
                Serial.print(dist);
            }
            if (i < tofManager.getSensorCount() - 1) {
                Serial.print(", "); // Add comma between values
            }
        }
        Serial.println(); // Newline at the end
    }
}