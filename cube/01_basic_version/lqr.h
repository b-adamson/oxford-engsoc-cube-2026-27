#ifndef READ_LQR
#define READ_LQR

class LQR {
  private:
    float target_theta;
    float ang_speed;
  
  public:
    void reset();

    float get_torque(float theta, float theta_dot);

    float get_speed(float theta, float theta_dot);

    void set_target_theta(float target_theta);

    LQR(float target_theta);
};







#endif