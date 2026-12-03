#ifndef GRAPH_H
#define GRAPH_H

#include <cstddef>
#include <iosfwd>
#include <string>
#include <utility>
#include <vector>

// Implementation of a graph without using ready-made graph library classes.
// Vertices are numbered 0..n-1; the only storage is a list of edges.
// Adjacency matrix/lists are derived from this storage on demand.
struct Edge {
    std::size_t from;
    std::size_t to;
    double weight = 1.0;   // default weight = 1 (unweighted graph)
    bool directed = false;
};

class Graph {
public:
    Graph() = default;
    explicit Graph(std::size_t n);

    // --- Vertices ---
    std::size_t vertexCount() const { return vertices_.size(); }
    bool hasVertex(std::size_t v) const { return v < vertices_.size() && vertices_[v] != 0; }

    std::size_t addVertex();                        // returns the index of the new vertex
    void addVertices(std::size_t count);
    bool removeVertex(std::size_t v);               // removes the vertex and all incident edges

    // --- Edges ---
    std::size_t edgeCount() const { return edges_.size(); }
    bool addEdge(std::size_t u, std::size_t v, double weight = 1.0, bool directed = false);
    bool removeEdge(std::size_t u, std::size_t v);

    const std::vector<Edge>& edges() const { return edges_; }

    // --- Representations ---
    // Infinity means "no edge"; diagonal is 0. For undirected graphs symmetric.
    std::vector<std::vector<double>> adjacencyMatrix() const;
    std::vector<std::vector<std::pair<std::size_t, double>>> adjacencyLists() const;

    // --- Utility ---
    void clear();
    bool loadFromYaml(const std::string& path, std::string& error);

    static constexpr double INF = 1e100;

private:
    std::vector<int> vertices_;                     // existence flags, index = vertex number
    std::vector<Edge> edges_;
    double matrixWeight(std::size_t u, std::size_t v) const;
};

// Prints the graph: adjacency matrix followed by adjacency lists.
void printGraph(const Graph& g, std::ostream& os);

#endif // GRAPH_H
