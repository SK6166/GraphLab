#ifndef YAML_LOADER_H
#define YAML_LOADER_H

#include "Graph.h"

#include <string>

// Loads a graph from a YAML file using yaml-cpp.
// Expected format:
//   vertices: 5            # or: vertices: [0, 1, 2, 3, 4]
//   directed: false
//   edges:
//     - [0, 1, 2.5]
//     - [1, 2]             # weight defaults to 1
bool loadGraphFromYaml(const std::string& path, Graph& out, std::string& error);

#endif // YAML_LOADER_H
