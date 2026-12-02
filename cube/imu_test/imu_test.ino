#include <Wire.h>
#include <SparkFun_BMI270_Arduino_Library.h>

// Create a new sensor object
BMI270 imu;

// I2C address selection
uint8_t i2cAddress = BMI2_I2C_PRIM_ADDR; // 0x68
//uint8_t i2cAddress = BMI2_I2C_SEC_ADDR; // 0x69
int sdaPin = 1;
int sclPin = 2;

void setup()
{
  // Start serial
  Serial.begin(115200);
  delay(1000);
  Serial.println("BMI270 Example 1 - Basic Readings I2C");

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

  // Initialize the I2C library
  Wire.begin(sdaPin, sclPin);

  // Check if sensor is connected and initialize
  // Address is optional (defaults to 0x68)
  while(imu.beginI2C(i2cAddress) != BMI2_OK)
  {
    // Not connected, inform user
    Serial.println("Error: BMI270 not connected, check wiring and I2C address!");

    // Wait a bit to see if connection is established
    delay(1000);
  }

  Serial.println("BMI270 connected!");
}

void loop()
{
  // Get measurements from the sensor. This must be called before accessing
  // the sensor data, otherwise it will never update
  imu.getSensorData();

  // Print acceleration data
  Serial.print("Acceleration in g's");
  Serial.print("\t");
  Serial.print("X: ");
  Serial.print(imu.data.accelX, 3);
  Serial.print("\t");
  Serial.print("Y: ");
  Serial.print(imu.data.accelY, 3);
  Serial.print("\t");
  Serial.print("Z: ");
  Serial.print(imu.data.accelZ, 3);

  Serial.print("\t");

  // Print rotation data
  Serial.print("Rotation in deg/sec");
  Serial.print("\t");
  Serial.print("X: ");
  Serial.print(imu.data.gyroX, 3);
  Serial.print("\t");
  Serial.print("Y: ");
  Serial.print(imu.data.gyroY, 3);
  Serial.print("\t");
  Serial.print("Z: ");
  Serial.println(imu.data.gyroZ, 3);

  // Print 50x per second
  delay(2000);
}
