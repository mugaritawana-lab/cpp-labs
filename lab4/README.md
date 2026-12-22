# Lab 4 — Generic Programming

## Overview
Variant 7 implemented in C++17.

## Sorting
- Generic Shell Sort.
- Generic LSD Radix Sort.

## Graph
- OrderedGraph<T> undirected graph.
- Ordered edge representation.
- Vertex and edge operations.
- Forward, reverse, and const iterators.
- Stream input and output.

## Build
cmake -S .\lab4 -B .\lab4\build -G "MinGW Makefiles"
cmake --build .\lab4\build -j 4

## Tests
ctest --test-dir .\lab4\build --output-on-failure

## Verified results
- 18 tests passed.
- 97.0% line coverage.
- 100.0% function coverage.
