#include "algorithms.h"

#include <algorithm>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

namespace {

    constexpr std::size_t NONE = std::numeric_limits<std::size_t>::max();

    bool anyDirected(const Graph& g) {
        for (const Edge& e : g.edges()) if (e.directed) return true;
        return false;
    }

    bool isUndirectedGraph(const Graph& g) { return !anyDirected(g); }

    std::vector<std::vector<std::pair<std::size_t, double>>> buildAdj(const Graph& g) {
        std::size_t n = g.vertexCount();
        std::vector<std::vector<std::pair<std::size_t, double>>> adj(n);
        for (const Edge& e : g.edges()) {
            if (!g.hasVertex(e.from) || !g.hasVertex(e.to)) continue;
            adj[e.from].push_back({e.to, e.weight});
            if (!e.directed) adj[e.to].push_back({e.from, e.weight});
        }
        return adj;
    }

    std::string fmt(double d) {
        if (d >= Graph::INF / 2) return "INF";
        std::ostringstream ss;
        ss << std::setprecision(6) << d;
        return ss.str();
    }

} // namespace

// ---------------- 3. DFS / BFS ----------------

std::vector<std::size_t> dfsOrder(const Graph& g, std::size_t start) {
    std::vector<std::size_t> result;
    if (!g.hasVertex(start)) return result;
    auto adj = buildAdj(g);
    std::vector<bool> used(g.vertexCount(), false);
    std::vector<std::size_t> stack{start};
    while (!stack.empty()) {
        std::size_t v = stack.back();
        stack.pop_back();
        if (used[v]) continue;
        used[v] = true;
        result.push_back(v);
        // Reverse order so that smaller neighbours are visited first.
        for (auto it = adj[v].rbegin(); it != adj[v].rend(); ++it)
            if (!used[it->first]) stack.push_back(it->first);
    }
    return result;
}

std::vector<std::size_t> bfsOrder(const Graph& g, std::size_t start) {
    std::vector<std::size_t> result;
    if (!g.hasVertex(start)) return result;
    auto adj = buildAdj(g);
    std::vector<bool> used(g.vertexCount(), false);
    std::queue<std::size_t> q;
    used[start] = true;
    q.push(start);
    while (!q.empty()) {
        std::size_t v = q.front(); q.pop();
        result.push_back(v);
        for (const auto& p : adj[v])
            if (!used[p.first]) { used[p.first] = true; q.push(p.first); }
    }
    return result;
}

// ---------------- 4. Dijkstra ----------------

DijkstraResult dijkstra(const Graph& g, std::size_t start) {
    std::size_t n = g.vertexCount();
    DijkstraResult res{std::vector<double>(n, Graph::INF), std::vector<std::size_t>(n, NONE)};
    if (!g.hasVertex(start)) return res;
    auto adj = buildAdj(g);
    res.dist[start] = 0.0;
    using P = std::pair<double, std::size_t>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    pq.push({0.0, start});
    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d > res.dist[v]) continue;
        for (const auto& [to, w] : adj[v]) {
            if (w < 0) continue; // Dijkstra requires non-negative weights
            if (res.dist[v] + w < res.dist[to]) {
                res.dist[to] = res.dist[v] + w;
                res.parent[to] = v;
                pq.push({res.dist[to], to});
            }
        }
    }
    return res;
}

void printDijkstra(const Graph& g, std::size_t start, std::ostream& os) {
    if (!g.hasVertex(start)) { os << "Ошибка: вершина " << start << " не существует\n"; return; }
    auto res = dijkstra(g, start);
    os << "Кратчайшие пути из вершины " << start << ":\n";
    for (std::size_t i = 0; i < g.vertexCount(); ++i) {
        if (!g.hasVertex(i)) { os << i << ": [удалена]\n"; continue; }
        os << i << ": d=" << fmt(res.dist[i]) << ", путь: ";
        if (i == start) { os << i << '\n'; continue; }
        if (res.dist[i] >= Graph::INF / 2) { os << "нет пути\n"; continue; }
        std::vector<std::size_t> path;
        std::size_t cur = i;
        std::size_t guard = 0;
        while (cur != NONE && guard++ <= g.vertexCount()) {
            path.push_back(cur);
            if (cur == start) break;
            cur = res.parent[cur];
        }
        std::reverse(path.begin(), path.end());
        if (path.empty() || path.front() != start) os << "нет пути";
        else for (std::size_t k = 0; k < path.size(); ++k)
            os << (k ? " -> " : "") << path[k];
        os << '\n';
    }
}

// ---------------- 5. Eccentricity, diameter, radius ----------------

