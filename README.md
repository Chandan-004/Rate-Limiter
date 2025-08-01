# C++ Rate Limiter


An effective and modular **Rate Limiter** built in **C++** is meant to control the flow of requests using programmable methods like Token Bucket, Fixed Window, and Sliding Window Log.

This project is a great way to learn Low-Level Design (LLD) with C++ because it shows how to use Object-Oriented Design Principles, Smart Pointers, and Clean Code Architecture in a real-world setting.

---

## Features

- **Pluggable Strategy Architecture** using the Strategy Pattern
- **Modular Codebase** with clean separation of concerns
- **Supports Global & Per-User Limiting**
- **Configurable** rate and capacity for each strategy
- **Lightweight System Simulation** in pure C++ (no frameworks, no Docker)
- Designed for learning **Low-Level Design (LLD)** with focus on clean architecture

---

---

##  TODO
- Add **unit tests** for each rate limiter strategy

---

---
## UML Diagram

- [UML Architecture](Assets/uml_diagram.jpg)

---

---

## Design Principles & Concepts Used


- **OOP Principles**: Encapsulation, Abstraction, Inheritance, Polymorphism
- **Design Patterns**: Strategy, Factory (light usage)
- **Smart Pointers**: `std::unique_ptr` for memory safety
- **Enums & Abstractions** for strategy selection
- **Thread-safety (basic)**: Introduced via `std::mutex` to ensure correctness

---

## Project Structure


RateLimiter/
├── Algorithms/
│ ├── IRateLimiter.hpp
│ ├── TokenBucketStrategy.hpp
│ ├── FixedWindowStrategy.hpp
│ └── SlidingWindowLogStrategy.hpp
├── Controller/
│ └── RateLimiterController.hpp
├── Factory/
│ └── RateLimiterFactory.hpp
├── Enums/
│ └── RateLimiterType.hpp
├── Assets/
│   └── uml_diagram.jpg             
├── main.cpp
└── README.md

---

## How to Run

### Prerequisites
- C++17 compatible compiler (e.g., `g++`)
- POSIX thread support (`-pthread` flag)

### Build & Run


```bash
g++ -std=c++17 -pthread main.cpp -o run
./run
