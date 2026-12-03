#include "algorithms.h"
#include "Graph.h"

#include <iostream>
#include <limits>
#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

    void clearInput() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::size_t readIndex(const std::string& prompt, std::size_t max) {
        std::cout << prompt;
        long long x = -1;
        if (!(std::cin >> x)) { clearInput(); return std::numeric_limits<std::size_t>::max(); }
        if (x < 0 || static_cast<std::size_t>(x) >= max) return std::numeric_limits<std::size_t>::max();
        return static_cast<std::size_t>(x);
    }

    double readDouble(const std::string& prompt) {
        std::cout << prompt;
        double d = 1.0;
        if (!(std::cin >> d)) { clearInput(); return 1.0; }
        return d;
    }

    void printMenu() {
        std::cout <<
            "\n===== МЕНЮ =====\n"
            " 1  Создать граф (задать число вершин)\n"
            " 2  Добавить вершину\n"
            " 3  Удалить вершину\n"
            " 4  Добавить ребро (с весом)\n"
            " 5  Удалить ребро\n"
            " 6  Загрузить граф из YAML-файла\n"
            " 7  Вывести граф (матрица смежности + списки смежности)\n"
            " 8  Обход в глубину (DFS)\n"
            " 9  Обход в ширину (BFS)\n"
            "10  Алгоритм Дейкстры\n"
            "11  Эксцентриситеты, диаметр, радиус\n"
            "12  Эйлеров цикл\n"
            "13  Гамильтонов цикл\n"
            "14  Раскраска графа\n"
            "15  Индивидуальное задание: связность\n"
            " 0  Выход\n"
            "Выберите: ";
    }

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Graph g(0);
    int choice = -1;

    while (true) {
        printMenu();
        if (!(std::cin >> choice)) { clearInput(); continue; }
        std::cout << '\n';

        switch (choice) {
        case 0:
            std::cout << "Выход.\n";
            return 0;

        case 1: {
            std::size_t n = readIndex("Число вершин: ", std::numeric_limits<std::size_t>::max() - 1);
            if (n == std::numeric_limits<std::size_t>::max() || n == 0) {
                std::cout << "Некорректное число вершин\n"; break;
            }
            g = Graph(n);
            std::cout << "Создан граф с " << n << " вершинами (0.." << n - 1 << ")\n";
            break;
        }
        case 2:
            std::cout << "Добавлена вершина " << g.addVertex() << '\n';
            break;

        case 3: {
            auto v = readIndex("Номер вершины для удаления: ", g.vertexCount());
            if (v == std::numeric_limits<std::size_t>::max() || !g.removeVertex(v))
                std::cout << "Нет такой вершины\n";
            else std::cout << "Вершина " << v << " удалена\n";
            break;
        }
        case 4: {
            auto u = readIndex("Из вершины: ", g.vertexCount());
            auto v = readIndex("В вершину:  ", g.vertexCount());
            if (u == std::numeric_limits<std::size_t>::max() ||
                v == std::numeric_limits<std::size_t>::max()) {
                std::cout << "Нет такой вершины\n"; break;
            }
            double w = readDouble("Вес ребра (по умолчанию 1): ");
            std::cout << "Направленное ребро? (1 - да, 0 - нет): ";
            int dir = 0;
            if (!(std::cin >> dir)) { clearInput(); dir = 0; }
            if (g.addEdge(u, v, w, dir != 0))
                std::cout << "Ребро (" << u << ", " << v << ") добавлено\n";
            else std::cout << "Не удалось добавить ребро\n";
            break;
        }
        case 5: {
            auto u = readIndex("Из вершины: ", g.vertexCount());
            auto v = readIndex("В вершину:  ", g.vertexCount());
            if (u == std::numeric_limits<std::size_t>::max() ||
                v == std::numeric_limits<std::size_t>::max() || !g.removeEdge(u, v))
                std::cout << "Ребро не найдено\n";
            else std::cout << "Ребро удалено\n";
            break;
        }
        case 6: {
            std::cout << "Имя YAML-файла (например graph.yaml): ";
            std::string path;
            clearInput();
            std::getline(std::cin, path);
            std::string error;
            if (g.loadFromYaml(path, error))
                std::cout << "Граф загружен из " << path << '\n';
            else std::cout << "Ошибка: " << error << '\n';
            break;
        }
        case 7:
            if (g.vertexCount() == 0) std::cout << "Граф пуст\n";
            else printGraph(g, std::cout);
            break;

        case 8: {
            auto s = readIndex("Начальная вершина: ", g.vertexCount());
            if (s == std::numeric_limits<std::size_t>::max()) { std::cout << "Нет такой вершины\n"; break; }
            auto order = dfsOrder(g, s);
            std::cout << "Обход в глубину: ";
            for (std::size_t i = 0; i < order.size(); ++i)
                std::cout << (i ? " -> " : "") << order[i];
            std::cout << '\n';
            break;
        }
        case 9: {
            auto s = readIndex("Начальная вершина: ", g.vertexCount());
            if (s == std::numeric_limits<std::size_t>::max()) { std::cout << "Нет такой вершины\n"; break; }
            auto order = bfsOrder(g, s);
            std::cout << "Обход в ширину: ";
            for (std::size_t i = 0; i < order.size(); ++i)
                std::cout << (i ? " -> " : "") << order[i];
            std::cout << '\n';
            break;
        }
        case 10: {
            auto s = readIndex("Начальная вершина: ", g.vertexCount());
            if (s == std::numeric_limits<std::size_t>::max()) { std::cout << "Нет такой вершины\n"; break; }
            printDijkstra(g, s, std::cout);
            break;
        }
        case 11:
            if (g.vertexCount() == 0) std::cout << "Граф пуст\n";
            else printEccentricity(g, std::cout);
            break;
        case 12:
            printEuler(g, std::cout);
            break;
        case 13:
            if (g.vertexCount() > 12)
                std::cout << "Внимание: перебор может быть долгим для " << g.vertexCount() << " вершин\n";
            printHamilton(g, std::cout);
            break;
        case 14:
            printColoring(g, std::cout);
            break;
        case 15:
            printConnectivity(g, std::cout);
            break;

        default:
            std::cout << "Неизвестный пункт меню\n";
        }
    }
}
