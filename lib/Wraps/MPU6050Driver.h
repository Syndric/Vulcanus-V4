/**
 * @file MPU6050Driver.h
 * @date 11/3/25
 * @author Aldem Pido
 * @brief MPU6050 6-Axis IMU Driver Wrapper.
 */

#ifndef MPU6050_DRV_H
#define MPU6050_DRV_H

#include <BaseDriver.h>
#include <Arduino.h>
#include <array>

// Forward-declare from the library
class MPU6050;
class TwoWire;

namespace Drivers {

/**
 * @brief Configuration for the MPU6050 Driver (6-Axis).
 * Holds I2C address, Wire object, and all 6-axis offsets.
 */
class MPU6050Setup : public Classes::BaseSetup {
 public:
  ~MPU6050Setup() = default;
  MPU6050Setup() = delete;
  MPU6050Setup(const char* _id, uint8_t i2c_addr = 0x68,
               TwoWire* wire_obj = nullptr,
               int16_t ax_off = 0, int16_t ay_off = 0, int16_t az_off = 0,
               int16_t gx_off = 0, int16_t gy_off = 0, int16_t gz_off = 0)
      : Classes::BaseSetup(_id),
        i2cAddr_(i2c_addr),
        wire_(wire_obj),
        offsets_{ax_off, ay_off, az_off, gx_off, gy_off, gz_off} {}

  const uint8_t i2cAddr_;
  TwoWire* const wire_; // Pointer to Wire, Wire1, etc.
  // 6 offsets: ax, ay, az, gx, gy, gz
  const std::array<int16_t, 6> offsets_;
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
  /**
   * @brief LSB per (degree/second) for the default gyro
   * sensitivity range of +/- 250 dps.
   */
  static constexpr float GYRO_SENSITIVITY = 131.0;

  virtual ~MPU6050Driver(); // Deconstructor needs implementation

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
  int16_t gx_, gy_, gz_;
};

};  // namespace Drivers
#endif // MPU6050_DRV_H