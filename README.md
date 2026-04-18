# Web-Based Data Structure Simulator

An interactive, web-based simulator designed to demonstrate core data structures (LRU Cache and Graph Traversals). This project uses a high-performance C++ backend exposing a REST API to a premium HTML/CSS/JS frontend.

## Project Structure

- `backend/` : Contains the core C++ logic.
  - `LRUCache.hpp/cpp`: Implementation of the LRU Cache.
  - `Graph.hpp/cpp`: Implementation of the Graph using Adjacency Lists.
  - `server.cpp`: Main entry point using `cpp-httplib` to serve files and handle API requests.
- `frontend/` : Contains the UI components.
  - `index.html`: Main interface.
  - `style.css`: Modern UI design using CSS variables and animations.
  - `app.js`: Connects to backend API and updates visualizers (including vis.js for graphs).
- `build.ps1` : PowerShell script to compile the backend and start the server.

## Getting Started

1. **Requirements**: A C++17 compiler (either `g++` via MinGW, or `cl.exe` via Visual Studio Developer Command Prompt).
2. **Build and Run**: Execute `.\build.ps1` in PowerShell. This will automatically compile the backend into `backend_server.exe` and start the local web server on port 8080.
3. **Usage**: Open `http://localhost:8080` in your web browser.

## Core Modules & Algorithms

### 1. LRU Cache (Least Recently Used)
The LRU cache evicts the least recently accessed item when it reaches capacity.

- **Data Structures Used**:
  - `std::list` (Doubly Linked List): Maintains the usage order (front is most recent, back is least recent).
  - `std::unordered_map` (Hash Map): Maps keys to pointers (iterators) of the nodes in the Linked List.
- **Complexity**:
  - **Time Complexity**: $O(1)$ for both `get` and `put` operations. Hash map provides constant time lookup, and linked list provides constant time insertion and deletion at known iterator positions.
  - **Space Complexity**: $O(C)$ where $C$ is the capacity of the cache.

### 2. Graph Traversal
The graph module supports both Directed and Undirected graphs.

- **Data Structures Used**:
  - `std::unordered_map<string, std::vector<string>>` (Adjacency List): Represents nodes and their connected neighbors.
- **Algorithms**:
  - **Breadth-First Search (BFS)**: Uses a `std::queue` to traverse the graph level by level.
  - **Depth-First Search (DFS)**: Uses a `std::stack` to traverse as deep as possible before backtracking.
- **Complexity**:
  - **Time Complexity**: $O(V + E)$ where $V$ is the number of vertices and $E$ is the number of edges.
  - **Space Complexity**: $O(V)$ auxiliary space for visited sets, queues, and stacks.

## Key Features
- **Modern UI**: Dark mode aesthetic with glassmorphism and smooth micro-animations.
- **RESTful API**: Clean separation of concerns between backend (C++) and frontend (JS).
- **Dynamic Visualization**: Uses `vis-network` for interactive, physics-based graph rendering.
