
#include <iostream>
#include <vector>
#include "TimeSeriesGenerator.h"

  TimeSeriesGenerator::TimeSeriesGenerator(int seed) : seed(seed) {}
  TimeSeriesGenerator::TimeSeriesGenerator() : seed(0) {}
  void TimeSeriesGenerator::printTimeSeries(const std::vector<double>& timeSeries) {
    for (double value : timeSeries) {
        std::cout << value << " ";
    }
    std::cout << std::endl;
  }
