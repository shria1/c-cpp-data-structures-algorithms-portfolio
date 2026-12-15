# Text Frequency Analyzer

A C++ command-line utility designed to index massive text corpora and rapidly answer batch queries for the \(k\)-th most frequent word of a specified length \(l\).

## Overview & Architecture
Rather than scanning raw text files repeatedly per query, the engine parses the corpus in a single pass and organizes unique words into an **array of sorted linked lists** indexed by word length:
* **Length Indexing (\(O(1)\) Lookup):** An array buckets words by character length, immediately narrowing the search space for any length-\(l\) query.
* **Frequency & Lexicographical Ordering:** Each bucket maintains a linked list sorted in descending order of occurrence count, breaking ties lexicographically.
* **Batch Query Execution:** Once indexed in memory, batch queries execute via direct list traversal without disk I/O overhead.

## Build & Usage

### Compile
```bash
make
```

### Run
Pass an input query file and an output destination path:
```bash
./bard <input_file> <output_file>
```

### Input / Output Format
Each line in `<input_file>` specifies two integers: `<length> <rank>` (0-indexed).
* **Input:**
  ```text
  5 0
  4 2
  12 99
  ```
* **Output:** Prints the matching word for each query, or `-` if no word exists at that length and rank.
