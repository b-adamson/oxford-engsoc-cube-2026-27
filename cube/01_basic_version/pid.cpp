#include "pid.h"
#include "constants.h"



PID::PID(float target_theta) : target_theta{target_theta} {
  reset();
}

void PID::reset() {
  error_integral = 0;
  ang_speed = 0;
}

void PID::set_target_theta(float target_theta) {
  this->target_theta = target_theta;
}

float PID::get_torque(float theta, float theta_dot) {
  float error = target_theta - theta;
  error_integral += error * DTs;
  float torque = k_p * error + k_i * error_integral - k_d * theta_dot; // logic check signs
  return torque;
}

float PID::get_speed(float theta, float theta_dot) {
  float torque = get_torque(theta, theta_dot);
  ang_speed += (torque / I_disk) * DTs;
  return ang_speed;
}