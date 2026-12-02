#ifndef READ_PID
#define READ_PID

class PID {
  private:
    float target_theta;
    float error_integral;
    float ang_speed;
  
  public:
    void reset();

    float get_torque(float theta, float theta_dot);

    float get_speed(float theta, float theta_dot);

    void set_target_theta(float target_theta);

    PID(float target_theta);
};







#endif