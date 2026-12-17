# Assignment 4 — Information and Navigation System

**Student:** Abdul Rehman Awan  
**Roll Number:** F24-0651  
**Course:** Data Structures and Algorithms  
**Language:** C++

## Personalized values
- RR = 51; T = 5; U = 1
- Hash table size: M = 11 + (51 mod 5) = 12
- Hash function: h(key) = (ASCII Sum(key) + 51) mod 12
- BST keys: 51, 64, 77, 90, 3, 16, 29, 42, 55, 68
- Graph start vertex: 51 mod 7 = 2
- Graph destination: (51 + 3) mod 7 = 5

## Project description
A C++ information and navigation demonstration containing separate-chaining and linear-probing hash tables, a binary search tree, an adjacency-list road graph, BFS/DFS, Dijkstra's algorithm using a self-written binary min-heap, and topological sorting with cycle detection.

## Implemented operations
- Hashing: ASCII-based personalized hash index, chaining insertion/search/deletion/display, linear probing insertion/display/collision count, load factor.
- BST: insertion, search, deletion using inorder successor, inorder/preorder/postorder, min/max, edge-height, structure display.
- Graph: seven vertices, undirected weighted adjacency list, BFS and DFS with alphabetical neighbour order.
- Dijkstra: custom array min-heap, insert/extractMin, lazy insertion, stale-entry skipping, predecessor-based path.
- Dependencies: Kahn's topological sorting with a manually implemented array queue and cycle detection.

## Compile and run
```bash
g++ -std=c++11 Assignment4.cpp -o Assignment4
./Assignment4
```
On Windows MinGW:
```bash
g++ -std=c++11 Assignment4.cpp -o Assignment4.exe
Assignment4.exe
```

## Important practical evidence still required
The road weights in the starter implementation are illustrative sample values, not verified Google Maps measurements. Replace them with measured driving distances for the selected locations, keep the graph connected and undirected, and capture at least three original Google Maps route screenshots. Draw the BST diagram by hand. Add original full-screen execution screenshots and your own report/reflection before submission.

## Repository structure
```text
DSA-Assignment-4-F24-0651/
|-- README.md
|-- Source_Code/
|   `-- Assignment4.cpp
|-- Screenshots/
|   |-- Hashing/
|   |-- BST/
|   |-- Graph_BFS_DFS/
|   |-- Dijkstra_Heap/
|   `-- Topological_Sort/
`-- Report/
    `-- Assignment4_Report.pdf
```
