# DSA Assignment 4 — Hashing, Trees and Graph Algorithms

- **Student Name:** Abdul Basit
- **Roll Number:** F24-0939
- **Section:** A
- **Course:** Data Structures and Algorithms
- **University:** University of Haripur, Department of Information Technology
- **Assignment:** 4
- **Language:** C++17

## Project Description

A menu-driven C++ application that demonstrates hashing, a binary search
tree, graph traversal, Dijkstra's shortest-path algorithm with a hand-made
binary min-heap, and topological sorting with cycle detection, using
Haripur locations for the information and navigation system. Menu option 1
runs an auto demo of every part in order; options 2–6 run individual parts.

## Personalized Parameters

- RR = 39, T = 3, U = 9 (from roll number F24-0939)
- Hash table size m = 11 + (39 mod 5) = 15
- Hash function h(key) = (ASCII sum of key + 39) mod 15
- BST keys: 39, 52, 65, 78, 91, 4, 17, 30, 43, 56
- Graph start vertex = 39 mod 7 = 4 (Haripur Railway Station)
- Graph destination vertex = (39 + 3) mod 7 = 0 (University of Haripur)

## How to Compile and Run

```sh
g++ -std=c++17 -Wall -Wextra -o Assignment4 Source_Code/Assignment4.cpp
./Assignment4
```

On Windows with MinGW:

```bat
g++ -std=c++17 -Wall -Wextra -o Assignment4.exe Source_Code\Assignment4.cpp
Assignment4.exe
```

Then choose menu option **1** for the full auto demo, or options 2–6 for
individual parts. Option 0 exits.

## Implemented Data Structures and Operations

All required structures are implemented by hand; no STL containers
(`std::unordered_map`, `std::map`, `std::set`, `std::list`, `std::queue`,
`std::deque`, `std::priority_queue`) are used.

1. **Hash table with separate chaining** — insert, search (existing and
   missing key), delete, display all chains, collision identification,
   load factor.
2. **Hash table with linear probing** — insert with collision counting,
   display including empty slots, final positions.
3. **Binary Search Tree** — insert in personalized key order, display
   structure, inorder/preorder/postorder traversals, height (in edges),
   smallest/largest key, search key_5 = 4, delete root 39 using the
   inorder successor.
4. **Graph with adjacency list** — 7 Haripur locations, 13 undirected
   weighted road connections (driving distances in km), BFS and DFS from
   vertex 4 visiting neighbours in alphabetical order of location name.
5. **Dijkstra's algorithm with own array-based binary min-heap** —
   insert, extractMin, display; lazy insertion with stale entries ignored;
   shortest distances to all locations; shortest path to vertex 0; heap
   array shown after each of the first five heap operations.
6. **Topological sorting (Kahn's algorithm)** with own array queue —
   indegrees, valid ordering of 6 courses, and cycle detection after
   adding the reverse of an existing dependency edge.

## Repository Structure

```
DSA-Assignment-4-F24-0939/
|-- README.md
|-- Source_Code/
|   |-- Assignment4.cpp
|-- Screenshots/
|   |-- Part1_Hashing/
|   |-- Part2_BST/
|   |-- Part3_Graph_BFS_DFS/
|   |-- Part4_Dijkstra_MinHeap/
|   |-- Part5_Topological_Sort/
|   |-- Google_Maps_Evidence/
|-- Report/
    |-- Assignment4_Report.pdf
    |-- Assignment4_Report.docx (editable source)
    |-- demo_output.txt
```

## Notes Before Submission

- Three road distances were verified on Google Maps (driving mode,
  Haripur KP) on 25 December 2026:
  1. Railway station haripur -> Main bazar, Pandak, Haripur: 3.0 km via
     Railway Rd/Railway Station Rd/N-125.
  2. Main bazar, Pandak -> The University of Haripur: 5.0 km via
     Karakoram Hwy/KKH/N-35.
  3. Daewoo Bus Terminal Haripur, Karakoram Highway -> Railway station
     haripur: 2.3 km via Karakoram Hwy/KKH/N-35. (Google Maps matched
     Haripur Bus Stand to the Daewoo Bus Terminal pin; no exact General
     Bus Stand pin was found. The graph keeps the name Haripur Bus Stand.
     If the student's General Bus Stand pin is different, send that
     screenshot for checking before taking program screenshots.)
  The remaining graph edges are still realistic estimates.
- Dijkstra result with the verified distances: shortest path from vertex 4
  to vertex 0 is 4 -> 3 -> 1 -> 0, total 7.60 km (2.30 + 1.80 + 3.50).
  The route 4 -> 2 -> 0 is 8.00 km, so it is not the shortest.
- Screenshots must be original full-screen captures from the student's own
  computer (see the README.txt inside each Screenshots subfolder).
- The BST diagram page in the report must be drawn by hand, and every
  printed page must be signed.
