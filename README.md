# CS F411 Project: Rod Cutting

**Team:** Miko Lemecha, Artyom Kesler  
**Language & Version:** C++17 (tested with `g++ 16.2.0`, C++ Standard Library only)

## How to Compile & Run

**Compile:**
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic rod_cutting.cpp -o rod_cutting
```

**Run:**
```bash
./rod_cutting          # Linux / macOS
.\rod_cutting.exe      # Windows
```

## Input Format

* **Built-in tests & benchmarks (default):** Run `./rod_cutting` with no arguments.
* **Command-line input:** `./rod_cutting <n> <p1> <p2> ... <pn>` where `n` is the rod length and `p1 ... pn` are `n` space-separated integer prices (`p[i]` = price of piece length `i`).
* **Interactive input:** Run `./rod_cutting --custom` and enter `n` followed by `n` space-separated integer prices when prompted.

## Sample Command & Execution

**Command:**
```bash
./rod_cutting 5 2 5 7 8 10
```

**Output:**
```text
Custom CLI Input
  n = 5, prices = [2, 5, 7, 8, 10]
  Direct recursive rev : 12 (matches DP)
  DP max revenue       : 12
  DP cutting plan      : [1, 2, 2]
  DP plan verified     : PASS (length sum = 5, revenue sum = 12)
  Greedy revenue       : 12 (matches optimal)
```