#include "stdafx.h"
#include "Graph.h"
#include <queue>
#include <stack>
#include <set>
#include <algorithm>

namespace Graph {

	// 1. Список рёбер
	std::vector<int> BFS_List_Edge(const std::vector<Edge>& Graph, int start_node) {
		std::vector<int> order;
		std::queue<int> q;
		std::set<int> visited;

		q.push(start_node);
		visited.insert(start_node);

		while (!q.empty()) {
			int vertex = q.front();
			q.pop();
			order.push_back(vertex);

			std::vector<int> neighbors;

			for (const Edge& member : Graph) {
				int tmp = -1;
				if (member.start == vertex) tmp = member.end;
				else if (member.end == vertex) tmp = member.start;

				if (tmp != -1 && !visited.count(tmp)) {
					neighbors.push_back(tmp);
				}
			}

			std::sort(neighbors.begin(), neighbors.end());

			for (int neighbor : neighbors) {
				if (!visited.count(neighbor)) {
					visited.insert(neighbor);
					q.push(neighbor);
				}
			}
		}
		return order;
	}

	std::vector<int> DFS_List_Edge(const std::vector<Edge>& Graph, int start_node) {
		std::vector<int> order;
		std::stack<int> s;
		std::set<int> visited;

		s.push(start_node);

		while (!s.empty()) {
			int vertex = s.top();
			s.pop();

			if (visited.count(vertex)) {
				continue;
			}

			visited.insert(vertex);
			order.push_back(vertex);

			std::vector<int> neighbors;

			for (const Edge& member : Graph) {
				int tmp = -1;
				if (member.start == vertex) tmp = member.end;
				else if (member.end == vertex) tmp = member.start;

				if (tmp != -1 && !visited.count(tmp)) {
					neighbors.push_back(tmp);
				}
			}

			std::sort(neighbors.rbegin(), neighbors.rend());

			for (int neighbor : neighbors) {
				if (!visited.count(neighbor)) {
					s.push(neighbor);
				}
			}
		}
		return order;
	}

	// 2. Список смежности
	std::vector<int> BFS_List_Adj(const std::vector<std::vector<int>>& List_adj, int start_node) {
		std::vector<int> order;
		std::queue<int> q;
		std::set<int> visited;

		q.push(start_node);
		visited.insert(start_node);

		while (!q.empty()) {
			int vertex = q.front();
			q.pop();
			order.push_back(vertex);

			std::vector<int> neighbors;

			for (int member : List_adj[vertex - 1]) {
				if (!visited.count(member)) {
					visited.insert(member);
					neighbors.push_back(member);
				}
			}

			std::sort(neighbors.begin(), neighbors.end());

			for (int neighbor : neighbors) {
				q.push(neighbor);
			}
		}
		return order;
	}

	std::vector<int> DFS_List_Adj(const std::vector<std::vector<int>>& List_adj, int start_node) {
		std::vector<int> order;
		std::stack<int> s;
		std::set<int> visited;

		s.push(start_node);

		while (!s.empty()) {
			int vertex = s.top();
			s.pop();

			if (visited.count(vertex)) {
				continue;
			}

			visited.insert(vertex);
			order.push_back(vertex);

			std::vector<int> neighbors;

			for (int member : List_adj[vertex - 1]) {
				if (!visited.count(member)) {
					neighbors.push_back(member);
				}
			}

			std::sort(neighbors.rbegin(), neighbors.rend());

			for (int neighbor : neighbors) {
				if (!visited.count(neighbor)) {
					s.push(neighbor);
				}
			}
		}
		return order;
	}

	// 3. Матрица смежности
	std::vector<int> BFS_Matrix(const std::vector<std::vector<int>>& Matrix, int start_node) {
		std::vector<int> order;
		std::queue<int> q;
		std::set<int> visited;

		int size = static_cast<int>(Matrix.size());
		q.push(start_node);
		visited.insert(start_node);

		while (!q.empty()) {
			int vertex = q.front();
			q.pop();
			order.push_back(vertex);

			for (int i = 0; i < size; i++) {
				if (Matrix[vertex - 1][i] == 1 && !visited.count(i + 1)) {
					visited.insert(i + 1);
					q.push(i + 1);
				}
			}
		}
		return order;
	}

	std::vector<int> DFS_Matrix(const std::vector<std::vector<int>>& Matrix, int start_node) {
		std::vector<int> order;
		std::stack<int> s;
		std::set<int> visited;

		int size = static_cast<int>(Matrix.size());
		s.push(start_node);

		while (!s.empty()) {
			int vertex = s.top();
			s.pop();

			if (visited.count(vertex)) {
				continue;
			}

			visited.insert(vertex);
			order.push_back(vertex);

			for (int i = size - 1; i >= 0; i--) {
				if (Matrix[vertex - 1][i] == 1 && !visited.count(i + 1)) {
					s.push(i + 1);
				}
			}
		}
		return order;
	}
}