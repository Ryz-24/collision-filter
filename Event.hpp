#pragma once

#include "Particle.hpp"

struct Event {
    long long run = 0;
    long long number = 0;
    Particle mu1;
    Particle mu2;
    double fileM = 0.0;  // the M written in the CERN file, used only to check ours
};

// Invariant mass of the two muons, in GeV.
double invariantMass(const Event& ev);
