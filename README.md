# Pattern matching with suffix trees and suffix arrays

C++ implementations of a **suffix tree** and a **suffix array**, used to find patterns in a DNA text read from FASTA files. For every pattern the program reports whether it occurs, how many times and where, along with the run time of each step and the peak memory use, so the two index structures can be compared.

| Structure | Operations timed |
|---|---|
| Suffix tree | presence check O(n), count and all occurrences O(n + k) |
| Suffix array | binary-search lookups O(n log m) |

Homework 2 for **CS 481 Bioinformatics Algorithms**, Bilkent University, Spring 2024.

## Files

| File | Contents |
|---|---|
| `suffix_tree.cpp`, `suffix_tree.h` | Suffix tree (children in a hash map, positions stored at the nodes) |
| `suffix_array.cpp`, `suffix_array.h` | Suffix array construction and search |
| `pattern_matching.cpp` | Command-line program: reads the FASTA files, runs both structures, prints timings and memory |
| `suffix_tree_test.cpp`, `suffix_array_test.cpp` | Small tests for each structure |
| `text.fasta`, `patterns.fasta` | Example input |

## Running

```bash
make                 # g++ -std=c++17 -O3
./pattern_matching -t text.fasta -p patterns.fasta
```
