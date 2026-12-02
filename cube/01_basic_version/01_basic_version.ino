#include "constants.h"
#include "imu_reader.h"
#include "pid.h"
#include "lqr.h"
#include "sensor_fusion.h"
#include <math.h>

// create new default imu object
IMU imu = IMU();
PID pid = PID(0);
LQR lqr = LQR(0);
SF sf = SF(imu, PI/4, 0, 0);

void setup()
{
  // Start serial
  Serial.begin(115200);
  delay(2000);
  Serial.println("CODE IS RUNNING");
  Serial.printf("Specs -------------------------------\n");
  Serial.printf("Model              : %s\n", ESP.getChipModel());
  Serial.printf("Revision           : %d\n", ESP.getChipRevision());
  Serial.printf("Cores              : %d\n", ESP.getChipCores());
  Serial.printf("CPU Freq           : %d\n", ESP.getCpuFreqMHz());
  Serial.printf("Free Heap          : %d\n", ESP.getFreeHeap());
  Serial.printf("Flash Size         : %d\n", ESP.getFlashChipSize());
  Serial.printf("Sketch Size        : %d\n", ESP.getSketchSize());
  Serial.printf("Free Sketch Space  : %d\n", ESP.getFreeSketchSpace());
  Serial.printf("SDK Version        : %s\n", ESP.getSdkVersion());
  Serial.printf("Core Version       : %s\n", ESP.getCoreVersion());

  imu.begin();
}

void loop()
{
  // tell the esp32 to read data from the imu
  imu.get_data(true);

  // let the sensor fusion algorithms estimate state
  sf.update_state();

  // calculate optimal torque
  float pid_torque = pid.get_torque(sf.theta, sf.theta_dot);
  float lqr_torque = lqr.get_torque(sf.theta, sf.theta_dot);
  Serial.print(pid_torque, 5);
  Serial.print(", ");
  Serial.print(lqr_torque, 5);
  Serial.print(", ");
  delay(DTms);
}
