#include "lqr.h"
#include "constants.h"



LQR::LQR(float target_theta) : target_theta{target_theta} {
  reset();
}

void LQR::reset() {
  ang_speed = 0;
}

void LQR::set_target_theta(float target_theta) {
  this->target_theta = target_theta;
}

float LQR::get_torque(float theta, float theta_dot) {
  float error = target_theta - theta;
  float torque = K[0] * error - K[1] * theta_dot; // logic check signs
  return torque;
}

float LQR::get_speed(float theta, float theta_dot) {
  float torque = get_torque(theta, theta_dot);
  ang_speed += (torque / I_disk) * DTs;
  return ang_speed;
}