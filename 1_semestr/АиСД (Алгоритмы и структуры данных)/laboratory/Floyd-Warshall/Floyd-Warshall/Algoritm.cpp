#include "Algoritm.h"
#include <vector>

using namespace std;
void floydWarshall(vector<vector<int>>& D, vector<vector<int>>& S) {
    int n = D.size();

    // алгоритм
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (D[i][k] + D[k][j] < D[i][j]) {
                    D[i][j] = D[i][k] + D[k][j];
                    S[i][j] = S[i][k];
                }
            }
        }
    }
}

// вывод матриц
    void ShowMatrix(vector<vector<int>>&D, vector<vector<int>>&S) {
        int n = D.size();

        // матрица длин путей
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (D[i][j] == INF)
                    cout << setw(5) << "INF";
                else
                    cout << setw(5) << D[i][j];
            }
            cout << endl;
        }
        cout << endl;

        // матрица вершин прохождения
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cout << setw(5) << S[i][j];
            }
            cout << endl;
        }
        cout << endl;
    }