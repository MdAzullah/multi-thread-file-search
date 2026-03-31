# Multi-threaded File Search Tool (C++)

##  Description
A C++ tool to search keywords across multiple files using multi-threading for faster performance.

##  Features
- Recursive directory traversal (C++17 filesystem)
- Single-thread vs Multi-thread comparison
- Thread-safe result handling using mutex
- Performance measurement using chrono

##  Tech Stack
- C++
- STL (thread, mutex, filesystem)

##  Output Example
- Files containing keyword
- Execution time comparison

##  Concepts Used
- Multithreading
- Synchronization (mutex)
- File I/O
- System-level optimization

##  How to Run
```bash
g++ -std=c++17 main.cpp -o search -pthread
./search
