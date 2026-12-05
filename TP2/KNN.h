#ifndef KNN_H
#define KNN_H

#include <string>
#include <vector>
#include "TimeSeriesDataset.h"

class KNN {
private:
    int k;
    std::string similarity_measure;

public:
    KNN();
    KNN(int k, std::string similarity_measure);

    double evaluate(const TimeSeriesDataset& trainData,const TimeSeriesDataset& testData,const std::vector<int>& ground_truth) const;
};

#endif