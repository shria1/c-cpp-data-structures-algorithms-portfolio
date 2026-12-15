Lexicographical BST Range Search

A C++ command-line indexing tool built from scratch using a custom Binary Search Tree (BST) to support dynamic string insertions and lexicographical range-count queries.

Overview & Architecture

Implemented without relying on built-in C++ associative containers (std::set or std::map), this engine manages dynamic text records through recursive tree operations:
• Duplicate-Free Lexicographical Insertion: Inserts unique string keys according to standard lexicographical ordering (std::string comparisons), ignoring duplicate entries so every indexed word appears once.
• Recursive Range Traversal: Evaluates inclusive interval queries [STRING1, STRING2] via bounded recursive traversal, counting all stored strings where STRING1 <= key <= STRING2 while skipping branches that fall outside the query bounds.
• Custom Memory & Node Management: Manages tree nodes, pointers, and recursive traversal directly in C++.

Build & Usage


Compile

bash
make
Use code with caution.
This compiles the source files and generates the main executable.

Run

Pass an input operations file and an output file path:
bash
./main <input_file> <output_file>
Use code with caution.

Input / Output Format

Each line in <input_file> specifies either a string insertion (i <STRING>) or an inclusive lexicographical range count (r <STRING1> <STRING2>):
• Input:text
i aani
i aardwolf
r c d
i niloofar
r na ub
Use code with caution.
• Output:text
0
1
Use code with caution.