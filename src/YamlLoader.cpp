#include "YamlLoader.h"

#include <yaml-cpp/yaml.h>

#include <cmath>

namespace {

    std::size_t toIndex(const YAML::Node& node, std::size_t fallback, std::string& error) {
        try {
            int v = node.as<int>();
            if (v < 0) { error = "Отрицательный номер вершины: " + std::to_string(v); return fallback; }
            return static_cast<std::size_t>(v);
        } catch (const std::exception&) {
            error = "Ожидался целочисленный номер вершины";
            return fallback;
        }
    }

} // namespace

bool loadGraphFromYaml(const std::string& path, Graph& out, std::string& error) {
    YAML::Node root;
    try {
        root = YAML::LoadFile(path);
    } catch (const std::exception& e) {
        error = std::string("Не удалось прочитать YAML: ") + e.what();
        return false;
    }
    if (!root || !root.IsMap()) {
        error = "Корень YAML должен быть словарём (map)";
        return false;
    }

    Graph g;
    bool directed = false;
    if (root["directed"]) {
        try { directed = root["directed"].as<bool>(); }
        catch (const std::exception&) { error = "Поле 'directed' должно быть true/false"; return false; }
    }

    // Vertices: either a count or an explicit list of ids.
    std::size_t maxId = 0;
    if (root["vertices"]) {
        const YAML::Node& v = root["vertices"];
        if (v.IsScalar()) {
            int count = 0;
            try { count = v.as<int>(); }
            catch (const std::exception&) { error = "Поле 'vertices' должно быть числом или списком"; return false; }
            if (count <= 0) { error = "Количество вершин должно быть положительным"; return false; }
            g.addVertices(static_cast<std::size_t>(count));
            maxId = static_cast<std::size_t>(count - 1);
        } else if (v.IsSequence()) {
            for (const auto& item : v) {
                std::size_t id = toIndex(item, 0, error);
                if (!error.empty()) return false;
                while (g.vertexCount() <= id) g.addVertex();
                maxId = std::max(maxId, id);
            }
        } else {
            error = "Поле 'vertices' должно быть числом или списком";
            return false;
        }
    }

    if (root["edges"] && root["edges"].IsSequence()) {
        for (const auto& e : root["edges"]) {
            if (!e.IsSequence() || e.size() < 2) {
                error = "Каждое ребро должно быть списком [u, v] или [u, v, weight]";
                return false;
            }
            std::string err;
            std::size_t u = toIndex(e[0], 0, err);
            if (!err.empty()) { error = err; return false; }
            std::size_t v = toIndex(e[1], 0, err);
            if (!err.empty()) { error = err; return false; }
            double w = 1.0;
            if (e.size() >= 3) {
                try { w = e[2].as<double>(); }
                catch (const std::exception&) { error = "Вес ребра должен быть числом"; return false; }
            }
            while (g.vertexCount() <= u) g.addVertex();
            while (g.vertexCount() <= v) g.addVertex();
            if (!g.addEdge(u, v, w, directed)) {
                error = "Не удалось добавить ребро (" + std::to_string(u) + ", " + std::to_string(v) + ")";
                return false;
            }
        }
    }

    if (g.vertexCount() == 0) {
        error = "Граф не содержит вершин";
        return false;
    }

    out = std::move(g);
    error.clear();
    return true;
}
