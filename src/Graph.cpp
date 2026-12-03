#include "Graph.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

#include "YamlLoader.h"

Graph::Graph(std::size_t n) : vertices_(n, 1) {}

std::size_t Graph::addVertex() {
    vertices_.push_back(1);
    return vertices_.size() - 1;
}

void Graph::addVertices(std::size_t count) {
    vertices_.insert(vertices_.end(), count, 1);
}

bool Graph::removeVertex(std::size_t v) {
    if (!hasVertex(v)) return false;
    vertices_[v] = 0;
    edges_.erase(std::remove_if(edges_.begin(), edges_.end(), [v](const Edge& e) {
        return e.from == v || e.to == v;
    }), edges_.end());
    return true;
}

bool Graph::addEdge(std::size_t u, std::size_t v, double weight, bool directed) {
    if (!hasVertex(u) || !hasVertex(v)) return false;
    edges_.push_back(Edge{u, v, weight, directed});
    return true;
}

bool Graph::removeEdge(std::size_t u, std::size_t v) {
    auto old = edges_.size();
    edges_.erase(std::remove_if(edges_.begin(), edges_.end(), [u, v](const Edge& e) {
        return (e.from == u && e.to == v) || (!e.directed && e.from == v && e.to == u);
    }), edges_.end());
    return edges_.size() != old;
}

double Graph::matrixWeight(std::size_t u, std::size_t v) const {
    double best = INF;
    for (const Edge& e : edges_) {
        if (e.from == u && e.to == v) best = std::min(best, e.weight);
        if (!e.directed && e.from == v && e.to == u) best = std::min(best, e.weight);
    }
    return best;
}

std::vector<std::vector<double>> Graph::adjacencyMatrix() const {
    std::size_t n = vertexCount();
    std::vector<std::vector<double>> m(n, std::vector<double>(n, INF));
    for (std::size_t i = 0; i < n; ++i) {
        if (!hasVertex(i)) continue;
        m[i][i] = 0.0;
        for (std::size_t j = 0; j < n; ++j) {
            if (i == j || !hasVertex(j)) continue;
            double w = matrixWeight(i, j);
            if (w < INF) m[i][j] = w;
        }
    }
    return m;
}

std::vector<std::vector<std::pair<std::size_t, double>>> Graph::adjacencyLists() const {
    std::size_t n = vertexCount();
    std::vector<std::vector<std::pair<std::size_t, double>>> lists(n);
    for (const Edge& e : edges_) {
        if (!hasVertex(e.from) || !hasVertex(e.to)) continue;
        lists[e.from].push_back({e.to, e.weight});
        if (!e.directed) lists[e.to].push_back({e.from, e.weight});
    }
    return lists;
}

void Graph::clear() {
    vertices_.clear();
    edges_.clear();
}

bool Graph::loadFromYaml(const std::string& path, std::string& error) {
    Graph tmp;
    if (!loadGraphFromYaml(path, tmp, error)) return false;
    *this = std::move(tmp);
    return true;
}

void printGraph(const Graph& g, std::ostream& os) {
    std::size_t n = g.vertexCount();

    os << "=== Матрица смежности ===\n";
    os << "    ";
    for (std::size_t j = 0; j < n; ++j)
        os << std::setw(8) << j;
    os << '\n';
    auto m = g.adjacencyMatrix();
    for (std::size_t i = 0; i < n; ++i) {
        os << std::setw(3) << i << ' ';
        for (std::size_t j = 0; j < n; ++j) {
            if (!g.hasVertex(i) || !g.hasVertex(j))
                os << std::setw(8) << '-';
            else if (m[i][j] >= Graph::INF / 2)
                os << std::setw(8) << "INF";
            else {
                std::ostringstream ss;
                ss << std::setprecision(4) << m[i][j];
                os << std::setw(8) << ss.str();
            }
        }
        os << '\n';
    }

    os << "\n=== Списки смежности ===\n";
    auto lists = g.adjacencyLists();
    for (std::size_t i = 0; i < n; ++i) {
        if (!g.hasVertex(i)) {
            os << i << ": [удалена]\n";
            continue;
        }
        os << i << ':';
        for (const auto& p : lists[i]) {
            os << " (" << p.first;
            if (p.second != 1.0) os << ", w=" << p.second;
            os << ')';
        }
        if (lists[i].empty()) os << " -";
        os << '\n';
    }
    os << "\nВершин: " << g.vertexCount() << ", рёбер: " << g.edgeCount() << '\n';
}
