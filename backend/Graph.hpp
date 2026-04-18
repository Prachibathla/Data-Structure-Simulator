#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <set>

class Graph {
private:
    std::unordered_map<std::string, std::vector<std::string>> adjList;
    bool isDirected;

public:
    Graph(bool directed = false);
    
    void addEdge(const std::string& u, const std::string& v);
    void reset(bool directed = false);
    
    // Returns sequence of visited nodes
    std::vector<std::string> bfs(const std::string& start);
    std::vector<std::string> dfs(const std::string& start);
    
    std::unordered_map<std::string, std::vector<std::string>> getAdjList() const;
    bool getIsDirected() const;
};
