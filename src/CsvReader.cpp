#include "CsvReader.hpp"

#include <algorithm>
#include <fstream>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <utility>
#include <cmath>

static const std::string HEADER =
    "Run,Event,type1,E1,px1,py1,pz1,pt1,eta1,phi1,Q1,"
    "type2,E2,px2,py2,pz2,pt2,eta2,phi2,Q2,M";

static const std::size_t COLUMNS = 21;

// Files made on Windows end each line with an extra '\r'.
static void removeCarriageReturn(std::string &line)
{
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
}

// Turns text into a number. Throws if any part of the text is not valid.
static double toDouble(const std::string &text)
{
    std::size_t used = 0;
    double value = std::stod(text, &used);
    if (used != text.size() || !std::isfinite(value))
    {
        throw std::invalid_argument("Not a valid number: " + text);
    }
    return value;
}

// Same as toDouble, but for whole numbers.
static int toInt(const std::string &text)
{
    std::size_t used = 0;
    int value = std::stoi(text, &used);
    if (used != text.size())
    {
        throw std::invalid_argument("Invalid integer: " + text);
    }
    return value;
}

// Reads one muon. "first" is the column number of its E.
static Particle readMuon(const std::vector<std::string> &col, std::size_t first)
{
    Particle mu;
    mu.E = toDouble(col[first]);
    mu.px = toDouble(col[first + 1]);
    mu.py = toDouble(col[first + 2]);
    mu.pz = toDouble(col[first + 3]);
    mu.pt = toDouble(col[first + 4]);
    mu.eta = toDouble(col[first + 5]);
    mu.phi = toDouble(col[first + 6]);
    mu.Q = toInt(col[first + 7]);
    return mu;
}

bool parseLine(const std::string &line, Event &ev)
{
    std::vector<std::string> col;
    std::stringstream stream(line);
    std::string text;
    while (std::getline(stream, text, ','))
    {
        col.push_back(text);
    }
    if (col.size() != COLUMNS)
    {
        return false;
    }

    try
    {
        ev.run = std::stoll(col[0]);
        ev.number = std::stoll(col[1]);
        ev.mu1 = readMuon(col, 3);  // column 2 is type1
        ev.mu2 = readMuon(col, 12); // column 11 is type2
        ev.fileM = toDouble(col[20]);
    }
    catch (const std::exception &)
    {
        return false; // some text was not a number
    }
    return true;
}

// What one thread produces.
struct Part
{
    std::vector<Event> events;
    int skipped = 0;
};

// The work of one thread: parse the lines from begin up to (not including) end.
static void parseLines(const std::vector<std::string> &lines,
                       std::size_t begin, std::size_t end, Part &result)
{
    Part part;
    for (std::size_t i = begin; i < end; ++i)
    {
        Event ev;
        if (parseLine(lines[i], ev))
        {
            part.events.push_back(ev);
        }
        else
        {
            ++part.skipped;
        }
    }
    result = std::move(part);
}

std::vector<Event> readCsv(const std::string &path, int threads, int &skipped)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::string line;
    std::getline(file, line);
    removeCarriageReturn(line);
    if (line != HEADER)
    {
        throw std::runtime_error("Unexpected header in: " + path);
    }

    // 1. Read all lines. Only one thread can read the file.
    std::vector<std::string> lines;
    while (std::getline(file, line))
    {
        removeCarriageReturn(line);
        lines.push_back(line);
    }

    // 2. Each thread parses its own block of lines and fills its own Part.
    std::size_t workers = static_cast<std::size_t>(std::max(1, threads));
    std::vector<Part> parts(workers);
    std::vector<std::thread> pool;
    for (std::size_t i = 0; i < workers; ++i)
    {
        std::size_t begin = lines.size() * i / workers;
        std::size_t end = lines.size() * (i + 1) / workers;
        pool.emplace_back(parseLines, std::cref(lines), begin, end, std::ref(parts[i]));
    }
    for (std::thread &t : pool)
    {
        t.join(); // wait for this thread to finish
    }

    // 3. Join the parts in order.
    std::vector<Event> events;
    events.reserve(lines.size());
    skipped = 0;
    for (const Part &part : parts)
    {
        events.insert(events.end(), part.events.begin(), part.events.end());
        skipped += part.skipped;
    }
    return events;
}
