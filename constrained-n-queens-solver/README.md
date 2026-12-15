# Constrained N-Queens Solver

A C++ constraint-satisfaction solver that generalizes the classic \(N\)-Queens puzzle to support boards with pre-placed queens, finding valid non-attacking placements for all remaining queens.

## Overview & Architecture
* **Iterative Stack-Based Backtracking:** Replaces deep call-stack recursion with an explicit `std::stack` storing partial board states, enabling controlled state exploration and backtracking when dead ends occur.
* **1-Indexed Coordinate System:** Models an \(N \times N\) chessboard using `(column, row)` coordinates starting at `(1, 1)`.
* **Conflict Pruning:** Validates row, column, and diagonal constraints prior to pushing new candidate states onto the stack, pruning invalid branches early.

## Build & Usage

### Compile
```bash
make
```

### Run
```bash
./nqueens <input_file> <output_file>
```

### Input / Output Format
* **Input:** Each line begins with the board dimension \(N\), followed by the `(x, y)` coordinates of pre-placed queens:
  ```text
  4 1 2
  8 1 1 2 5
  ```
* **Output:** Outputs a valid sorted list of `(x, y)` coordinates for all $N$ queens on the board, or `No solution` if the initial constraints cannot be satisfied.
