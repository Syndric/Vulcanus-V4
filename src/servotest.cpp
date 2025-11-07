#include <ESP32Servo.h>

// Define the GPIO pin connected to the servo's signal wire
#define SERVO_PIN 33

// Create a Servo object
Servo myservo;

void setup() {
  // Initialize Serial communication for debugging (optional)
  Serial.begin(115200);
  
  // Allocate a timer for the PWM signal
  ESP32PWM::allocateTimer(0);
  
  // Attach the servo object to GPIO 33
  myservo.attach(SERVO_PIN);
  
  // Ensure the servo starts at 0 degrees
  myservo.write(0);
}

void loop() {
  // Move the servo to 0 degrees
  myservo.write(0);
  Serial.println("Position: 0 degrees");
  // Wait for 1 second (1000 milliseconds)
  delay(1000); 

  // Move the servo to 180 degrees
  myservo.write(180);
  Serial.println("Position: 180 degrees");
  // Wait for 1 second (1000 milliseconds)
  delay(1000); 
}