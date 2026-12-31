# Mini particle-collision filter

A small C++17 program that reads real two-muon collision events from CERN,
applies cuts, calculates the invariant mass, and shows the Z boson peak near 91 GeV.

This is a learning project inspired by the triggers used at CERN. It is not a real trigger.

## Data

`Dimuon_DoubleMu.csv` (100,000 events, 14 MB) from
[CERN Open Data record 545](https://opendata.cern.ch/record/545).
Download it into the `data` folder:

```bash
mkdir -p data
curl -L -o data/Dimuon_DoubleMu.csv https://opendata.cern.ch/record/545/files/Dimuon_DoubleMu.csv
```

`data/sample.csv` holds the first 5 events, for quick tests.

## Build and run

Needs `g++` and `make` (on Ubuntu: `sudo apt install build-essential`).

```bash
make
./filter                   # full CERN file
./filter data/sample.csv   # another file
./filter data/Dimuon_DoubleMu.csv 4   # choose the number of threads (1 to 64)
```

Each run overwrites `selected.csv`.

## Tests

```bash
make test
```

This checks the mass formula, the limits of each cut, and that broken CSV lines are rejected.

## Formula

`M = sqrt(E^2 - px^2 - py^2 - pz^2)`, where `E`, `px`, `py` and `pz` are the sums of both muons.

The program first checks that two opposite 45.6 GeV muons give 91.2 GeV.

## Results

| Cut, in order | Events left |
|---|---|
| All events | 100000 |
| 1. Opposite charge | 100000 |
| 2. \|eta\| < 2.4 for both muons | 100000 |
| 3. pt > 20 GeV for both muons | 5917 |
| 4. 80 <= M < 100 GeV | 4727 |

The first two cuts remove nothing because every event in this file already passes them.
The histogram is highest between 91 and 92 GeV.

A second histogram shows all events from 2 to 12 GeV, before the cuts. It has clear peaks at
3.0-3.2 GeV (J/psi) and 9.4-9.6 GeV (Upsilon), and a small bump at 3.6-3.8 GeV, where the psi(2S) is expected.

Our mass is within 0.01 GeV of the file's `M` for 99,802 of the 100,000 events.
The input values are rounded to 4 decimals. This matters most when the energy is huge compared
with the mass, because M comes from subtracting two very large, almost equal numbers.

## Threads

Turning the CSV text into numbers takes much longer than the cuts, so the lines are shared between threads.
By default the program uses one thread per CPU core, at most 8.
The selected events are the same for any number of threads.

Median speed for reading + cuts in events per second, 7 runs each, on a computer with 12 CPU threads
using WSL. It varies between runs and computers:

| Threads | Project in the Linux folder (`~`) | Project in a Windows folder (`/mnt/c`) |
|---|---|---|
| 1 | about 215,000 | about 99,000 |
| 2 | about 373,000 | about 131,000 |
| 4 | about 546,000 | about 133,000 |
| 8 | about 659,000 | about 144,000 |

With 8 threads the program is about 3.1 times faster than with 1 in the Linux folder, but only
about 1.5 times faster in the Windows folder. The threads share only the parsing. One thread still
reads the lines from the file, and that is much slower when WSL reads from a Windows folder.

## Files

```
src/       the .cpp files (the code)
include/   the .hpp files (the declarations)
data/      sample.csv, broken.csv (lines with invalid numbers), and the CERN file you download
tests/     tests.cpp, run by make test
Makefile   builds the program and the tests
```

| File | Job |
|---|---|
| `Particle.hpp` | One muon |
| `Event` | Two muons and the invariant mass |
| `CsvReader` | Reads the CSV file, using threads |
| `Filter` | The four cuts and their counts |
| `Histogram` | Text histogram |
| `main.cpp` | Runs everything, saves `selected.csv`, measures speed |
| `tests.cpp` | Tests the mass formula, the cuts and the CSV reader |

## Credits

Built with help from Claude, an AI assistant, which wrote much of the code.
Data: CMS collaboration, CERN Open Data Portal.
