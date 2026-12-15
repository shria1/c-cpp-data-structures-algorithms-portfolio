C++ Data Structures & Algorithms Portfolio

A collection of high-performance C/C++ command-line applications implementing custom data structures, graph traversal, and search algorithms from scratch to solve large-scale text indexing, constraint satisfaction, and pathfinding problems.

Projects


Project	Core Data Structures & Algorithms	Description
Text Frequency Analyzer
	Array of Sorted Linked Lists	Indexes large text corpora in a single pass to process batch frequency and word-length queries.
Constrained N-Queens Solver
	Explicit Stack, Backtracking Search	Solves N × N N-Queens puzzles initialized with pre-placed board constraints.
Lexicographical BST Range Search
	Binary Search Tree (BST), Recursive Traversal	Supports dynamic string insertions and lexicographical interval counting across text datasets.
AVL Range Query Engine
	Augmented Self-Balancing AVL Tree	Scales string range searching to 3M interleaved operations using subtree augmentation and \(O(\log n)\) pruning.
Six Degrees of Kevin Bacon Finder
	Adjacency List Graph, Breadth-First Search (BFS)	Parses 100,000+ IMDb film credits to compute the shortest co-starring path between actors.


Build Requirements

• Compiler: g++ (C++11 or newer)
• Build Tool: make
Each project directory contains its own Makefile, source code, and detailed usage instructions.