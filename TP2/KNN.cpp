#include "KNN.h"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <utility>

KNN::KNN()
    : KNN(1, "euclidean_distance") {}

KNN::KNN(int k, std::string similarity_measure)
    : k(k), similarity_measure(similarity_measure) {}

double KNN::evaluate(const TimeSeriesDataset& trainData,
                     const TimeSeriesDataset& testData,
                     const std::vector<int>& ground_truth) const {
    const auto& trainSeries = trainData.getData();
    const auto& trainLabels = trainData.getLabels();
    const auto& testSeries = testData.getData();

    if (k <= 0 || static_cast<std::size_t>(k) > trainSeries.size()) {
        throw std::invalid_argument(
            "k doit etre compris entre 1 et le nombre de series d'entrainement.");
    }

    if (trainLabels.size() != trainSeries.size()) {
        throw std::invalid_argument(
            "Chaque serie d'entrainement doit avoir un label.");
    }

    if (testSeries.empty() || testSeries.size() != ground_truth.size()) {
        throw std::invalid_argument(
            "Il faut au moins une serie de test et un label par serie.");
    }

    auto distance = euclideanDistance;
    if (similarity_measure == "dtw") {
        distance = dtw;
    } else if (similarity_measure != "euclidean_distance") {
        throw std::invalid_argument("Mesure de similarite inconnue.");
    }

    std::size_t correctPredictions = 0;

    for (std::size_t i = 0; i < testSeries.size(); ++i) {
        
        std::vector<std::pair<double, int>> neighbors;
        for (std::size_t j = 0; j < trainSeries.size(); ++j) {
            neighbors.emplace_back(
                distance(testSeries[i], trainSeries[j]), trainLabels[j]);
        }

        
        std::stable_sort(neighbors.begin(), neighbors.end(),
                         [](const auto& a, const auto& b) {
                             return a.first < b.first;
                         });

        
        std::map<int, int> votes;
        for (int j = 0; j < k; ++j) {
            ++votes[neighbors[j].second];
        }

        int predictedLabel = neighbors.front().second;
        int bestVoteCount = 0;
        for (int j = 0; j < k; ++j) {
            const int label = neighbors[j].second;
            if (votes.at(label) > bestVoteCount) {
                bestVoteCount = votes.at(label);
                predictedLabel = label;
            }
        }

        if (predictedLabel == ground_truth[i]) {
            ++correctPredictions;
        }
    }

    return static_cast<double>(correctPredictions) / testSeries.size();
}