#include <iostream>
#include <vector>
#include <iomanip>
#include "Algoritm.h"

using namespace std;

int main() {

    setlocale(LC_ALL, "rus");
    vector<vector<int>> D = {
        {0,   28,  21,  59, 12,  27},
        {7,   0,   24,  INF, 21,  9},
        {9,   32,  0,   13,  11,  INF},
        {8,   INF, 5,   0,   16,  INF},
        {14,  13,  15,  10,  0,   22},
        {15,  18,  INF, INF,  6,   0}
    };

    int n = D.size();
    vector<vector<int>> S(n, vector<int>(n));

    // Заполнение начальной матрицы S0
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                S[i][j] = 0;
            }
            else {
                S[i][j] = j + 1;
            }
        }
    }

    cout << "Исходные матрицы" << endl;
    ShowMatrix(D, S);

    // использование алгоритма
    floydWarshall(D, S);

    cout << "Итоговые матрицы" << endl;
    ShowMatrix(D, S);

    system("pause");
	return 0;
}