#ifndef SINWAVEGENERATOR_H
#define SINWAVEGENERATOR_H

#include "TimeSeriesGenerator.h"

class SinWaveGenerator : public TimeSeriesGenerator {
private:
    double amplitude;
    double frequency;
    double phase;

public:
    SinWaveGenerator();
    SinWaveGenerator(int seed, double amp, double freq, double ph);

    std::vector<double> generateTimeSeries(int n) override;
};

#endif