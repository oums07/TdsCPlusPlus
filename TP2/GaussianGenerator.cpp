#include "GaussianGenerator.h"
#include <cmath>

GaussianGenerator::GaussianGenerator()
    : GaussianGenerator(0, 0.0, 1.0) {}

GaussianGenerator::GaussianGenerator(int seed, double mean, double stddev)
    : TimeSeriesGenerator(seed), mean(mean), stddev(stddev), engine(seed) {}

std::vector<double> GaussianGenerator::generateTimeSeries(int n) {
    std::vector<double> series;
    std::uniform_real_distribution<double> uniform(0.0, 1.0);
    const double pi = std::acos(-1.0);

    for (int i = 0; i < n; ++i) {
        const double u1 = 1.0 - uniform(engine);
        const double u2 = uniform(engine);

        const double z = std::sqrt(-2.0 * std::log(u1))
                       * std::cos(2.0 * pi * u2);

        series.push_back(mean + stddev * z);
    }

    return series;
}