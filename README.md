# Traveling Salesman Problem

A solver for the Traveling Salesman Problem (TSP) implemented in C++ for EECS 281 (Data Structures & Algorithms) at the University of Michigan.

## Overview

Given `n` integer vertices labeled `x y`, the solver finds a tour visiting every vertex and returning to the start. It supports three modes: minimum spanning tree, fast heuristic TSP, and optimal branch-and-bound TSP. Vertices are classified into zones based on their `x y` coordinates:

- `LAB`: `x < 0` and `y < 0`
- `DECON`: `x <= 0` and `y <= 0` (excluding `LAB` coordinates)
- `OUTER`: `x > 0` or `y > 0` (all remaining points)

In `MST` mode only, valid connections are `LAB`↔`DECON`↔`OUTER` (`LAB`↔`OUTER` connections are forbidden). 

## Modes

| Flag | Description |
| --- | --- |
| `MST` | Minimum Spanning Tree | 
| `FASTTSP` | Fast TSP |
| `OPTTSP` | Optimal TSP |

## Build & Usage

Build with the `Makefile` (C++17), then pass `-m` / `--mode` (or `-h` / `--help`) and pipe input to `stdin`. 

```bash
make
./amongus -m MST < example-c.txt
./amongus --mode FASTTSP < example-c.txt
./amongus -m OPTTSP < example-c.txt
```

Input file begins with `n` followed by `x y` coordinate pairs. Output begins with total cost; `MST` mode follows by printing undirected edges, `FASTTSP` and `OPTTSP` follow by printing vertex indices in the order of visitation. 


## Files

| File | Description |
| --- | --- |
| `Vertex.h` | `Vertex` struct definition |
| `MST.h` / `MST.cpp` | Prim's MST implementation with zone handling |
| `FASTTSP.h` / `FASTTSP.cpp` | Nearest-neighbor heuristic tour construction with a 2-opt improvement pass |
| `OPTTSP.h` / `OPTTSP.cpp` | Branch-and-bound solver with a distance matrix and MST lower-bound pruning |
| `main.cpp` | Command line arguments parsing and output formatting |

## Examples

| Input | `MST` Output | `FASTTSP` Output | `OPTTSP` Output |
| --- | --- | --- | --- |
| [`example-c.txt`](example-c.txt) | [`example-c-MST-out.txt`](example-c-MST-out.txt) | [`example-c-FASTTSP-out.txt`](example-c-FASTTSP-out.txt) | [`example-c-OPTTSP-out.txt`](example-c-OPTTSP-out.txt) |
| [`example-d.txt`](example-d.txt) | [`example-d-MST-out.txt`](example-d-MST-out.txt) | [`example-d-FASTTSP-out.txt`](example-d-FASTTSP-out.txt) | [`example-d-OPTTSP-out.txt`](example-d-OPTTSP-out.txt) |
