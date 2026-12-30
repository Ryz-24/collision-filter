#pragma once

#include <string>
#include <vector>

#include "Event.hpp"

// Turns one CSV line into an Event. Returns false if the line is broken.
bool parseLine(const std::string& line, Event& ev);

// Reads the whole file, sharing the work between threads. The order of the
// events does not depend on the number of threads. Broken lines are not kept, only counted in skipped.
// Throws std::runtime_error if the file cannot be opened or has another header.
std::vector<Event> readCsv(const std::string& path, int threads, int& skipped);
