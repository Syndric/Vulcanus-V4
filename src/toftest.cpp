#include <Wire.h>
#include <VL53L0X.h>

// The I2C address of the TCA9548A multiplexer
#define MUX_ADDRESS 0x70

// Create a single sensor object.
// We will use this one object to talk to all sensors,
// just one at a time after selecting the correct MUX channel.
VL53L0X sensor;

// Helper function to select the I2C channel on the MUX
void selectMuxChannel(uint8_t channel) {
  // The MUX register is a single byte.
  // We write a '1' to the bit corresponding to the channel we want.
  // 1 << channel creates a bitmask (e.g., channel 0 is 0b00000001, channel 1 is 0b00000010)
  Wire.beginTransmission(MUX_ADDRESS);
  Wire.write(1 << channel);
  Wire.endTransmission();
}

void setup() {
  // Start Serial for debugging
  Serial.begin(115200);
  while (!Serial) { delay(10); } // Wait for serial port to open

  // Start I2C bus
  // For ESP32, default I2C pins are 21 (SDA) and 22 (SCL)
  Wire.begin(21, 22);
  Serial.println("\nI2C MUX demo with VL53L0X");

  // --- Initialize Sensor 0 ---
  Serial.print("Initializing sensor on MUX channel 0... ");
  selectMuxChannel(0); // Select channel 0
  
  if (!sensor.init()) {
    Serial.println("Failed to detect and initialize sensor 0!");
    // You might want to halt here or just note the error
  } else {
    Serial.println("Sensor 0 OK.");
    // Start continuous ranging on sensor 0
    sensor.startContinuous();
  }

  // --- Initialize Sensor 1 ---
  Serial.print("Initializing sensor on MUX channel 1... ");
  selectMuxChannel(1); // Select channel 1

  if (!sensor.init()) {
    Serial.println("Failed to detect and initialize sensor 1!");
  } else {
    Serial.println("Sensor 1 OK.");
    // Start continuous ranging on sensor 1
    sensor.startContinuous();
  }
  
  Serial.println("\nAll sensors initialized. Starting loop...");
}

void loop() {
  int distance1, distance2;
  
  // --- Read Sensor 0 ---
  selectMuxChannel(0); // Must re-select the channel before reading
  distance1 = sensor.readRangeContinuousMillimeters();
  // Check for timeout
  if (sensor.timeoutOccurred()) {
    Serial.print("S0 TIMEOUT");
  }

  // --- Read Sensor 1 ---
  selectMuxChannel(1); // Must re-select the channel before reading
  distance2 = sensor.readRangeContinuousMillimeters();
  // Check for timeout
  if (sensor.timeoutOccurred()) {
    Serial.print("S1 TIMEOUT");
  }

  // Print the results
  Serial.print("Sensor 0: ");
  Serial.print(distance1);
  Serial.print(" mm\t\t");
  
  Serial.print("Sensor 1: ");
  Serial.print(distance2);
  Serial.println(" mm");

  delay(100); // Wait a bit before next read
}