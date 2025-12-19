#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// Создание нового ребра
static Edge* createEdge(int to, int weight) {
    Edge* newEdge = (Edge*)malloc(sizeof(Edge));
    if (!newEdge) return NULL;
    newEdge->to_vertex = to;
    newEdge->weight = weight;
    newEdge->next = NULL;
    return newEdge;
}

// Создание графа
Graph* createGraph() {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    if (!g) return NULL;
    g->vertices = 0;
    g->start_index = 1;
    return g;
}

// Освобождение памяти
void freeGraph(Graph* g) {
    if (!g) return;
    for (int i = 0; i < g->vertices; i++) {
        Edge* current = g->vertex_list[i].edges;
        while(current) {
            Edge* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(g);
}

// Чтение графа из файла 
int readGraphFromFile(Graph* g, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка открытия файла %s!\n", filename);
        return -1;
    }
    
    int vertices, edges, start;

    // Читаем первую строку: вершины ребра start_index
    if (fscanf(file, "%d %d %d", &vertices, &edges, &start) != 3) {
        fclose(file);
        printf("Ошибка формата файла!\n");
        return -1;
    }

    g->vertices = vertices;
    g->start_index = start;

    // Инициализация вершин
    for (int i = 0; i < vertices; i++) {
        g->vertex_list[i].number = i + start;
        g->vertex_list[i].edges = NULL;
    }

    // Чтение ребер
    for (int i = 0; i < edges; i++) {
        int from, to, weight;
        if (fscanf(file, "%d %d %d", &from, &to, &weight) != 3) {
            printf("Ошибка чтения ребра%d\n", i+1);
            continue;
        }

        int from_idx = from - start;
        int to_idx = to - start;

        // Добавляем ребро в начало списка
        Edge* newEdge = createEdge(to_idx, weight);
        if (newEdge) {
            newEdge-> next = g->vertex_list[from_idx].edges;
            g->vertex_list[from_idx].edges = newEdge;
        }
    }
    fclose(file);
    printf("Граф загружен: %d вершин, %d рёбер\n", vertices, edges);
    return 0;
}

// Вывод графа
void printGraph(const Graph* g) {
    printf("\nСтруктура графа:\n");
    for (int i = 0; i < g->vertices; i++) {
        printf("Вершина %d: ", g->vertex_list[i].number);
        Edge* current = g->vertex_list[i].edges;
        while(current) {
            printf(" -> %d(%d)", current->to_vertex + g->start_index, current->weight);
            current = current->next;
        }
        printf("\n");
    }
}

// Преобразование в матрицу
static void graphToMatrix(const Graph* g, int matrix[MAX_VERTICES][MAX_VERTICES]) {
    for (int i = 0; i < g->vertices; i++) {
        for (int j = 0; j < g->vertices; j++) {
            matrix[i][j] = (i == j) ? 0 : INF; // Расстояние от вершины до себя
        }
    }
    // Заполнение матрицы прямыми путями
    for (int i = 0; i < g->vertices; i++) {
        Edge* current = g->vertex_list[i].edges;
        while (current) {
            matrix[i][current->to_vertex] = current->weight;
            current = current->next;
        }
    }
}

// Алгоритм Флойда-Уоршелла
void floydWarshall(const Graph* g, DistanceMatrix* result) {
    int matrix[MAX_VERTICES][MAX_VERTICES];
    graphToMatrix(g, matrix);
    
    int n = g->vertices;

    // Инициализация матрицы расстояний и next
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result->matrix[i][j] = matrix[i][j]; // копируем значение из врем-ой матрицы в результирующую
            if (matrix[i][j] != INF && i != j) {
                result->next[i][j] = j;  // следующая вершина на пути i->j - прямой путь
            } else {
                result->next[i][j] = -1; // пути нет
            }
        }
    }
    
    for (int k = 0; k < n; k++) { // промежуточная вершина
        for (int i = 0; i < n; i++) { // начальная вершина
            for (int j = 0; j < n; j++) { // конечная вершина
                if (result->matrix[i][k] != INF && 
                    result->matrix[k][j] != INF &&
                    result->matrix[i][k] + result->matrix[k][j] < result->matrix[i][j]) {
                    result->matrix[i][j] = result->matrix[i][k] + result->matrix[k][j];
                    result->next[i][j] = result->next[i][k];  // обновляем следующий шаг
                }
            }
        }
    }
}

