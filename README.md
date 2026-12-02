# Project Euler: Generalized & Optimized Solutions

A collection of high-performance C++ solutions to Project Euler challenges. Unlike standard solutions that solve for fixed constants, this repository focuses on generalized algorithms capable of handling dynamic inputs and large-scale cases. Problems 1–34 are currently solved.

## 🚀 Key Features

* **Generalized Logic:** Every solution in the main mode is written to handle dynamic inputs, allowing for calculations like the n’th prime, custom grid sizes, or variable digit lengths, rather than just the specific Project Euler target.
* **Performance Tracking:** Integrated time checks using `<chrono>` for every problem to ensure solutions stay within the "one-minute rule" (with outputs in microseconds, milliseconds, and seconds).
* **The helpers Namespace:** A centralized library of reusable mathematical utilities, including optimized prime sieves, palindrome checkers, greatest common divisor (GCD) calculators, and string-based large number arithmetic.
* **Test Mode:** A dedicated benchmarking framework (Benchmark.h) that allows for:
  * **Stress Testing:** Running a hardcoded solution multiple times to calculate the average execution time.
  * **Verification:** Quickly retrieving the standard Project Euler answer for a specific problem.
  * **Full Benchmark:** Benchmarking every problem in one go, with a run count picked per problem so each one takes roughly a second.

## 🛠 Project Structure

* **main.cpp:** The interactive CLI. A mode menu routes to normal mode (generalized solving), test mode (benchmarking one problem) or the full benchmark, using lookup tables of the solutions (`questions` and `tests`). It also has the `print_menu` / `print_separator` helpers that keep every menu line 97 characters wide.
* **answers.h:** Declarations of the dynamic, generalized solutions (`answers` namespace).
* **answers_test.h:** Declarations of the hardcoded versions of the solutions used by the benchmarker (`answers_for_testing` namespace).
* **q01_10.cpp, q11_20.cpp, q21_30.cpp, q31_q40.cpp:** The solutions themselves, both the generalized and the hardcoded versions, grouped in tens.
* **helpers.h / helpers.cpp:** The custom math and utility namespace.
* **Benchmark.h:** The timing and performance measurement engine.
* **test.h / test.cpp:** The `file_of_times` class, which decides how many runs each problem gets in the full benchmark, and `time_one_run`, which times a single run. `file_of_times` times the problems through main's `tests` table, so the problems are only listed once.
* **expected_run_times.txt:** The cache `file_of_times` reads and writes. Line 1 is the Unix time of the last update, then one run count per problem. It is generated automatically and is specific to the machine it was measured on.
* **names.txt:** Input data for problem 22.
* **pch.h / pch.cpp:** The precompiled header of standard library includes, force-included into every source file.

## ⚙️ Using the Program

Recommended: compile in Release mode, not Debug, so the timings mean something. From VS Code, use the **Build Release** or **Build Benchmark** task.

### Mode menu

The program starts here.

* `1`: normal mode.
* `2`: test mode.
* `3`: full benchmark.
* `0`: exit the program.

Any other number prints an error and shows the menu again.

### Normal mode

You stay in normal mode until you enter `0`.

* `1`–`34`: solve that problem. It asks for its own inputs (for example, problem 1 asks for the two numbers and the limit).
* `0`: return to the mode menu.

### Test mode

You stay in test mode until you enter `0`.

* `1`–`34`: benchmark that problem. Enter the number of runs: the program prints the Project Euler answer, does one warmup run, then prints the average time per run (microseconds, milliseconds and seconds) and the total time.
* `0`: return to the mode menu.

In normal and test mode, a number out of range or a letter prints a message and asks again.

### Full benchmark

Benchmarks every problem in one go. It first asks whether to update the expected run times: `y` re-measures every problem now and rewrites `expected_run_times.txt` (this calls `file_of_times::update_file()`), anything else uses the saved counts.

### How the full benchmark picks run counts

The first full benchmark of a session loads `expected_run_times.txt`. If the file is missing, malformed, has the wrong number of problems, or is older than 30 days, every problem is timed once and the file is rewritten. Each problem gets `1 second / time of one run` runs: at least 1, capped at 1,000,000.

The run counts come from a single cold run, so they are rough. Answer `y` at the start of the full benchmark (or delete `expected_run_times.txt`) to re-measure them, for example after a big speed-up or after adding a problem.

## ➕ Adding a Problem

1. Declare the generalized version in `answers.h` and the hardcoded version in `answers_test.h`.
2. Write both in the matching `qXX_YY.cpp` file.
3. In `main.cpp`, add the problem to the `questions` table and add its line to the `tests` table.

That is all: the full benchmark times new problems through the `tests` table, and the saved run times are re-measured automatically because the problem count changed.

## ⚠️ Benchmark Caveat

The hardcoded test versions use fixed inputs, so the optimizer can compute some of them at compile time. In the current Release build, problems 6 and 28 (both closed-form formulas) compile down to returning the answer directly, so their benchmark times only measure the function call. All other problems do their real work at runtime.
