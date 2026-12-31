# Task Prioritization Engine

A C++17 priority queue, built from scratch as a binary max-heap, with a small simulation that handles system signals from most to least urgent.

## Highlights

- **Custom heap:** `push` and `pop` use my own up-heap and down-heap steps and take O(log n) time. Reading the top item takes O(1).
- **Template:** the element type, the container and the comparison can each be changed.
- **Tested:** GoogleTest tests for size and ordering, including 10,000 random priorities.
- **Automated:** one script builds and tests the project, and GitHub Actions runs it on each push to `main`.

## Overview

Each `Signal` has a name, a priority, a type (hardware interrupt or background task) and a processing time in seconds. A higher priority number is more urgent.

The demo loads four signals, then handles them one at a time. It marks priorities above 7 as `[CRITICAL]` and pauses for each signal's processing time to simulate the work.

## Getting started

### Prerequisites

- Linux or WSL
- G++ with C++17 support
- CMake 3.24 or later
- GoogleTest

On Ubuntu:

```bash
sudo apt-get install g++ cmake libgtest-dev
```

### Build and test

```bash
git clone https://github.com/benjaminwoodruff1/task-scheduler.git
cd task-scheduler
./tests/run_all.sh
```

This deletes `build/`, builds the project and runs the tests. It stops at the first failure.

### Run the demo

After building:

```bash
./build/bin/scheduler_bin
```

## Project structure

- `include/PriorityQueue.h`: the `PriorityQueue` template and the `Signal` struct
- `src/main.cpp`: the simulation
- `tests/GTests.cpp`: unit tests
- `tests/run_all.sh`: build and test script

## Limitations

- All signals are loaded before processing starts. Nothing arrives or interrupts while the simulation runs.
- This is not a real-time system. The delays only simulate work.
- Signals with equal priority are not guaranteed to come out in the order they were added.
- The signal type is stored but does not affect the order.
- Not thread-safe.

## Author

Built by **Benjamin Woodruff**.

## License

MIT. See [LICENSE](LICENSE.txt).
