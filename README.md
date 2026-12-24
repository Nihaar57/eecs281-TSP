# Traveling Salesman Problem

A solver for the Traveling Salesman Problem (TSP) implemented in C++ for EECS 281 (Data Structures & Algorithms) at the University of Michigan.

## Overview

Given a set of `n` 2D integer vertices, each with coordinates `x y`, the solver finds a tour visiting every vertex and returning to the start. It supports three modes: minimum spanning tree, fast heuristic TSP, and optimal branch-and-bound TSP. Vertices are classified into `LAB`, `DECON`, and `OUTER` zones based on their coordinates. MST mode constrains edges to `LAB` ↔ `DECON` ↔ `OUTER` (no direct `LAB`↔`OUTER` connections).

## Modes

| Flag | Description |
| --- | --- |
| `MST` | Minimum Spanning Tree | 
| `FASTTSP` | Fast TSP |
| `OPTTSP` | Optimal TSP |

## Build & Usage

Build with the `Makefile` (C++17), then pass `-m` / `--mode` (or `-h` / `--help`) and pipe input to `stdin` (`n` followed by `x y` coordinate pairs; outputs total cost to two decimal places plus edges or tour):

```bash
make
./amongus -m MST < example-c.txt
./amongus --mode FASTTSP < example-c.txt
./amongus -m OPTTSP < example-c.txt
```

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
