#include "Filter.hpp"

#include <cmath>

bool passCharge(const Event &ev)
{
    return ev.mu1.Q * ev.mu2.Q < 0;
}

bool passEta(const Event &ev)
{
    return std::abs(ev.mu1.eta) < 2.4 && std::abs(ev.mu2.eta) < 2.4;
}

bool passPt(const Event &ev)
{
    return ev.mu1.pt > 20.0 && ev.mu2.pt > 20.0;
}

bool passMass(double m)
{
    return m >= 80.0 && m < 100.0;
}

bool passAllCuts(const Event &ev, CutCounts &counts)
{
    ++counts.total;

    if (!passCharge(ev))
        return false;
    ++counts.charge;

    if (!passEta(ev))
        return false;
    ++counts.eta;

    if (!passPt(ev))
        return false;
    ++counts.pt;

    if (!passMass(invariantMass(ev)))
        return false;
    ++counts.mass;

    return true;
}
