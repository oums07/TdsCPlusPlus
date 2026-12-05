#include "StepGenerator.h"
#include <cstdlib>

std::vector<double> StepGenerator::generateTimeSeries(int n) {
    std::vector<double> serie;

    if (n <= 0) {
        return serie;
    }

    serie.push_back(0);

    for (int i = 1; i < n; ++i) {
        if (std::rand() % 2 == 0) {
            serie.push_back(std::rand() % 101);
        } else {
            serie.push_back(serie[i - 1]);
        }
    }

    return serie;
}