EccentricityResult eccentricityInfo(const Graph& g) {
    std::size_t n = g.vertexCount();
    EccentricityResult r;
    r.ecc.assign(n, Graph::INF);
    for (std::size_t s = 0; s < n; ++s) {
        if (!g.hasVertex(s)) continue;
        auto d = dijkstra(g, s);
        double maxd = 0.0;
        for (std::size_t i = 0; i < n; ++i) {
            if (!g.hasVertex(i)) continue;
            if (d.dist[i] >= Graph::INF / 2) { r.connected = false; maxd = Graph::INF; break; }
            maxd = std::max(maxd, d.dist[i]);
        }
        r.ecc[s] = maxd;
    }
    double diameter = 0.0, radius = Graph::INF;
    for (std::size_t i = 0; i < n; ++i) {
        if (!g.hasVertex(i)) continue;
        diameter = std::max(diameter, r.ecc[i]);
        radius = std::min(radius, r.ecc[i]);
    }
    if (!r.connected) { diameter = Graph::INF; radius = Graph::INF; }
    r.diameter = diameter;
    r.radius = radius;
    return r;
}

void printEccentricity(const Graph& g, std::ostream& os) {
    auto r = eccentricityInfo(g);
    os << "Эксцентриситеты вершин:\n";
    for (std::size_t i = 0; i < g.vertexCount(); ++i)
        if (g.hasVertex(i)) os << "  вершина " << i << ": " << fmt(r.ecc[i]) << '\n';
    os << "Диаметр: " << fmt(r.diameter) << '\n';
    os << "Радиус:  " << fmt(r.radius) << '\n';
    if (!r.connected) os << "(граф несвязный — метрики не определены)\n";
}

// ---------------- 6. Eulerian cycle ----------------

EulerResult eulerCycle(const Graph& g) {
    EulerResult res;
    std::size_t n = g.vertexCount();
    if (n == 0) return res;

    std::vector<std::size_t> degOut(n, 0), degIn(n, 0);
    std::vector<bool> active(n, false);
    std::vector<std::size_t> startCandidates;
    bool undirected = isUndirectedGraph(g);

    for (const Edge& e : g.edges()) {
        if (!g.hasVertex(e.from) || !g.hasVertex(e.to)) continue;
        active[e.from] = active[e.to] = true;
        if (undirected) {
            degOut[e.from]++; degOut[e.to]++; // degree counted twice for both ends
        } else {
            degOut[e.from]++; degIn[e.to]++;
        }
    }
    for (std::size_t i = 0; i < n; ++i) if (active[i]) startCandidates.push_back(i);
    if (startCandidates.empty()) { res.exists = true; res.cycle = {0, 0}; return res; }

    // Degree / balance conditions.
    std::size_t start = startCandidates[0];
    if (undirected) {
        for (std::size_t i : startCandidates) {
            if (degOut[i] % 2 != 0) return res;
        }
    } else {
        for (std::size_t i : startCandidates) {
            if (degOut[i] != degIn[i]) return res;
        }
    }

    // Connectivity of the underlying graph (weak connectivity for directed case).
    // Reuse BFS on the undirected projection built from all edges.
    Graph proj(n);
    for (const Edge& e : g.edges())
        if (g.hasVertex(e.from) && g.hasVertex(e.to)) proj.addEdge(e.from, e.to, 1.0, false);
    auto ord = bfsOrder(proj, start);
    std::unordered_set<std::size_t> seen(ord.begin(), ord.end());
    for (std::size_t i : startCandidates)
        if (!seen.count(i)) return res;

    // Hierholzer: each edge is stored once per direction it can be traversed,
    // together with its id so that using it marks both directions.
    std::vector<std::vector<std::pair<std::size_t, std::size_t>>> cadj(n);
    for (std::size_t id = 0; id < g.edges().size(); ++id) {
        const Edge& e = g.edges()[id];
        if (!g.hasVertex(e.from) || !g.hasVertex(e.to)) continue;
        cadj[e.from].push_back({e.to, id});
        if (!e.directed) cadj[e.to].push_back({e.from, id});
    }
    std::vector<char> usedEdge(g.edges().size(), 0);
    std::vector<std::size_t> cptr(n, 0), stack2{start}, circ2;
    while (!stack2.empty()) {
        std::size_t v = stack2.back();
        while (cptr[v] < cadj[v].size() && usedEdge[cadj[v][cptr[v]].second]) cptr[v]++;
        if (cptr[v] < cadj[v].size()) {
            auto [to, id] = cadj[v][cptr[v]++];
            usedEdge[id] = 1;
            stack2.push_back(to);
        } else {
            circ2.push_back(v);
            stack2.pop_back();
        }
    }
    // Verify all edges used.
    for (std::size_t id = 0; id < g.edges().size(); ++id) {
        const Edge& e = g.edges()[id];
        if (g.hasVertex(e.from) && g.hasVertex(e.to) && !usedEdge[id]) return res;
    }
    std::reverse(circ2.begin(), circ2.end());
    if (circ2.size() < 2 || circ2.front() != circ2.back()) return res;
    res.exists = true;
    res.cycle = std::move(circ2);
    return res;
}

