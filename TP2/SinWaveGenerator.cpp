#include "SinWaveGenerator.h"
#include <cmath>

SinWaveGenerator::SinWaveGenerator()
    : SinWaveGenerator(0, 1.0, 1.0, 0.0) {}

SinWaveGenerator::SinWaveGenerator(int seed, double amp, double freq, double ph)
    : TimeSeriesGenerator(seed),
      amplitude(amp),
      frequency(freq),
      phase(ph) {}

std::vector<double> SinWaveGenerator::generateTimeSeries(int n) {
    std::vector<double> series;

    for (int i = 0; i < n; ++i) {
        const double value = amplitude * std::sin(frequency * i + phase);
        series.push_back(value);
    }

    return series;
}