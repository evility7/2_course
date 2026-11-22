#pragma once
#include <iostream>
#include <vector>
#include "Dec.h"

using namespace std;

int main() {
	setlocale(LC_ALL, "rus");

	// Список рёбер
    vector<Graph::Edge> List_Edges = {
        // Ребра от A (0)
        {0, 1, 7},  {1, 0, 7},   // A - B (7)
        {0, 2, 10}, {2, 0, 10},  // A - C (10)
        // Ребра от B (1)
        {1, 5, 9},  {5, 1, 9},   // B - F (9)
        {1, 6, 27}, {6, 1, 27},  // B - G (27)
        // Ребра от C (2)
        {2, 5, 8},  {5, 2, 8},   // C - F (8)
        {2, 4, 31}, {4, 2, 31},  // C - E (31)
        // Ребра от E (4)
        {4, 3, 32}, {3, 4, 32},  // E - D (32)
        // Ребра от F (5)
        {5, 7, 11}, {7, 5, 11},  // F - H (11)
        // Ребра от G (6)
        {6, 8, 15}, {8, 6, 15},  // G - I (15)
        // Ребра от H (7)
        {7, 3, 17}, {3, 7, 17},  // H - D (17)
        {7, 8, 15}, {8, 7, 15},  // H - I (15)
        // Ребра от D (3)
        {3, 8, 21}, {8, 3, 21}   // D - I (21)
    };

    vector<vector<Graph::AdjNode>> List_adj = {
        {{1, 7}, {2, 10}},                 
        {{0, 7}, {5, 9}, {6, 27}},        
        {{0, 10}, {5, 8}, {4, 31}},        
        {{4, 32}, {7, 17}, {8, 21}},      
        {{2, 31}, {3, 32}},              
        {{1, 9}, {2, 8}, {7, 11}},        
        {{1, 27}, {8, 15}},             
        {{5, 11}, {3, 17}, {8, 15}},      
        {{6, 15}, {7, 15}, {3, 21}}    
    };

    int size = 9; 
    vector<vector<int>> Matrix(size, vector<int>(size, 0));

    // Заполнение матрицы весами рёбер графа
    Matrix[0][1] = 7;  Matrix[1][0] = 7;   // A - B
    Matrix[0][2] = 10; Matrix[2][0] = 10;  // A - C
    Matrix[1][5] = 9;  Matrix[5][1] = 9;   // B - F
    Matrix[1][6] = 27; Matrix[6][1] = 27;  // B - G
    Matrix[2][5] = 8;  Matrix[5][2] = 8;   // C - F
    Matrix[2][4] = 31; Matrix[4][2] = 31;  // C - E
    Matrix[4][3] = 32; Matrix[3][4] = 32;  // E - D
    Matrix[5][7] = 11; Matrix[7][5] = 11;  // F - H
    Matrix[6][8] = 15; Matrix[8][6] = 15;  // G - I
    Matrix[7][3] = 17; Matrix[3][7] = 17;  // H - D
    Matrix[7][8] = 15; Matrix[8][7] = 15;  // H - I
    Matrix[3][8] = 21; Matrix[8][3] = 21;  // D - I

    vector<int> resEdges = Dec::Dec(List_Edges, 0);
    vector<int> resAdj = Dec::DecAdjList(List_adj, 0);
    vector<int> resMatrix = Dec::DecMatrix(Matrix, 0);

    // Простой вывод результатов
    cout << "Вершина\tСписок ребер\tСписок смежности\tМатрица" << endl;
    for (size_t i = 0; i < resEdges.size(); i++) {
        cout << i << "\t"
            << resEdges[i] << "\t\t"
            << resAdj[i] << "\t\t\t"
            << resMatrix[i] << endl;
    }
	return 0;
}