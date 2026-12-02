#ifndef SENSOR_FUSION
#define SENSOR_FUSION

#include <ArduinoEigenDense.h>
#include "imu_reader.h"

using namespace Eigen;

class SF {
  private:
    Matrix3f rotation;
    IMU& imu;
  
  public:
    float theta;
    float theta_dot;

    void reset();

    void update_state();

    void set_new_rotation(Vector3f alpha);

    SF(IMU& imu, float alpha0, float alpha1, float alpha2);
};







#endif