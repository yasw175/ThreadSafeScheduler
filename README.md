# C++ Multi-Threaded Task Scheduler

A high-performance, thread-safe task scheduler implemented in C++11. This project demonstrates core Operating Systems concepts including thread pooling, synchronization primitives, and type-erasure.

## 🚀 Features
- **Thread Pool Pattern:** Efficiently reuses a fixed set of threads to minimize overhead.
- **Type Erasure:** Uses `std::function` to support any callable task (functions, functors, lambdas).
- **Thread Safety:** Utilizes `std::mutex` and `std::unique_lock` to prevent race conditions.
- **Efficient Waiting:** Implements `std::condition_variable` to ensure 0% CPU usage when the queue is empty.

## 🛠️ Technical Concepts Used
- **RAII:** Resource Acquisition Is Initialization for safe locking.
- **Move Semantics:** Optimized task handling using `std::move`.
- **Lambda Closures:** Capturing state to pass complex data between threads.

## 🔨 How to Build
To compile the project, use a C++11 compliant compiler with pthread support:
```bash
g++ -std=c++11 -pthread src/main.cpp -o scheduler
./scheduler