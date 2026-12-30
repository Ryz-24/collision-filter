#pragma once

#include "Event.hpp"

// How many events are left after each cut.
struct CutCounts {
    int total = 0;
    int charge = 0;
    int eta = 0;
    int pt = 0;
    int mass = 0;
};

bool passCharge(const Event& ev);
bool passEta(const Event& ev);
bool passPt(const Event& ev);
bool passMass(double m);

// Applies the four cuts in order and updates the counts.
// Returns true only if the event passes all of them.
bool passAllCuts(const Event& ev, CutCounts& counts);
