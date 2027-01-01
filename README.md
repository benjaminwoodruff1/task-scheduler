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

## Performance

`push` and `pop` are O(log n). I checked this by counting how many times the queue compares two signals, using a comparator that counts its own calls. Counts do not depend on the computer's speed.

![Comparisons per item for push and pop as the queue grows from 1,000 to 1,000,000 items](docs/complexity.svg)

| Items (N) | Comparisons per push | Comparisons per pop |
| ---: | ---: | ---: |
| 1,000 | 8.0 | 14.5 |
| 10,000 | 11.4 | 21.2 |
| 100,000 | 14.7 | 27.9 |
| 1,000,000 | 18.0 | 34.4 |

- Making the queue 10 times bigger adds about 3.3 levels to the heap (log₂ 10), so push costs about 3.3 more comparisons.
- Pop makes up to two comparisons per level instead of one, so it costs about twice as much.
- Items were pushed in ascending order, so every new item climbs to the top. This is the worst case for push.
- This measures comparisons, not running time.

To reproduce, after building:

```bash
./build/bin/complexity_bin
```

## Project structure

- `include/PriorityQueue.h`: the `PriorityQueue` template and the `Signal` struct
- `src/main.cpp`: the simulation
- `tests/GTests.cpp`: unit tests
- `tests/run_all.sh`: build and test script
- `bench/complexity.cpp`: counts comparisons as the queue grows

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
