#pragma once
#include <vector>

namespace Graph {
	struct Edge {
		int start;
		int end;
	};

	// Список рёбер
	std::vector<int> BFS_List_Edge(const std::vector<Edge>& Graph, int start_node);
	std::vector<int> DFS_List_Edge(const std::vector<Edge>& Graph, int start_node);

	// Список смежности
	std::vector<int> BFS_List_Adj(const std::vector<std::vector<int>>& List_adj, int start_node);
	std::vector<int> DFS_List_Adj(const std::vector<std::vector<int>>& List_adj, int start_node);

	// Матрица смежности
	std::vector<int> BFS_Matrix(const std::vector<std::vector<int>>& Matrix, int start_node);
	std::vector<int> DFS_Matrix(const std::vector<std::vector<int>>& Matrix, int start_node);
}