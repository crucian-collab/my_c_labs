#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

#define MAX_VERTICES 20
#define MAX_EDGES 100
#define INF 999999

// Структура для хранения пути
typedef struct {
    int path[MAX_VERTICES];  // вершины пути
    int length;              // длина пути (количество вершин)
    int total_weight;        // общий вес пути
} ShortestPath;

// Структура ребра
typedef struct Edge {
    int to_vertex; // конечная вершина (индекс)
    int weight; 
    struct Edge* next; // следующее ребро в списке
} Edge;

// Структура вершины
typedef struct Vertex {
    int number; // номер вершины
    Edge* edges; //список исходящих ребер
} Vertex;

// Структура для графа
typedef struct {
    int vertices; // кол-во вершин
    int start_index; // начало нумерации (с 0 или с 1)
    Vertex vertex_list[MAX_VERTICES]; // массив вершин
} Graph;

// Структура для матрицы расстояний
typedef struct {
    int matrix[MAX_VERTICES][MAX_VERTICES]; 
    int next[MAX_VERTICES][MAX_VERTICES];  // для восстановления пути
} DistanceMatrix;

// Структура для результатов Дейкстры
typedef struct {
    int distances[MAX_VERTICES]; // кратчайшее расстояние от source до v
    int previous[MAX_VERTICES]; // предыдущая вершина на кратчайшем пути от source до v
} DijkstraResult;

// Функции для работы с графом
Graph* createGraph();
void freeGraph(Graph* g);
int readGraphFromFile(Graph* g, const char* filename);
void printGraph(const Graph* g);

// Алгоритмы
void floydWarshall(const Graph* g, DistanceMatrix* result);
void dijkstra(const Graph* g, int source_vertex, DijkstraResult* result);

// Вспомогательные функции
//void graphToMatrix(const Graph* g, int matrix[MAX_VERTICES][MAX_VERTICES]);
//void printMatrix(const int matrix[MAX_VERTICES][MAX_VERTICES], int n, int start);
//void printFloydResults(const DistanceMatrix* res, int n, int start);
void printDijkstraResults(const Graph* g, const DijkstraResult* res, int source); 

// Восстановление и вывод путей
//void getFloydPath(const Graph* g, const DistanceMatrix* dm, int from, int to, ShortestPath* path);
void printFloydPath(const Graph* g, const DistanceMatrix* dm, int from, int to);
//void getDijkstraPath(const Graph* g, const DijkstraResult* dr, int source, int target, ShortestPath* path);
void printDijkstraPath(const Graph* g, const DijkstraResult* dr, int source, int target);

#endif