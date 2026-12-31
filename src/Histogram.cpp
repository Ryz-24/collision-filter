#include "Histogram.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

Histogram::Histogram(double low, double high, int bins)
    : low_(low), high_(high), width_((high - low) / bins), counts_(bins, 0) {}

void Histogram::fill(double value)
{
    if (value < low_ || value >= high_)
    {
        return; // outside the histogram
    }
    std::size_t bin = static_cast<std::size_t>((value - low_) / width_);
    if (bin >= counts_.size())
    {
        bin = counts_.size() - 1; // rounding right at the upper edge
    }
    ++counts_[bin];
}

void Histogram::print() const
{
    const int maxStars = 50;
    int biggest = *std::max_element(counts_.begin(), counts_.end());
    if (biggest == 0)
    {
        std::cout << "(no events)\n";
        return;
    }

    for (std::size_t i = 0; i < counts_.size(); ++i)
    {
        double from = low_ + static_cast<double>(i) * width_;
        int stars = counts_[i] * maxStars / biggest;
        std::cout << std::setw(5) << from << " - " << std::setw(5) << from + width_
                  << " GeV | " << std::setw(6) << counts_[i] << " | "
                  << std::string(static_cast<std::size_t>(stars), '*') << "\n";
    }
}
