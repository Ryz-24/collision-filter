#pragma once

#include <vector>

// Counts values in equal bins between low and high.
class Histogram {
public:
    Histogram(double low, double high, int bins);

    void fill(double value);
    void print() const;

private:
    double low_;
    double high_;
    double width_;
    std::vector<int> counts_;
};
