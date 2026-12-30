#include <cmath>
#include <iostream>
#include <string>

#include "Event.hpp"

static int failed = 0;

// Prints OK or FAIL for one test, and counts the failures.
static void check(const std::string &name, bool passed)
{
    if (passed)
    {
        std::cout << "OK    " << name << "\n";
    }
    else
    {
        std::cout << "FAIL  " << name << "\n";
        ++failed;
    }
}

// Two opposite 45.6 GeV muons must give M = 91.2 GeV.
static void testMass()
{
    Event ev;
    ev.mu1.E = 45.6;
    ev.mu1.px = 45.6;
    ev.mu2.E = 45.6;
    ev.mu2.px = -45.6;
    check("mass of two opposite muons", std::abs(invariantMass(ev) - 91.2) < 1e-9);
}

int main()
{
    testMass();

    std::cout << failed << " test(s) failed\n";
    return failed > 0;
}