void printEuler(const Graph& g, std::ostream& os) {
    auto r = eulerCycle(g);
    if (!r.exists) { os << "Эйлерова цикла не существует\n"; return; }
    os << "Эйлеров цикл существует: ";
    for (std::size_t i = 0; i < r.cycle.size(); ++i)
        os << (i ? " -> " : "") << r.cycle[i];
    os << '\n';
}

// ---------------- 7. Hamiltonian cycle ----------------

HamiltonResult hamiltonCycle(const Graph& g) {
    HamiltonResult res;
    std::size_t n = g.vertexCount();
    if (n == 0) return res;
    std::vector<std::size_t> vs;
    for (std::size_t i = 0; i < n; ++i) if (g.hasVertex(i)) vs.push_back(i);
    n = vs.size();
    if (n < 3) {
        if (n == 1) { res.exists = true; res.cycle = {vs[0], vs[0]}; }
        return res;
    }

    auto adj = buildAdj(g);
    std::vector<std::vector<std::size_t>> nb(n);
    std::unordered_map<std::size_t, std::size_t> idOf;
    for (std::size_t i = 0; i < n; ++i) idOf[vs[i]] = i;
    for (std::size_t i = 0; i < n; ++i)
        for (const auto& p : adj[vs[i]])
            if (idOf.count(p.first)) nb[i].push_back(idOf[p.first]);

    std::vector<std::size_t> path(n);
    std::vector<bool> used(n, false);
    std::function<bool(std::size_t, std::size_t)> dfs = [&](std::size_t pos, std::size_t v) -> bool {
        path[pos] = v;
        if (pos == n - 1) {
            // Last vertex must connect back to the start.
            for (std::size_t u : nb[v]) if (u == path[0]) return true;
            return false;
        }
        for (std::size_t u : nb[v]) {
            if (used[u]) continue;
            used[u] = true;
            if (dfs(pos + 1, u)) return true;
            used[u] = false;
        }
        return false;
    };
    used[0] = true;
    if (dfs(0, 0)) {
        res.exists = true;
        for (std::size_t i : path) res.cycle.push_back(vs[i]);
        res.cycle.push_back(vs[path[0]]);
    }
    return res;
}

void printHamilton(const Graph& g, std::ostream& os) {
    auto r = hamiltonCycle(g);
    if (!r.exists) { os << "Гамильтонова цикла не существует\n"; return; }
    os << "Гамильтонов цикл существует: ";
    for (std::size_t i = 0; i < r.cycle.size(); ++i)
        os << (i ? " -> " : "") << r.cycle[i];
    os << '\n';
}

// ---------------- 8. Coloring ----------------

ColoringResult greedyColoring(const Graph& g) {
    std::size_t n = g.vertexCount();
    ColoringResult res;
    res.color.assign(n, -1);
    auto adj = buildAdj(g);
    // Order vertices by decreasing degree.
    std::vector<std::size_t> order;
    for (std::size_t i = 0; i < n; ++i) if (g.hasVertex(i)) order.push_back(i);
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        if (adj[a].size() != adj[b].size()) return adj[a].size() > adj[b].size();
        return a < b;
    });
    for (std::size_t v : order) {
        std::vector<bool> forbidden(64, false);
        for (const auto& p : adj[v])
            if (res.color[p.first] >= 0) forbidden[res.color[p.first]] = true;
        int c = 0;
        while (c < 64 && forbidden[c]) ++c;
        res.color[v] = c;
        res.colorCount = std::max(res.colorCount, c + 1);
    }
    return res;
}

void printColoring(const Graph& g, std::ostream& os) {
    auto r = greedyColoring(g);
    os << "Раскраска вершин (жадный алгоритм):\n";
    for (std::size_t i = 0; i < g.vertexCount(); ++i)
        if (g.hasVertex(i)) os << "  вершина " << i << ": цвет " << r.color[i] + 1 << '\n';
    os << "Использовано цветов: " << r.colorCount << '\n';
    os << "По цветам:\n";
    for (int c = 0; c < r.colorCount; ++c) {
        os << "  цвет " << c + 1 << ':';
        for (std::size_t i = 0; i < g.vertexCount(); ++i)
            if (g.hasVertex(i) && r.color[i] == c) os << ' ' << i;
        os << '\n';
    }
}

// ---------------- 9. Connectivity ----------------

bool isConnected(const Graph& g) {
    std::size_t n = g.vertexCount();
    std::size_t first = NONE;
    for (std::size_t i = 0; i < n; ++i) if (g.hasVertex(i)) { first = i; break; }
    if (first == NONE) return true;
    auto ord = dfsOrder(g, first);
    if (ord.size() != n) return false;
    // For directed graphs also verify reachability from every vertex (strong connectivity).
    if (anyDirected(g)) {
        for (std::size_t s = 0; s < n; ++s) {
            if (!g.hasVertex(s)) continue;
            if (dfsOrder(g, s).size() != n) return false;
        }
    }
    return true;
}

void printConnectivity(const Graph& g, std::ostream& os) {
    os << (isConnected(g) ? "Граф является связным" : "Граф не является связным") << '\n';
}
