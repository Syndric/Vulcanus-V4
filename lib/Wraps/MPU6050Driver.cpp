/**
 * @file MPU6050Driver.cpp
 * @date 11/3/25
 * @author Aldem Pido
 * @brief Implementation for the MPU6050 6-Axis Driver.
 */

#include "MPU6050Driver.h"

// --- Library Includes ---
#include <I2Cdev.h>
#include <MPU6050.h>
#include <Wire.h>
#include <math.h> // For fmod, atan2, sqrt, M_PI
#include <stdio.h>   // For snprintf
#include <string.h>  // For memset

namespace Drivers {

// --- Constructor ---
MPU6050Driver::MPU6050Driver(const MPU6050Setup& setup)
    : Classes::BaseDriver(setup),
      setup_(setup),
      gx_(0), gy_(0), gz_(0) {
  memset(infoBuf_, 0, sizeof(infoBuf_));
  
  if (setup.wire_ == nullptr) {
    mpu_ = new MPU6050(setup.i2cAddr_);
  } else {
    mpu_ = new MPU6050(setup.i2cAddr_, setup.wire_);
  }
}

// --- Deconstructor ---
MPU6050Driver::~MPU6050Driver() {
  delete mpu_;
}

// --- BaseDriver Implementation ---

bool MPU6050Driver::init() {
  mpu_->initialize();

  if (!mpu_->testConnection()) {
    initSuccess_ = false;
    return false;
  }

  // Set all 6 offsets from setup
  mpu_->setXAccelOffset(setup_.offsets_[0]);
  mpu_->setYAccelOffset(setup_.offsets_[1]);
  mpu_->setZAccelOffset(setup_.offsets_[2]);
  mpu_->setXGyroOffset(setup_.offsets_[3]);
  mpu_->setYGyroOffset(setup_.offsets_[4]);
  mpu_->setZGyroOffset(setup_.offsets_[5]);

  initSuccess_ = true;
  update(); // Perform an initial read
  return true;
}

const char* MPU6050Driver::getInfo() {
  if (initSuccess()) {
    snprintf(infoBuf_, sizeof(infoBuf_), "MPU6050 6-Axis Driver: ID='%s' [OK]",
             setup_.getId());
  } else {
    snprintf(infoBuf_, sizeof(infoBuf_), "MPU6050 6-Axis Driver: ID='%s' [FAILED]",
             setup_.getId());
  }
  return infoBuf_;
}

void MPU6050Driver::update() {
  if (!initSuccess()) return;
  
  // Read all 6-axis raw motion data
  mpu_->getRotation(&gx_, &gy_, &gz_);
}

// --- Static Angle Helpers ---

float MPU6050Driver::getAngleDifference_deg(float angle1, float angle2) {
  float diff = angle1 - angle2;
  diff = fmod(diff, 360.0); // Normalize to +/- 360
  if (diff > 180.0) {
    diff -= 360.0;
  } else if (diff <= -180.0) {
    diff += 360.0;
  }
  return diff;
}

float MPU6050Driver::getAngleDifference_rad(float angle1, float angle2) {
  float diff = angle1 - angle2;
  diff = fmod(diff, 2.0 * M_PI); // Normalize to +/- 2*PI
  if (diff > M_PI) {
    diff -= (2.0 * M_PI);
  } else if (diff <= -M_PI) {
    diff += (2.0 * M_PI);
  }
  return diff;
}

};  // namespace Drivers