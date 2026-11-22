#include "stdafx.h"
#include <iostream>
#include <vector>
#include "Graph.h"

using namespace std;

int main() {
	setlocale(LC_ALL, "rus");

	// Ñïèñîê ð¸áåð
	vector<Graph::Edge> List_Edges = {
		{1, 2}, {2, 1},
		{1, 5}, {5, 1},
		{2, 7}, {7, 2},
		{2, 8}, {8, 2},
		{3, 8}, {8, 3},
		{4, 6}, {6, 4},
		{4, 9}, {9, 4},
		{5, 6}, {6, 5},
		{6, 9}, {9, 6},
		{7, 8}, {8, 7},
		{9, 10}, {10, 9}
	};

	cout << "ÑÏÈÑÎÊ Ð¨ÁÅÐ" << endl;
	vector<int> result = Graph::BFS_List_Edge(List_Edges, 1);
	cout << "BFS (1): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::BFS_List_Edge(List_Edges, 3);
	cout << "BFS (3): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::DFS_List_Edge(List_Edges, 1);
	cout << "DFS (1): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::DFS_List_Edge(List_Edges, 3);
	cout << "DFS (3): ";
	for (int vertex : result) cout << vertex << " ";
	cout << "\n" << endl;

	// Ñïèñîê ñìåæíîñòè (óäàëåíû ñêðûòûå ñèìâîëû íåðàçðûâíûõ ïðîáåëîâ)
	vector<vector<int>> List_adj = {
		{2, 5},       // 1
		{1, 7, 8},    // 2
		{8},          // 3
		{6, 9},       // 4
		{1, 6},       // 5
		{4, 5, 9},    // 6
		{2, 8},       // 7
		{2, 3, 7},    // 8
		{4, 6, 10},   // 9
		{9}           // 10
	};

	cout << "ÑÏÈÑÎÊ ÑÌÅÆÍÎÑÒÈ" << endl;
	result = Graph::BFS_List_Adj(List_adj, 1);
	cout << "BFS (1): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::BFS_List_Adj(List_adj, 3);
	cout << "BFS (3): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::DFS_List_Adj(List_adj, 1);
	cout << "DFS (1): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::DFS_List_Adj(List_adj, 3);
	cout << "DFS (3): ";
	for (int vertex : result) cout << vertex << " ";
	cout << "\n" << endl;

	// Ìàòðèöà ñìåæíîñòè
	int size = 10;
	vector<vector<int>> Matrix(size, vector<int>(size, 0));

	Matrix[0][1] = 1; Matrix[1][0] = 1;
	Matrix[0][4] = 1; Matrix[4][0] = 1;
	Matrix[1][6] = 1; Matrix[6][1] = 1;
	Matrix[1][7] = 1; Matrix[7][1] = 1;
	Matrix[2][7] = 1; Matrix[7][2] = 1;
	Matrix[3][5] = 1; Matrix[5][3] = 1;
	Matrix[3][8] = 1; Matrix[8][3] = 1;
	Matrix[4][5] = 1; Matrix[5][4] = 1;
	Matrix[5][8] = 1; Matrix[8][5] = 1;
	Matrix[6][7] = 1; Matrix[7][6] = 1;
	Matrix[8][9] = 1; Matrix[9][8] = 1;

	cout << "ÌÀÒÐÈÖÀ ÑÌÅÆÍÎÑÒÈ" << endl;
	result = Graph::BFS_Matrix(Matrix, 1);
	cout << "BFS (1): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::BFS_Matrix(Matrix, 3);
	cout << "BFS (3): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::DFS_Matrix(Matrix, 1);
	cout << "DFS (1): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	result = Graph::DFS_Matrix(Matrix, 3);
	cout << "DFS (3): ";
	for (int vertex : result) cout << vertex << " ";
	cout << endl;

	return 0;
}