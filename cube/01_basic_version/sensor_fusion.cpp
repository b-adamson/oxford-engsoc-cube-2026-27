#include "sensor_fusion.h"
#include "constants.h"
#include <ArduinoEigenDense.h>
#include <math.h>

using namespace Eigen;

Matrix3f make_rotation_matrix(Vector3f alpha) {
  Matrix3f Rx;
  Rx << 1, 0, 0, 0, cos(alpha[0]), -sin(alpha[0]), 0, sin(alpha[0]), cos(alpha[0]);
  Matrix3f Ry;
  Ry << cos(alpha[1]), 0, sin(alpha[1]), 0, 1, 0, -sin(alpha[1]), 0, cos(alpha[1]);
  Matrix3f Rz;
  Rz << cos(alpha[2]), -sin(alpha[2]), 0, sin(alpha[2]), cos(alpha[2]), 0, 0, 0, 1;
  return Rz*Ry*Rx;
}

SF::SF(IMU& imu, float alpha0, float alpha1, float alpha2) : imu{imu} {
  Vector3f alpha(alpha0, alpha1, alpha2);
  set_new_rotation(alpha);
  reset();
}

void SF::set_new_rotation(Vector3f alpha) {
  rotation = make_rotation_matrix(alpha);
}

void SF::reset() {}

void SF::update_state() {
  Vector3f acc(imu.a_x, imu.a_y, imu.a_z);
  Vector3f gyr(imu.g_x, imu.g_y, imu.g_z);
  Vector3f new_acc = rotation*acc;
  Vector3f new_gyr = rotation*gyr;

  theta = atan2(new_acc[1], new_acc[2]);
  theta_dot = new_gyr[0];
}