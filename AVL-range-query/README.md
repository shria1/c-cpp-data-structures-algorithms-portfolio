# AVL Range Query Engine

A high-throughput C++ indexing engine built on an **augmented self-balancing AVL tree**, engineered to handle millions of dynamic insertions and range-count queries within strict latency budgets.

## Overview & Architecture
Standard Binary Search Trees degrade to \(O(n)\) on skewed data, and naive range traversals visit every node inside the target interval. This engine solves both bottlenecks:
* **Self-Balancing AVL Rotations:** Tracks node heights and balance factors on every insertion, performing single (LL, RR) and double (LR, RL) rotations to guarantee \(O(\log n)\) tree height.
* **Subtree Size Augmentation:** Each node maintains a count of its descendants, updated dynamically during insertion and rotation operations.
* **\(O(\log n)\) Range Counting:** Prunes branches outside `[low, high]` and adds entire interior subtree counts in \(O(1)\) time without traversing child nodes.

## Build & Usage

### Compile
```bash
make
```

### Run
```bash
./range_search <input_file> <output_file>
```

### Input / Output Format
Supports insertion (`i <key>`) and inclusive range count (`r <low> <high>`) operations:
* **Input:**
  ```text
  i 30
  i 70
  i 50
  r 10 60
  ```
* **Output:**
  ```text
  2
  ```
