#include "Event.hpp"

#include <cmath>

double invariantMass(const Event &ev)
{
    double E = ev.mu1.E + ev.mu2.E;
    double px = ev.mu1.px + ev.mu2.px;
    double py = ev.mu1.py + ev.mu2.py;
    double pz = ev.mu1.pz + ev.mu2.pz;

    double m2 = E * E - px * px - py * py - pz * pz;

    // Rounding can make m2 slightly negative, and sqrt of that is not a number.
    if (m2 < 0.0)
    {
        return 0.0;
    }
    return std::sqrt(m2);
}
