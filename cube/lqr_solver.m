dt = 0.01; % s
m = 0.4; % kg
h = 0.1; % m
g = 9.81; % m s^-2
I_p = 0.5; % kg m^2

% for continuous-time, infinite horizon LQR

A = [0 1;
    m*g*h/I_p 0];

B = [0;
    1/I_p];

Q = [1 0;
    0 1];

R = [1];

[K, S, P] = lqr(A, B, Q, R)