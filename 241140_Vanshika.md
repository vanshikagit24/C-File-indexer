# Memory-Efficient Versioned File Indexer

## Overview
This project implements a memory-efficient versioned file indexer that processes large text files incrementally using a fixed-size buffer. It supports multiple analytical queries including word counts, top-K frequent words, and frequency differences between two file versions. 

## Design Architecture
The system is built using Object-Oriented C++ and consists of the following core classes:
* **ReadFileBuffer**: Handles buffered file reading, ensuring the entire file is never loaded into memory at once.
* **Tokenizer**: Processes chunks of text, extracts alphanumeric words, and converts them to lowercase for case-insensitive matching.
* **VersionedIndex**: Maintains the word-level frequency map for a specific file version.
* **Query**: An abstract base class demonstrating runtime polymorphism, extended by the `WordCount`, `TopKQuery`, and `DiffQuery` classes.

## Advanced C++ Features Demonstrated
* **Inheritance & Polymorphism**: Implemented via the `Query` base class and its virtual `execute()` method.
* **Function Overloading**: The `addWord` function in `VersionedIndex` is overloaded to handle different parameter lists.
* **Templates**: A generic `MinHeapCompare` struct is used to manage the priority queue data types in the Top-K query.
* **Exception Handling**: `try`, `catch`, and `throw` blocks are utilized for robust error management regarding file validation and buffer constraints.

## Compilation Instructions
Compile the program using `g++` with C++11 standard and O2 optimization for efficient processing:
```bash
g++ -std=c++11 -O2 -o analyzer 241140_Vanshika.cpp
```
## Command-Line Usage Examples

The following examples demonstrate how to run the different supported queries from the command line. The program will output the allocated buffer size, the version name, the query result, and the execution time.

### 1. Word Count Query (Single Version)
Calculates the frequency of a specific word in a dataset. Word matching is completely case-insensitive.
```bash
./analyzer --file dataset_v1.txt --version v1 --buffer 512 --query word --word error
```
### 2. Top-K Query (Single Version)
Displays the top K most frequent words in a specific version, sorted in descending order of their frequency.
```bash
./analyzer --file dataset_v1.txt --version v1 --buffer 512 --query top --top 10
```
### 3. Difference Query (Two Versions)
Computes the frequency difference of a specific word between two distinct file versions .
```bash
./analyzer --file1 dataset_v1.txt --version1 v1 --file2 dataset_v2.txt --version2 v2 --buffer 512 --query diff --word error
```

