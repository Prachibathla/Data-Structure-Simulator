#include "include/httplib.h"
#include "include/json.hpp"
#include "LRUCache.hpp"
#include "Graph.hpp"
#include <iostream>

using json = nlohmann::json;

int main() {
    httplib::Server svr;

    LRUCache lru(5);
    Graph graph(false);

    // Serve static files from the frontend directory
    svr.set_mount_point("/", "../frontend");

    // Enable CORS for development
    svr.set_pre_routing_handler([](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        if (req.method == "OPTIONS") {
            res.status = 200;
            return httplib::Server::HandlerResponse::Handled;
        }
        return httplib::Server::HandlerResponse::Unhandled;
    });

    // --- LRU API Endpoints ---
    
    // Get LRU State
    svr.Get("/api/lru/state", [&](const httplib::Request& req, httplib::Response& res) {
        json response;
        response["capacity"] = lru.getCapacity();
        response["hits"] = lru.getHits();
        response["misses"] = lru.getMisses();
        
        json state = json::array();
        for (const auto& node : lru.getCacheState()) {
            state.push_back({{"key", node.key}, {"value", node.value}});
        }
        response["state"] = state;
        res.set_content(response.dump(), "application/json");
    });

    // Init/Reset LRU
    svr.Post("/api/lru/init", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            int capacity = body["capacity"].get<int>();
            lru.reset(capacity);
            res.set_content(R"({"status":"success"})", "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(R"({"error":"Invalid JSON"})", "application/json");
        }
    });

    // Put item in LRU
    svr.Post("/api/lru/put", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            std::string key = body["key"].get<std::string>();
            std::string value = body["value"].get<std::string>();
            lru.put(key, value);
            res.set_content(R"({"status":"success"})", "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(R"({"error":"Invalid JSON"})", "application/json");
        }
    });

    // Get item from LRU
    svr.Get("/api/lru/get", [&](const httplib::Request& req, httplib::Response& res) {
        if (req.has_param("key")) {
            std::string key = req.get_param_value("key");
            std::string value = lru.get(key);
            json response;
            if (value.empty()) {
                response["found"] = false;
            } else {
                response["found"] = true;
                response["value"] = value;
            }
            res.set_content(response.dump(), "application/json");
        } else {
            res.status = 400;
            res.set_content(R"({"error":"Missing key parameter"})", "application/json");
        }
    });

    // --- Graph API Endpoints ---

    // Init/Reset Graph
    svr.Post("/api/graph/init", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            bool directed = false;
            if (body.contains("directed")) {
                directed = body["directed"].get<bool>();
            }
            graph.reset(directed);
            res.set_content(R"({"status":"success"})", "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(R"({"error":"Invalid JSON"})", "application/json");
        }
    });

    // Add Edge to Graph
    svr.Post("/api/graph/add_edge", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            std::string u = body["u"].get<std::string>();
            std::string v = body["v"].get<std::string>();
            graph.addEdge(u, v);
            res.set_content(R"({"status":"success"})", "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(R"({"error":"Invalid JSON"})", "application/json");
        }
    });

    // Get Graph State
    svr.Get("/api/graph/state", [&](const httplib::Request& req, httplib::Response& res) {
        json response;
        response["directed"] = graph.getIsDirected();
        json adjList = json::object();
        for (const auto& pair : graph.getAdjList()) {
            adjList[pair.first] = pair.second;
        }
        response["adjList"] = adjList;
        res.set_content(response.dump(), "application/json");
    });

    // BFS Traversal
    svr.Get("/api/graph/bfs", [&](const httplib::Request& req, httplib::Response& res) {
        if (req.has_param("start")) {
            std::string start = req.get_param_value("start");
            std::vector<std::string> order = graph.bfs(start);
            json response;
            response["order"] = order;
            res.set_content(response.dump(), "application/json");
        } else {
            res.status = 400;
            res.set_content(R"({"error":"Missing start parameter"})", "application/json");
        }
    });

    // DFS Traversal
    svr.Get("/api/graph/dfs", [&](const httplib::Request& req, httplib::Response& res) {
        if (req.has_param("start")) {
            std::string start = req.get_param_value("start");
            std::vector<std::string> order = graph.dfs(start);
            json response;
            response["order"] = order;
            res.set_content(response.dump(), "application/json");
        } else {
            res.status = 400;
            res.set_content(R"({"error":"Missing start parameter"})", "application/json");
        }
    });

    std::cout << "Starting server on http://localhost:8080..." << std::endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}
