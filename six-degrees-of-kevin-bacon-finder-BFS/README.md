# Six Degrees of Kevin Bacon Finder

A C++ graph analytics engine that constructs a co-starring network from over 100,000 movie credit records and computes the shortest collaboration path between any two actors ("Six Degrees of Separation").

## Overview & Architecture
* **Graph Representation:** Models actors as vertices and shared film credits as weighted/labeled edges using hash-backed adjacency lists (`std::unordered_map`) for fast \(O(1)\) average neighbor lookups.
* **Shortest-Path Traversal:** Executes Breadth-First Search (BFS) with parent-pointer tracking to guarantee the minimum-hop path between source and target actors.
* **Dataset:** Parses structured movie-cast records derived from IMDb non-commercial title and principal credit datasets (`cleaned_movielist.txt`).

## Build & Usage

### Compile
```bash
make
```

### Run
Ensure `cleaned_movielist.txt` is in the working directory, then pass the query input and output file paths:
```bash
./main <input_file> <output_file>
```

### Input / Output Format
* **Input:** Space-separated actor pairs (underscores denote spaces in names):
  ```text
  Brad_Pitt Rachel_McAdams
  ```
* **Output:** Displays the shortest chain of co-actors and shared films, or `Not present` if either actor is missing or disconnected:
  ```text
  Brad_Pitt -(Fury:_Blood_Brothers)- David_Ayer -(The_Making_of_'End_of_Watch')- Jake_Gyllenhaal -(Southpaw:_Inside_the_Ring)- Rachel_McAdams
  ```
