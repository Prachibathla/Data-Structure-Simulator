#include "Graph.hpp"
#include <algorithm>

Graph::Graph(bool directed) : isDirected(directed) {}

void Graph::addEdge(const std::string& u, const std::string& v) {
    adjList[u].push_back(v);
    // Ensure nodes exist in adjacency list even if they have no outgoing edges
    if (adjList.find(v) == adjList.end()) {
        adjList[v] = {};
    }
    if (!isDirected) {
        adjList[v].push_back(u);
    }
}

void Graph::reset(bool directed) {
    adjList.clear();
    isDirected = directed;
}

std::vector<std::string> Graph::bfs(const std::string& start) {
    std::vector<std::string> visitedOrder;
    if (adjList.find(start) == adjList.end()) return visitedOrder;

    std::queue<std::string> q;
    std::set<std::string> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        std::string current = q.front();
        q.pop();
        visitedOrder.push_back(current);

        for (const std::string& neighbor : adjList[current]) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }

    return visitedOrder;
}

std::vector<std::string> Graph::dfs(const std::string& start) {
    std::vector<std::string> visitedOrder;
    if (adjList.find(start) == adjList.end()) return visitedOrder;

    std::stack<std::string> s;
    std::set<std::string> visited;

    s.push(start);

    while (!s.empty()) {
        std::string current = s.top();
        s.pop();

        if (visited.find(current) == visited.end()) {
            visited.insert(current);
            visitedOrder.push_back(current);

            // To visit in consistent order (lexicographical or just inverse of insertion), 
            // Using reverse iterator so that the first neighbor is visited first.
            const auto& neighbors = adjList[current];
            for (auto it = neighbors.rbegin(); it != neighbors.rend(); ++it) {
                if (visited.find(*it) == visited.end()) {
                    s.push(*it);
                }
            }
        }
    }

    return visitedOrder;
}

std::unordered_map<std::string, std::vector<std::string>> Graph::getAdjList() const {
    return adjList;
}

bool Graph::getIsDirected() const {
    return isDirected;
}
