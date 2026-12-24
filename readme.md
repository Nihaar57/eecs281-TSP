# Traveling Salesman Problem — C++

A solver for the Traveling Salesman Problem (TSP) implemented in C++, created for EECS 281 (Data Structures & Algorithms) at the University of Michigan.

## Overview

Given a set of 2D integer vertices, finds a tour visiting every vertex and returning to the start. It supports three modes: minimum spanning tree, heuristic TSP, and branch-and-bound optimal TSP.

Vertices are classified into three zones (`LAB`, `DECON`, `OUTER`) based on their coordinates. 

## Modes

| Flag | Mode | Description |
| --- | --- | --- |
| `MST` | Minimum Spanning Tree | Prim's algorithm |
| `FASTTSP` | Fast TSP | Nearest-neighbor tour construction followed by a 2-opt improvement pass |
| `OPTTSP` | Optimal TSP | Start as `FASTTSP`, then branch-and-bound with MST lower-bound pruning |

## Usage

Build with the `Makefile` (C++17), then pass `-m` / `--mode` (or `-h` / `--help`) and pipe input to `stdin`:

```bash
./tsp -m MST < example.txt
./tsp --mode FASTTSP < example.txt
./tsp -m OPTTSP < example.txt
```

## Examples

| Input | `MST` Output | `FASTTSP` Output | `OPTTSP` Output |
| --- | --- | --- | --- |
| [`example-c.txt`](example-c.txt) | [`example-c-MST-out.txt`](example-c-MST-out.txt) | [`example-c-FASTTSP-out.txt`](example-c-FASTTSP-out.txt) | [`example-c-OPTTSP-out.txt`](example-c-OPTTSP-out.txt) |
| [`example-d.txt`](example-d.txt) | [`example-d-MST-out.txt`](example-d-MST-out.txt) | [`example-d-FASTTSP-out.txt`](example-d-FASTTSP-out.txt) | [`example-d-OPTTSP-out.txt`](example-d-OPTTSP-out.txt) |
