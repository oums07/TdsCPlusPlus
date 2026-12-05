#include "TimeSeriesDataset.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

TimeSeriesDataset::TimeSeriesDataset()
    : TimeSeriesDataset(false, false) {}

TimeSeriesDataset::TimeSeriesDataset(bool znorm, bool train)
    : znormalize(znorm),
      isTrain(train),
      maxLength(0),
      numberOfSamples(0) {}

void TimeSeriesDataset::addTimeSeries(const std::vector<double>& series,
                                      int label) {
    if (!isTrain) {
        throw std::logic_error("Les labels sont reserves au jeu d'entrainement.");
    }

    labels.push_back(label);
    try {
        storeSeries(series);
    } catch (...) {
        labels.pop_back();
        throw;
    }
}

void TimeSeriesDataset::addTimeSeries(const std::vector<double>& series) {
    if (isTrain) {
        throw std::logic_error("Une serie d'entrainement doit avoir un label.");
    }

    storeSeries(series);
}

void TimeSeriesDataset::storeSeries(const std::vector<double>& series) {
    data.push_back(znormalize ? normalize(series) : series);
    maxLength = std::max(maxLength, static_cast<int>(series.size()));
    ++numberOfSamples;
}

std::vector<double> TimeSeriesDataset::normalize(
    const std::vector<double>& input) {
    if (input.empty()) {
        return {};
    }

    double mean = 0.0;
    for (double value : input) {
        mean += value;
    }
    mean /= input.size();

    double squaredSum = 0.0;
    for (double value : input) {
        const double difference = value - mean;
        squaredSum += difference * difference;
    }
    const double stddev = std::sqrt(squaredSum / input.size());

    if (stddev == 0.0) {
        return std::vector<double>(input.size(), 0.0);
    }

    std::vector<double> normalized;
    for (double value : input) {
        normalized.push_back((value - mean) / stddev);
    }
    return normalized;
}

const std::vector<std::vector<double>>& TimeSeriesDataset::getData() const {
    return data;
}

const std::vector<int>& TimeSeriesDataset::getLabels() const {
    return labels;
}
double euclideanDistance(const std::vector<double>& a,
                         const std::vector<double>& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument(
            "La distance euclidienne exige deux series de meme longueur.");
    }

    double sum = 0.0;

    for (std::size_t i = 0; i < a.size(); ++i) {
        const double difference = a[i] - b[i];
        sum += difference * difference;
    }

    return std::sqrt(sum);
}
double dtw(const std::vector<double>& a,
           const std::vector<double>& b) {
    const std::size_t n = a.size();
    const std::size_t m = b.size();
    const double infinity = std::numeric_limits<double>::infinity();

    std::vector<std::vector<double>> costs(
        n + 1, std::vector<double>(m + 1, infinity));

    costs[0][0] = 0.0;

    for (std::size_t i = 1; i <= n; ++i) {
        for (std::size_t j = 1; j <= m; ++j) {
            const double difference = a[i - 1] - b[j - 1];
            const double localCost = difference * difference;

            const double bestPrevious = std::min({
                costs[i - 1][j],
                costs[i][j - 1],
                costs[i - 1][j - 1]
            });

            costs[i][j] = localCost + bestPrevious;
        }
    }

    return std::sqrt(costs[n][m]);
}