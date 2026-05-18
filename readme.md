# Traveling Salesperson Problem — C++

A solver for the Traveling Salesperson Problem (TSP) implemented in C++, created as part of EECS 281 (Data Structures & Algorithms) at the University of Michigan.

## Overview

Given a set of 2D vertices, finds the shortest route that visits every vertex exactly once and returns to the start. Supports three modes: minimum spanning tree, fast heuristic TSP, and optimal TSP with branch-and-bound.

Vertices are divided into three zones with connectivity constraints (LAB, DECON, OUTER), based on their coordinates.

## Modes

| Flag | Mode | Description |
|------|------|-------------|
| `MST` | Minimum Spanning Tree | Prim's algorithm; lower bound on TSP cost |
| `FASTTSP` | Fast TSP | Nearest-neighbor heuristic + 2-opt improvement |
| `OPTTSP` | Optimal TSP | Branch-and-bound with MST lower bound pruning |

## Usage

```
./tsp -m <MST|FASTTSP|OPTTSP>
```

Input is read from stdin: first line is the number of vertices, followed by one `x y` coordinate pair per line.

## Files

| File | Description |
|------|-------------|
| `main.cpp` | Argument parsing and input reading |
| `Vertex.h` | Vertex struct, distance functions, zone logic |
| `MST.cpp` | Prim's MST implementation |
| `FASTTSP.cpp` | Nearest-neighbor + 2-opt TSP heuristic |
| `OPTTSP.cpp` | Branch-and-bound optimal TSP solver |

## Tools

- **Language:** C++17
- **Build:** Makefile
- **IDE:** VS Code