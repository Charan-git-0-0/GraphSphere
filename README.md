# 📊 Social Network Analysis Tool

A C++ application that models social networks using weighted graph data structures, featuring shortest-path computation via Dijkstra's algorithm, community detection through connected component analysis, and intelligent top-3 friend suggestions using BFS-based mutual connection scoring.

## 🚀 Features

| Feature | Description | Algorithm |
|---------|-------------|-----------|
| **Dynamic Users** | Add/remove users at runtime | Hash Map operations |
| **Weighted Friendships** | Model relationship strength (1-10 scale) | Adjacency List |
| **BFS Traversal** | Level-by-level network exploration | Breadth-First Search |
| **DFS Traversal** | Deep exploration with backtracking | Depth-First Search |
| **Shortest Path** | Find optimal path between any two users | Dijkstra's Algorithm |
| **Mutual Friends** | Discover shared connections | Set Intersection |
| **Top-3 Suggestions** | Friend-of-friend scoring ranked by mutual overlap | BFS 2-hop + Sort |
| **Community Detection** | Identify isolated network clusters | Connected Components |
| **File Persistence** | Save/load full network state | Structured text I/O |
| **Visualization** | Render community-colored graph | Python + NetworkX |

## 📁 Project Structure

```
Graph_Social_Network/
├── src/
│   ├── graph.h              # Graph class declaration
│   ├── graph.cpp             # All algorithm implementations
│   ├── main.cpp              # Interactive CLI + simulation
│   └── visualize.py          # Python graph visualization
├── data/
│   └── sample_network.txt    # Pre-built sample network
├── Makefile                  # Build configuration
├── requirements.txt          # Python dependencies
└── .gitignore
```

## 🛠️ Tech Stack

- **Language:** C++17
- **Build:** GNU Make + g++
- **Visualization:** Python 3 (NetworkX, Matplotlib)
- **Algorithms:** BFS, DFS, Dijkstra's, Connected Components

## 📦 Build & Run

### Prerequisites
- C++ compiler with C++17 support (`g++` recommended)
- Python 3 with `pip`

### Compile
```bash
make
```

Or manually:
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o social_network src/main.cpp src/graph.cpp
```

### Run
```bash
./social_network
```

### Visualize (after exporting network data)
```bash
pip install -r requirements.txt
python src/visualize.py
```

## 🎮 Usage

The tool provides an interactive menu:

```
  ╔══════════════════════════════════════════╗
  ║   Social Network Analysis Tool           ║
  ╠══════════════════════════════════════════╣
  ║  1.  Add User                            ║
  ║  2.  Remove User                         ║
  ║  3.  Add Friendship                      ║
  ║  ...                                     ║
  ║  11. Friend Suggestions (Top-3)          ║
  ║  12. Detect Communities                  ║
  ║  ...                                     ║
  ║  16. Run Sample Simulation               ║
  ║  0.  Exit                                ║
  ╚══════════════════════════════════════════╝
```

Select **option 16** to run the full simulation and see all features in action.

## 📐 Algorithm Complexity

| Operation | Time | Space |
|-----------|------|-------|
| Add/Remove User | O(V) worst case | O(1) |
| Add Friendship | O(K) duplicate check | O(1) |
| BFS / DFS | O(V + E) | O(V) |
| Dijkstra's Shortest Path | O((V+E) log V) | O(V) |
| Mutual Friends | O(F₁ + F₂) | O(F₁) |
| Top-3 Friend Suggestions | O(F·F' log(F·F')) | O(F·F') |
| Community Detection | O(V + E) | O(V) |

*V = users, E = friendships, K/F = friend count, F' = avg friends per friend*

## 📊 Data Format

Network files use a simple structured format:
```
# Comments start with #
USER Alice
USER Bob
FRIEND Alice Bob 5
```

## 📄 License

This project is open source and available for educational purposes.
