# GraphSphere — C++ Graph Analytics & Social Network Engine 🌐

A high-performance graph processing engine implemented in **C++17** that models weighted social networks using custom adjacency lists. It features shortest-path computation via **Dijkstra's Algorithm**, community clustering through **Connected Components Analysis**, and intelligent **Top-3 Friend Recommendations** via 2-hop BFS mutual connection scoring.

---

## ✨ Features & Algorithms

| Feature | Description | Core Algorithm | Time Complexity |
|---|---|---|---|
| **Weighted Graph Engine** | Dynamic user and friendship management with weighted tie strength | Adjacency List + Hash Map | $\mathcal{O}(1)$ avg |
| **Shortest Path** | Computes optimal routing and distance between any two network nodes | Dijkstra's Algorithm (Min-Heap) | $\mathcal{O}((V + E) \log V)$ |
| **Community Clustering** | Identifies disconnected subgraphs and cohesive user clusters | Connected Components (BFS/DFS) | $\mathcal{O}(V + E)$ |
| **Top-3 Friend Suggestions** | Ranks potential connections by 2-hop mutual neighbor overlap | 2-Hop BFS + Priority Ranking | $\mathcal{O}(F \cdot F' \log K)$ |
| **Graph Traversal** | Deep and level-by-level network state exploration | BFS & Iterative/Recursive DFS | $\mathcal{O}(V + E)$ |
| **Persistence & Visualization** | Text-based graph serialization + Python NetworkX rendering | Structured File I/O + Matplotlib | $\mathcal{O}(V + E)$ |

---

## 🛠️ Tech Stack

- **Core Engine**: C++17 (STL Containers, Min-Heap / std::priority_queue, Hash Maps)
- **Build System**: GNU Make / g++ (with -O2 optimizations)
- **Visualization**: Python 3.10+ (NetworkX, Matplotlib)

---

## 📂 Project Structure

`	ext
GraphSphere/
├── src/
│   ├── graph.h              # Graph data structure & class declarations
│   ├── graph.cpp            # Algorithmic implementations (Dijkstra, BFS, DFS, Clustering)
│   ├── main.cpp             # Interactive CLI & benchmark simulation
│   └── visualize.py         # NetworkX community graph visualizer
├── data/
│   ├── sample_network.txt   # Synthetic benchmark graph dataset
│   └── network_data.txt     # Serialized active graph state
├── Makefile                 # C++ compilation rules
├── requirements.txt         # Python visualization requirements
├── .gitignore
└── README.md
`

---

## ⚡ Build & Run

### Prerequisites
- C++17 compliant compiler (g++ or clang++)
- Python 3.8+ (for visualization)

### 1. Build the C++ Engine
`ash
# Using Makefile
make

# Or compile directly with g++
g++ -std=c++17 -Wall -Wextra -O2 -o social_network src/main.cpp src/graph.cpp
`

### 2. Run Interactive CLI
`ash
# On Linux/macOS:
./social_network

# On Windows:
.\social_network.exe
`

### 3. Generate Graph Visualization
`ash
pip install -r requirements.txt
python src/visualize.py
`

---

## 📊 Sample Simulation Output

`	ext
============================================================
           GraphSphere Social Network Simulation
============================================================
[+] Graph initialized with 10 users and 15 weighted edges.
[+] Dijkstra Shortest Path: Alice -> Frank (Weight: 7, Path: Alice -> Charlie -> Frank)
[+] Detected 2 isolated community clusters.
[+] Top-3 Friend Recommendations for Alice:
    1. Frank (Score: 3 mutual friends)
    2. Grace (Score: 2 mutual friends)
    3. David (Score: 1 mutual friend)
============================================================
`

---

## 📄 License
MIT © Charan-git-0-0