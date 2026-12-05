#ifndef GAUSSIANGENERATOR_H
#define GAUSSIANGENERATOR_H

#include <random>
#include "TimeSeriesGenerator.h"

class GaussianGenerator : public TimeSeriesGenerator {
private:
    double mean;
    double stddev;
    std::mt19937 engine;

public:
    GaussianGenerator();
    GaussianGenerator(int seed, double mean, double stddev);

    std::vector<double> generateTimeSeries(int n) override;
};

#endif