#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>
#include <unordered_map>
Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    if(adjacency_.find(vertex)!=adjacency_.end()) return false;
    adjacency_[vertex]=std::vector<Vertex> {};
    return true;
}

    bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
        if(adjacency_.find(from)==adjacency_.end()){
            addVertex(from);
        }
        if(adjacency_.find(to)==adjacency_.end()){
            addVertex(to);
        }
        if(weights_.find(std::make_pair(from,to))!=weights_.end()){//weight found
            return false;
        }
        //add to adjaceny list
        adjacency_[from].push_back(to);
        //add to weights
        weights_[std::make_pair(from,to)]=weight;
        return true;
    }

bool Graph::removeVertex(const Vertex& vertex) {
    if(adjacency_.find(vertex)==adjacency_.end()){
        //vertex doesnt exist
        return false;
    }
    //delete edges going out from v;
    for(Vertex v: adjacency_[vertex]){
        weights_.erase(std::make_pair(vertex,v));
    }
    adjacency_.erase(vertex);
    //loop through other vertiices and delte edges going into vertex
    for(auto& [from,neighbors]:adjacency_){
        auto it = std::find(neighbors.begin(),neighbors.end(), vertex);

        if (it != neighbors.end()) {
            neighbors.erase(it);
        }
        weights_.erase(std::make_pair(from,vertex));
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if(weights_.find(std::make_pair(from,to))==weights_.end()) return false;
    for(int i=0;i<adjacency_[from].size();i++){
        if(adjacency_[from][i]==to){
            adjacency_[from].erase(adjacency_[from].begin()+i);
            break;
        }
    }

    //check if edge exists
    //delete edge                      
    weights_.erase(std::make_pair(from,to));
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return (adjacency_.find(vertex)!=adjacency_.end());
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    return (weights_.find(std::make_pair(from,to))!=weights_.end());
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
   return adjacency_.at(vertex);
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    return weights_.at(std::make_pair(from,to));
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start))
        return {};

    std::vector<Vertex> result;
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        for (const Vertex& v : adjacency_.at(q.front())) {
            if (visited.count(v) == 0) {
                q.push(v);
                visited.insert(v);
            }
        }

        result.push_back(q.front());
        q.pop();
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start))
        return {};

    std::vector<Vertex> order;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> s;

    s.push(start);

    while (!s.empty()) {
        Vertex current = s.top();
        s.pop();

        if (visited.count(current) != 0)
            continue;

        visited.insert(current);
        order.push_back(current);

        for (const Vertex& v : adjacency_.at(current)) {
            if (visited.count(v) == 0) {
                s.push(v);
            }
        }
    }

    return order;
}


bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    auto res= dfs(from);
    return (std::find(res.begin(),res.end(),to)!=res.end());
}

std::vector<Graph::Vertex> Graph::shortestPath(
    const Vertex& from, const Vertex& to) const {

    if (!containsVertex(from) || !containsVertex(to))
        return {};

    std::vector<Vertex> result;
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;
    std::unordered_map<Vertex, Vertex> parent;

    q.push(from);
    visited.insert(from);

    while (!q.empty()) {
        Vertex f = q.front();
        q.pop();

        if (f == to) {
            break;
        }

        for (const Vertex& v : adjacency_.at(f)) {
            if (visited.count(v) == 0) {
                q.push(v);
                visited.insert(v);
                parent[v] = f;
            }
        }
    }

    if (visited.count(to) == 0) {
        return {};
    }

    // Reconstruct shortest path
    Vertex current = to;

    while (current != from) {
        result.push_back(current);
        current = parent.at(current);
    }

    result.push_back(from);

    std::reverse(result.begin(), result.end());

    return result;
}
