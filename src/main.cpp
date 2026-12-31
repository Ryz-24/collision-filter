#include <algorithm>
#include <chrono>
#include <cmath>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "CsvReader.hpp"
#include "Event.hpp"
#include "Filter.hpp"
#include "Histogram.hpp"

// Two opposite 45.6 GeV muons must give M = 91.2 GeV.
static bool massTest()
{
    Event ev;
    ev.mu1.E = 45.6;
    ev.mu1.px = 45.6;
    ev.mu2.E = 45.6;
    ev.mu2.px = -45.6;
    return std::abs(invariantMass(ev) - 91.2) < 1e-9;
}

// Compares our M with the M written in the CERN file.
static void printMassCheck(const std::vector<Event> &events)
{
    int close = 0;
    double worst = 0.0;
    for (const Event &ev : events)
    {
        double diff = std::abs(invariantMass(ev) - ev.fileM);
        if (diff < 0.01)
            ++close;
        worst = std::max(worst, diff);
    }
    std::cout << "Our M within 0.01 GeV of the file: " << close << " of "
              << events.size() << " (largest difference " << worst << " GeV)\n";
}

static void writeSelected(const std::string &path, const std::vector<Event> &events)
{
    std::ofstream file(path);
    file << "Run,Event,pt1,eta1,phi1,Q1,pt2,eta2,phi2,Q2,M\n";
    for (const Event &ev : events)
    {
        file << ev.run << ',' << ev.number << ','
             << ev.mu1.pt << ',' << ev.mu1.eta << ',' << ev.mu1.phi << ',' << ev.mu1.Q << ','
             << ev.mu2.pt << ',' << ev.mu2.eta << ',' << ev.mu2.phi << ',' << ev.mu2.Q << ','
             << invariantMass(ev) << '\n';
    }
    file.close();
    if (!file)
    {
        throw std::runtime_error("Cannot write file: " + path);
    }
}

static double secondsSince(std::chrono::steady_clock::time_point start)
{
    std::chrono::duration<double> time = std::chrono::steady_clock::now() - start;
    return time.count();
}

// Reads the thread count given by the user. It must be from 1 to 64.
static int parseThreads(const std::string &text)
{
    int threads = 0;
    try
    {
        std::size_t used = 0;
        threads = std::stoi(text, &used);
        if (used != text.size())
            threads = 0; // extra text, such as "4x"
    }
    catch (const std::exception &)
    {
        threads = 0;
    }
    if (threads < 1 || threads > 64)
    {
        throw std::runtime_error("Threads must be a number from 1 to 64");
    }
    return threads;
}

static void run(const std::string &path, int threads)
{
    if (!massTest())
    {
        throw std::runtime_error("Mass test failed: expected 91.2 GeV");
    }
    std::cout << "Mass test (91.2 GeV): OK\n";

    // 1. Read
    int skipped = 0;
    auto readStart = std::chrono::steady_clock::now();
    std::vector<Event> events = readCsv(path, threads, skipped);
    double readTime = secondsSince(readStart);
    std::cout << "Read " << events.size() << " events, skipped " << skipped << " bad lines, using "
              << threads << " thread(s)\n";
    printMassCheck(events);

    // 2. Filter
    CutCounts counts;
    std::vector<Event> selected;
    auto filterStart = std::chrono::steady_clock::now();
    for (const Event &ev : events)
    {
        if (passAllCuts(ev, counts))
        {
            selected.push_back(ev);
        }
    }
    double filterTime = secondsSince(filterStart);

    std::cout << "\nEvents left after each cut\n"
              << "  All events          " << counts.total << "\n"
              << "  1. Opposite charge  " << counts.charge << "\n"
              << "  2. |eta| < 2.4      " << counts.eta << "\n"
              << "  3. pt > 20 GeV      " << counts.pt << "\n"
              << "  4. 80 <= M < 100    " << counts.mass << "\n";

    // 3. Histogram, one bin per GeV
    Histogram histogram(80.0, 100.0, 20);
    for (const Event &ev : selected)
    {
        histogram.fill(invariantMass(ev));
    }
    std::cout << "\nInvariant mass of the selected events\n";
    histogram.print();

    // All events, before the cuts, at low mass
    Histogram lowMass(2.0, 12.0, 50);
    for (const Event &ev : events)
    {
        lowMass.fill(invariantMass(ev));
    }
    std::cout << "\nInvariant mass of all events, 2 to 12 GeV\n";
    lowMass.print();

    // 4. Save
    writeSelected("selected.csv", selected);
    std::cout << "\nSaved " << selected.size() << " events to selected.csv\n";

    // 5. Speed
    double count = static_cast<double>(events.size());
    std::cout << "Speed, reading + cuts: "
              << static_cast<long long>(count / (readTime + filterTime)) << " events/s\n"
              << "Speed, cuts only:      "
              << static_cast<long long>(count / filterTime) << " events/s\n";
}

int main(int argc, char *argv[])
{
    std::string path = "data/Dimuon_DoubleMu.csv";
    if (argc > 1)
    {
        path = argv[1];
    }

    try
    {
        // Default: one thread per CPU core, at most 8.
        int cores = static_cast<int>(std::thread::hardware_concurrency());
        int threads = std::clamp(cores, 1, 8);
        if (argc > 2)
        {
            threads = parseThreads(argv[2]);
        }
        run(path, threads);
    }
    catch (const std::exception &error)
    {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
