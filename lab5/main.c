#include "graph.h"
#include <stdio.h>

int main() {
    printf("=== Алгоритмы поиска кратчайших путей ===\n\n");
    
    // 1. Создаем граф
    Graph* graph = createGraph();
    if (!graph) {
        printf("Ошибка создания графа!\n");
        return 1;
    }
    
    // 2. Загружаем граф из файла
    if (readGraphFromFile(graph, "graph.txt") != 0) {
        freeGraph(graph);
        return 1;
    }
    
    // 3. Выводим структуру графа
    printGraph(graph);
    
    // 4. Алгоритм Флойда
    printf("\n--- Алгоритм Флойда-Уоршелла ---\n");
    DistanceMatrix floyd_result;
    floydWarshall(graph, &floyd_result);
    
    printf("Матрица кратчайших расстояний:\n");
    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->vertices; j++) {
            if (floyd_result.matrix[i][j] == INF) {
                printf(" INF");
            } else {
                printf("%4d", floyd_result.matrix[i][j]);
            }
        }
        printf("\n");
    }
    
    // 5. Алгоритм Дейкстры
    printf("\n--- Алгоритм Дейкстры ---\n");
    DijkstraResult dijkstra_result;
    int start_vertex = 1; // Первая вершина
    
    dijkstra(graph, start_vertex, &dijkstra_result);
    printDijkstraResults(graph, &dijkstra_result, start_vertex);
    
    // 6, Вывод нашего пути 
    printf("\n--- Кратчайший путь ---\n");
    int from = 1, to = 7;

    // 1: Используя Флойда
    printf("\n1. Используя алгоритм Флойда-Уоршелла:\n");
    printFloydPath(graph, &floyd_result, from, to);

    // 2: Используя Дейкстру
    printf("\n2. Используя алгоритм Дейкстры:\n");
    printDijkstraPath(graph, &dijkstra_result, from, to);

    // 7. Очистка
    freeGraph(graph);
    printf("\nПрограмма завершена успешно!\n");
    
    return 0;
}