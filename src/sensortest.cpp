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