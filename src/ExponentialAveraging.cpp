#include "../include/ExponentialAveraging.hpp"
double ExponentialAveraging::predict(double prev, double alpha, double lastBurst){return alpha*lastBurst + (1.0-alpha)*prev;}