#ifndef IMU_READER
#define IMU_READER

#include <SparkFun_BMI270_Arduino_Library.h>

class IMU {
  private:
    BMI270 imu;
    int sdaPin;
    int sclPin;
    uint8_t addr;
  
  public:
    float a_x; // in m s^-2
    float a_y; // in m s^-2
    float a_z; // in m s^-2
    float g_x; // in rad s^-1
    float g_y; // in rad s^-1
    float g_z; // in rad s^-1

    void begin();

    void get_data(bool print_all = false);

    IMU(int sdaPin = 1, int sclPin = 2, uint8_t addr = 0x68);
};

#endif