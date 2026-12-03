#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Graph.h"

#include <iosfwd>
#include <vector>

// 3. DFS and BFS traversal orders (vertex numbers, 0-based).
std::vector<std::size_t> dfsOrder(const Graph& g, std::size_t start);
std::vector<std::size_t> bfsOrder(const Graph& g, std::size_t start);

// 4. Dijkstra. Returns shortest distances; parent[i] is the predecessor in the
// shortest path (or SIZE_MAX when unreachable / i == start).
struct DijkstraResult {
    std::vector<double> dist;
    std::vector<std::size_t> parent;
};
DijkstraResult dijkstra(const Graph& g, std::size_t start);

// Prints distances and reconstructed paths for all vertices.
void printDijkstra(const Graph& g, std::size_t start, std::ostream& os);

// 5. Eccentricities, diameter and radius (unweighted shortest-path metrics;
// for weighted graphs edge weights are treated as lengths).
struct EccentricityResult {
    std::vector<double> ecc;          // INF if some vertex is unreachable
    double diameter = 0.0;
    double radius = 0.0;
    bool connected = true;
};
EccentricityResult eccentricityInfo(const Graph& g);
void printEccentricity(const Graph& g, std::ostream& os);

// 6. Eulerian cycle. For undirected graphs all non-isolated vertices must have
// even degree and the graph must be connected (on non-isolated vertices).
// For directed graphs in-degree must equal out-degree and the graph must be
// strongly connected on non-isolated vertices.
struct EulerResult {
    bool exists = false;
    std::vector<std::size_t> cycle;   // vertex sequence, first == last
};
EulerResult eulerCycle(const Graph& g);
void printEuler(const Graph& g, std::ostream& os);

// 7. Hamiltonian cycle: exhaustive search with pruning (works for moderate n).
struct HamiltonResult {
    bool exists = false;
    std::vector<std::size_t> cycle;
};
HamiltonResult hamiltonCycle(const Graph& g);
void printHamilton(const Graph& g, std::ostream& os);

// 8. Greedy graph coloring (largest-degree-first order).
struct ColoringResult {
    std::vector<int> color;
    int colorCount = 0;
};
ColoringResult greedyColoring(const Graph& g);
void printColoring(const Graph& g, std::ostream& os);

// 9. Individual task: connectivity check.
bool isConnected(const Graph& g);
void printConnectivity(const Graph& g, std::ostream& os);

#endif // ALGORITHMS_H