// Восстановление пути для алгоритма Флойда
void getFloydPath(const Graph* g, const DistanceMatrix* dm, int from, int to, ShortestPath* path) {
    int n = g->vertices;
    int start_idx = g->start_index;
    
    int u = from - start_idx; // from_idx
    int v = to - start_idx; // to_idx
    
    // Очистка пути - подготовка структуры path к заполнению
    path->length = 0;
    path->total_weight = 0;
    
    // Проверка существования пути
    if (dm->next[u][v] == -1) {
        return;
    }
    
    // Добавляем начальную вершину
    path->path[path->length++] = from;
    path->total_weight = 0;
    
    // Восстанавливаем путь через next матрицу
    int current = u;
    while (current != v) {
        current = dm->next[current][v];
        if (current == -1) break;
        path->path[path->length++] = current + start_idx;
    }
    
    // Устанавливаем общий вес
    path->total_weight = dm->matrix[u][v];
}

// Вывод пути Флойда
void printFloydPath(const Graph* g, const DistanceMatrix* dm, int from, int to) {
    ShortestPath path;
    getFloydPath(g, dm, from, to, &path);
    
    if (path.length == 0) {
        printf("Пути из %d в %d не существует\n", from, to);
        return;
    }
    
    printf("Путь из %d в %d (длина %d): ", from, to, path.total_weight);
    for (int i = 0; i < path.length; i++) {
        printf("%d", path.path[i]);
        if (i < path.length - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}

// Алгоритм Дейкстры
void dijkstra(const Graph* g, int source_vertex, DijkstraResult* result) {
    int n = g->vertices;
    bool visited[MAX_VERTICES] = {false}; // массив посещенных вершин
    int source_idx = source_vertex - g->start_index; // номер вершины в индекс массива
    
    for (int i = 0; i < n; i++) {
        result->distances[i] = INF;
        result->previous[i] = -1;
    }
    result->distances[source_idx] = 0; // расстояние до начальной вершины = 0
    
    // Находим ближайшую непосещенную вершину
    for (int count = 0; count < n - 1; count++) {
        int min_dist = INF, u = -1; // с минимальным расстоянием, u - индекс найденной вершины
        
        for (int v = 0; v < n; v++) {
            if (!visited[v] && result->distances[v] < min_dist) {
                min_dist = result->distances[v];
                u = v;
            }
        }
        
        if (u == -1) break;
        visited[u] = true; // отмечаем как посещенную
        
        Edge* current = g->vertex_list[u].edges;
        while (current) {
            int v = current->to_vertex; // конечная вершина
            int weight = current->weight;
            
            if (!visited[v] && result->distances[u] != INF &&
                result->distances[u] + weight < result->distances[v]) { // если найденный путь короче
                result->distances[v] = result->distances[u] + weight; // обновляем кратчайший путь (длину)
                result->previous[v] = u; // обновляем предшественника
            }
            current = current->next; // переход к следующему ребру
        }
    }
}

// Вывод результатов Дейкстры
void printDijkstraResults(const Graph* g, const DijkstraResult* res, int source) {
    printf("\nРезультаты Дейкстры (от вершины %d):\n", source);
    for (int i = 0; i < g->vertices; i++) {
        printf("До %d: ", i + g->start_index);
        if (res->distances[i] == INF) {
            printf("недостижима\n");
        } else {
            printf("%d\n", res->distances[i]);
        }
    }
}

// Восстановление пути для алгоритма Дейкстры
void getDijkstraPath(const Graph* g, const DijkstraResult* dr, int source, int target, ShortestPath* path) {
    int start_idx = g->start_index;
    int target_idx = target - start_idx;  // индекс конечной вершины в массиве
    int source_idx = source - start_idx;  // индекс начальной вершины
    
    // Очистка пути - подготовка структуры path к заполнению
    path->length = 0;
    path->total_weight = dr->distances[target_idx];
    
    // Если вершина недостижима
    if (dr->distances[target_idx] == INF) {
        return;
    }
    
    // Восстанавливаем путь в обратном порядке
    int stack[MAX_VERTICES];
    int stack_top = 0;
    // 1 -> 3 -> 5 -> 7
    // восстановим путь: (6+1)=7 -> (4+1)=5 -> (2+1)=3 -> (0+1)=1 (-> -1 - всё)
    int current = target_idx; // начинаеь с конечной вершины
    while (current != -1) {
        stack[stack_top++] = current + start_idx;
        current = dr->previous[current]; // переходим к следующему
    }
    
    // Разворачиваем путь в правильном порядке
    path->length = 0;
    for (int i = stack_top - 1; i >= 0; i--) {
        path->path[path->length++] = stack[i];
    }
}

// Вывод пути Дейкстры
void printDijkstraPath(const Graph* g, const DijkstraResult* dr, int source, int target) {
    ShortestPath path;
    getDijkstraPath(g, dr, source, target, &path);
    
    if (path.length == 0) {
        printf("Пути из %d в %d не существует\n", source, target);
        return;
    }
    
    printf("Путь из %d в %d (длина %d): ", source, target, path.total_weight);
    for (int i = 0; i < path.length; i++) {
        printf("%d", path.path[i]);
        if (i < path.length - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}