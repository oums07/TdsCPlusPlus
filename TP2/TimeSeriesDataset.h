#ifndef TIMESERIESDATASET_H
#define TIMESERIESDATASET_H

#include <vector>

class TimeSeriesDataset {
private:
    bool znormalize;
    bool isTrain;
    std::vector<std::vector<double>> data;
    std::vector<int> labels;
    int maxLength;
    int numberOfSamples;

    void storeSeries(const std::vector<double>& series);

public:
    TimeSeriesDataset();
    TimeSeriesDataset(bool znorm, bool train);

    void addTimeSeries(const std::vector<double>& series, int label);
    void addTimeSeries(const std::vector<double>& series);

    std::vector<double> normalize(const std::vector<double>& input);

    const std::vector<std::vector<double>>& getData() const;
    const std::vector<int>& getLabels() const;
};

double euclideanDistance(const std::vector<double>& a,const std::vector<double>& b);
double dtw(const std::vector<double>& a, const std::vector<double>& b);

#endif