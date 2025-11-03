/**
 * @file MPU6050Driver.h
 * @date 11/3/25
 * @author Aldem Pido
 * @brief MPU6050 6-Axis IMU Driver Wrapper.
 */

#ifndef MPU6050_DRV_H
#define MPU6050_DRV_H

#include <Arduino.h>
#include <BaseDriver.h>
#include <MPU6050_tockn.h>

#include <array>

namespace Drivers {

/**
 * @brief Configuration for the MPU6050 Driver (6-Axis).
 * Holds I2C address, Wire object, and all 6-axis offsets.
 */
class MPU6050Setup : public Classes::BaseSetup {
 public:
  ~MPU6050Setup() = default;
  MPU6050Setup() = delete;
  MPU6050Setup(const char* _id, TwoWire* wire_obj)
      : Classes::BaseSetup(_id),
        wire_(wire_obj) {}

  TwoWire* const wire_;  // Pointer to Wire, Wire1, etc.
};

// ====================================================================
// ## Driver Class Definition ##
// ====================================================================

/**
 * @brief Driver for the MPU6050 6-Axis IMU.
 *
 * Implements the BaseDriver interface.
 * init() connects to the MPU and sets all 6 offsets.
 * update() reads the latest 6-axis motion data.
 * Public getters provide access to raw data and calculated values.
 */
class MPU6050Driver : public Classes::BaseDriver {
 public:
  virtual ~MPU6050Driver();  // Deconstructor needs implementation

  /**
   * @brief Constructor for the MPU6050 Driver.
   * @param setup A const reference to a MPU6050Setup object.
   */
  MPU6050Driver(const MPU6050Setup& setup);

  // --- Implement BaseClass/BaseDriver virtual functions ---

  bool init() override;
  const char* getInfo() override;
  void update() override;

  // --- Public API for this driver ---
  /*float getX() { return getAngleDifference_deg(gx_, 0); }
  float getY() { return getAngleDifference_deg(gy_, 0); }
  float getZ() { return getAngleDifference_deg(gz_, 0); }*/
  float getX() { return gx_; }
  float getY() { return gy_; }
  float getZ() { return gz_; }
  
  // --- Static angle helpers ---
  static float getAngleDifference_deg(float angle1, float angle2);
  static float getAngleDifference_rad(float angle1, float angle2);
 private:
  /// @brief Reference to the setup object
  const MPU6050Setup& setup_;

  /// @brief Buffer for getInfo() string
  char infoBuf_[64];

  /// @brief Pointer to the MPU6050 library object.
  MPU6050* mpu_;
  
  // --- Internal data storage (6-axis) ---
  float gx_, gy_, gz_;
};

};  // namespace Drivers
#endif  // MPU6050_DRV_H