#include <cmath>
#include <iostream>
#include <string>

#include "CsvReader.hpp"
#include "Event.hpp"
#include "Filter.hpp"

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

static void testCharge()
{
    Event ev;
    ev.mu1.Q = 1;
    ev.mu2.Q = -1;
    check("charge: +1 and -1 pass", passCharge(ev));
    ev.mu2.Q = 1;
    check("charge: +1 and +1 fail", !passCharge(ev));
    ev.mu1.Q = -1;
    ev.mu2.Q = -1;
    check("charge: -1 and -1 fail", !passCharge(ev));
}

// Builds an event with these two eta values and runs the eta cut.
static bool etaResult(double eta1, double eta2)
{
    Event ev;
    ev.mu1.eta = eta1;
    ev.mu2.eta = eta2;
    return passEta(ev);
}

static void testEta()
{
    check("eta: 2.3 and -2.3 pass", etaResult(2.3, -2.3));
    check("eta: exactly 2.4 fails", !etaResult(2.4, 2.4));
    check("eta: only the first is good, fails", !etaResult(0.0, -2.5));
    check("eta: only the second is good, fails", !etaResult(-2.5, 0.0));
}

// Builds an event with these two pt values and runs the pt cut.
static bool ptResult(double pt1, double pt2)
{
    Event ev;
    ev.mu1.pt = pt1;
    ev.mu2.pt = pt2;
    return passPt(ev);
}

static void testPt()
{
    check("pt: 20.1 and 20.1 pass", ptResult(20.1, 20.1));
    check("pt: exactly 20 fails", !ptResult(20.0, 20.0));
    check("pt: 19.9 and 19.9 fail", !ptResult(19.9, 19.9));
    check("pt: only the first is strong, fails", !ptResult(50.0, 5.0));
    check("pt: only the second is strong, fails", !ptResult(5.0, 50.0));
}

static void testMassWindow()
{
    check("mass window: 79.9 fails", !passMass(79.9));
    check("mass window: exactly 80 passes", passMass(80.0));
    check("mass window: 91.2 passes", passMass(91.2));
    check("mass window: 99.9 passes", passMass(99.9));
    check("mass window: exactly 100 fails", !passMass(100.0));
}

// Builds a CSV line with this E and Q for the first muon, and tries to read it.
static bool lineResult(const std::string &E, const std::string &Q)
{
    Event ev;
    std::string line = "1,2,G," + E + ",1,1,1,1,1,1," + Q +
                       ",G,9.5,1,1,1,1,1,1,1,17.5";
    return parseLine(line, ev);
}

static void testBrokenLines()
{
    check("line: good line is read", lineResult("9.5", "-1"));
    check("line: E = 9.5abc is rejected", !lineResult("9.5abc", "-1"));
    check("line: E = nan is rejected", !lineResult("nan", "-1"));
    check("line: E = inf is rejected", !lineResult("inf", "-1"));
    check("line: empty E is rejected", !lineResult("", "-1"));
    check("line: Q = -1abc is rejected", !lineResult("9.5", "-1abc"));

    Event ev;
    check("line: missing columns are rejected", !parseLine("1,2,G,9.5", ev));
}

int main()
{
    testMass();
    testCharge();
    testEta();
    testPt();
    testMassWindow();
    testBrokenLines();

    std::cout << failed << " test(s) failed\n";
    return failed > 0;
}
