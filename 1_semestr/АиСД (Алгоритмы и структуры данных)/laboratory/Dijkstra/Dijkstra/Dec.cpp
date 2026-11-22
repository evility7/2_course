#include "Dec.h"
#include <vector>
#include <iostream>

namespace Dec {

    // 1. Список ребер
    std::vector<int> Dec(const std::vector<Graph::Edge>& Graph, int firstEdge) {
        int maxVertex = 0;
        for (size_t i = 0; i < Graph.size(); i++) {
            maxVertex = std::max({ maxVertex, Graph[i].from, Graph[i].to });
        }
        int vertexCount = maxVertex + 1;

        std::vector<int> visited(vertexCount, 0);
        std::vector<int> result(vertexCount, INT_MAX);

        result[firstEdge] = 0;

        while (std::count(visited.begin(), visited.end(), 1) < vertexCount) {
            int vertex = -1;

            for (size_t i = 0; i < result.size(); i++) {
                if (!visited[i] && (vertex == -1 || result[i] < result[vertex])) {
                    vertex = i;
                }
            }

            if (vertex == -1 || result[vertex] == INT_MAX) {
                break;
            }

            visited[vertex] = 1;

            for (size_t i = 0; i < Graph.size(); i++) {
                if (Graph[i].from == vertex) {
                    int way = result[vertex] + Graph[i].weight;

                    if (way < result[Graph[i].to]) {
                        result[Graph[i].to] = way;
                    }
                }
            }
        }

        return result;
    }

    // 2. Список смежности
    std::vector<int> DecAdjList(const std::vector<std::vector<Graph::AdjNode>>& AdjList, int firstEdge) {
        int vertexCount = AdjList.size();

        std::vector<int> visited(vertexCount, 0);
        std::vector<int> result(vertexCount, INT_MAX);

        result[firstEdge] = 0;

        while (std::count(visited.begin(), visited.end(), 1) < vertexCount) {
            int vertex = -1;

            for (size_t i = 0; i < result.size(); i++) {
                if (!visited[i] && (vertex == -1 || result[i] < result[vertex])) {
                    vertex = i;
                }
            }

            if (vertex == -1 || result[vertex] == INT_MAX) {
                break;
            }

            visited[vertex] = 1;

            for (size_t i = 0; i < AdjList[vertex].size(); i++) {
                int neighbor = AdjList[vertex][i].to;
                int way = result[vertex] + AdjList[vertex][i].weight;

                if (way < result[neighbor]) {
                    result[neighbor] = way;
                }
            }
        }

        return result;
    }

    // 3. Матрица смежности
    std::vector<int> DecMatrix(const std::vector<std::vector<int>>& Matrix, int firstEdge) {
        int vertexCount = Matrix.size();

        std::vector<int> visited(vertexCount, 0);
        std::vector<int> result(vertexCount, INT_MAX);

        result[firstEdge] = 0;

        while (std::count(visited.begin(), visited.end(), 1) < vertexCount) {
            int vertex = -1;

            for (size_t i = 0; i < result.size(); i++) {
                if (!visited[i] && (vertex == -1 || result[i] < result[vertex])) {
                    vertex = i;
                }
            }

            if (vertex == -1 || result[vertex] == INT_MAX) {
                break;
            }

            visited[vertex] = 1;

            for (size_t i = 0; i < Matrix.size(); i++) {
                if (Matrix[vertex][i] != 0) {
                    int way = result[vertex] + Matrix[vertex][i];

                    if (way < result[i]) {
                        result[i] = way;
                    }
                }
            }
        }

        return result;
    }
}