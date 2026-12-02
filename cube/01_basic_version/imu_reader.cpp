#include <Wire.h>
#include <SparkFun_BMI270_Arduino_Library.h>
#include "imu_reader.h"


// default pin config: sda = 1, scl = 2
// default i2c address = 0x68
// alternative address = 0x69


IMU::IMU(int sdaPin, int sclPin, uint8_t addr) : sdaPin{sdaPin}, sclPin{sclPin}, addr{addr} {}

void IMU::begin() {
  Wire.begin(sdaPin, sclPin);

  while(imu.beginI2C(addr) != BMI2_OK) {
    Serial.println("Error: BMI270 not connected, check wiring and I2C address!");
    delay(1000);
  }
  Serial.println("BMI270 connected!");
  delay(300); // wait a bit otherwise first reading is zeros
}

constexpr float g = 9.81f;
constexpr float deg_to_rad = 0.01745f;
void IMU::get_data(bool print_all) {
  imu.getSensorData();

  a_x = imu.data.accelX * g;
  a_y = imu.data.accelY * g;
  a_z = imu.data.accelZ * g;

  g_x = imu.data.gyroX * deg_to_rad;
  g_y = imu.data.gyroY * deg_to_rad;
  g_z = imu.data.gyroZ * deg_to_rad;

  if (print_all) {
    Serial.print(a_x, 4);
    Serial.print(", ");
    Serial.print(a_y, 4);
    Serial.print(", ");
    Serial.print(a_z, 4);
    Serial.print(", ");

    Serial.print(g_x, 4);
    Serial.print(", ");
    Serial.print(g_y, 4);
    Serial.print(", ");
    Serial.println(g_z, 4);
  }
}
