# Student Final Grade Calculator

## Overview

A C++17 application for calculating student final grades, sorting students, and separating them into passing and failing groups.

The application supports three STL containers:
- `std::vector`
- `std::list`
- `std::deque`

Users can choose between two student-splitting strategies.

## Features

- Manual student input.
- Random student generation.
- Reading student records from a text file.
- Final grade calculation using weighted average and median.
- Sorting students by surname and name.
- Selection of vector, list, or deque.
- Copy-based and move-based student splitting.
- Saving passing and failing students to separate files.
- Benchmarking container performance with large datasets.

## Grade Calculation

The final grade is calculated using:

**Average:**

`0.4 × Homework Average + 0.6 × Exam Grade`

**Median:**

`0.4 × Homework Median + 0.6 × Exam Grade`

A student passes when the final average is at least 5.0.

## Splitting Strategies

### Strategy 1: Copy

- Keeps the original student container unchanged.
- Creates separate passing and failing containers.
- Copies students into the corresponding containers.

### Strategy 2: Move

- Moves failing students into a separate container.
- Removes failing students from the original container.
- Leaves only passing students in the original container.
- Calls `shrink_to_fit()` for vectors after removal.

## Building the Project

### Requirements

- C++17-compatible compiler.
- GNU Make for the Makefile build.
- CMake 3.15 or later for the CMake build.

### Build using Make

From the project directory, run:

```bash
make
```

Run the application:

```bash
./studentgradecalculator
```

Clean generated executables:

```bash
make clean
```

### Build using CMake

```bash
cmake -S . -B build
cmake --build build
```

Run the executable:

```bash
./build/studentgradecalculator
```

## Benchmark Results

The recorded end-to-end benchmark results for 1,000 to 1,000,000 students were:

| Students | Vector (s) | List (s) | Deque (s) |
|---:|---:|---:|---:|
| 1,000 | 0.00528 | 0.00297 | 0.00435 |
| 10,000 | 0.04564 | 0.02703 | 0.04487 |
| 100,000 | 0.49749 | 0.28254 | 0.48231 |
| 1,000,000 | 5.65701 | 3.05251 | 5.59538 |

In these recorded tests, `std::list` had the lowest total processing time.

The measurements include file reading, sorting, classification, and writing output files. They are end-to-end timings and may vary between runs and computers.

The 10-million-student test was recorded for vector and deque only; a comparable list result was not available.

## Testing

The main application was tested with all three containers and both splitting strategies using a five-student dataset containing four passing students and one failing student.

All six container/strategy combinations produced the expected passing and failing counts.

## Project Structure

- `main.cpp` — application menu and user interaction.
- `person.h`, `person.cpp` — student class and grade calculations.
- `studentprocessor.h`, `studentprocessor.cpp` — file processing, sorting, splitting, and output.
- `benchmark.cpp` — dataset generation.
- `datasetgenerator.h`, `datasetgenerator.cpp` — dataset generator.
- `containerbenchmark.cpp` — container performance tests.
- `performance.cpp` — vector pipeline performance test.
- `benchmark_results.txt` — recorded benchmark results.
- `Makefile` — Unix build instructions.
- `CMakeLists.txt` — cross-platform CMake configuration.

## Version History

- **v0.1** — Initial grade calculator.
- **v1.0** — Student processing, container selection, splitting strategies, and performance evaluation.
