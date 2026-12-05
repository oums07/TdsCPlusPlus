#include "GaussianGenerator.h"
#include "SinWaveGenerator.h"
#include "StepGenerator.h"
#include "TimeSeriesDataset.h"
#include "KNN.h"

#include <iostream>
#include <vector>

int main() {
    TimeSeriesDataset trainData(false, true);
    TimeSeriesDataset testData(false, false);

    GaussianGenerator gaussian;
    SinWaveGenerator sine;
    StepGenerator step;
    const int length = 11;

    
    trainData.addTimeSeries(gaussian.generateTimeSeries(length), 0);
    trainData.addTimeSeries(gaussian.generateTimeSeries(length), 0);

    trainData.addTimeSeries(sine.generateTimeSeries(length), 1);
    trainData.addTimeSeries(sine.generateTimeSeries(length), 1);

    trainData.addTimeSeries(step.generateTimeSeries(length), 2);
    trainData.addTimeSeries(step.generateTimeSeries(length), 2);

    
    testData.addTimeSeries(gaussian.generateTimeSeries(length));
    testData.addTimeSeries(sine.generateTimeSeries(length));
    testData.addTimeSeries(step.generateTimeSeries(length));
    const std::vector<int> ground_truth = {0, 1, 2};

    const KNN knn1(1, "dtw");
    const KNN knn2(2, "euclidean_distance");
    const KNN knn3(3, "euclidean_distance");

    std::cout << "k = 1, DTW : "<< knn1.evaluate(trainData, testData, ground_truth) << '\n';

    std::cout << "k = 2, distance euclidienne : "<< knn2.evaluate(trainData, testData, ground_truth) << '\n';

    std::cout << "k = 3, distance euclidienne : "<< knn3.evaluate(trainData, testData, ground_truth) << '\n';

    return 0;
}