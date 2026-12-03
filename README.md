**Сборка**  
```  
cmake -S . -B build  
 cmake --build build  
   
```  
**Запуск**  
```  
./build/GraphLab        # Linux/macOS (single-config)  
 build/Debug/GraphLab.exe # Windows (Visual Studio, Debug)  
   
```  
**Формат YAML**  
```  
vertices: 6          # количество вершин 0..5 или список: [0, 1, 2]  
 directed: false      # true — все рёбра направленные  
 edges:  
   - [0, 1, 2.5]      # из, в, вес (вес необязателен, по умолчанию 1)  
   - [1, 2]  
   
```  
**Структура проекта**  
- `CMakeLists.txt` — сборка, по умолчанию подключает `vendor/yaml-cpp`  
- `vendor/yaml-cpp/` — исходники yaml-cpp 0.9.0 (самодостаточная зависимость)  
- `include/Graph.h`, `src/Graph.cpp` — представление графа и вывод  
- `include/YamlLoader.h`, `src/YamlLoader.cpp` — разбор YAML через yaml-cpp  
- `include/algorithms.h`, `src/algorithms.cpp` — все алгоритмы  
- `src/main.cpp` — консольное меню  
- `examples/*.yaml` — примеры графов  
