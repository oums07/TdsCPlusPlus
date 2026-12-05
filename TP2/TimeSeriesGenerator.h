#ifndef TIMESERIESGENERATOR_H
#define TIMESERIESGENERATOR_H

#include <vector>

class TimeSeriesGenerator {
private:
    int seed;

public:
    TimeSeriesGenerator();
    TimeSeriesGenerator(int seed);

    virtual std::vector<double> generateTimeSeries(int n) = 0;
    static void printTimeSeries(const std::vector<double>& timeSeries);
};

#endif