#include <iostream>
#include <vector>
#include <set>

using namespace std;

void ShowMatrix(vector<vector<int>>& matrix, int V);
vector<vector<int>> Prima(vector<vector<int>>& matrix, int V);
vector<vector<int>> Krascala(vector<vector<int>>& matrix, int V);

int main()
{
    setlocale(LC_ALL, "rus");
    const int V = 8;

    vector<vector<int>> weightMatrix = {
        {  0,  2,  0,  8,  2,  0,  0,  0 }, // v1
        {  2,  0,  3, 10,  5,  0,  0,  0 }, // v2
        {  0,  3,  0,  0, 12,  0,  0,  7 }, // v3
        {  8, 10,  0,  0, 14,  3,  1,  0 }, // v4
        {  2,  5, 12, 14,  0, 11,  4,  8 }, // v5
        {  0,  0,  0,  3, 11,  0,  6,  0 }, // v6
        {  0,  0,  0,  1,  4,  6,  0,  9 }, // v7
        {  0,  0,  7,  0,  8,  0,  9,  0 }  // v8
    };

    cout << "Алгоритм Прима" << endl;
    vector<vector<int>> primaResult = Prima(weightMatrix, V);
    ShowMatrix(primaResult, V);

    cout << "Алгоритм Краскала" << endl;
    vector<vector<int>> ResultKrascala = Krascala(weightMatrix, V);
    ShowMatrix(ResultKrascala, V);
    system("pause");
}

void ShowMatrix(vector<vector<int>>& matrix, int V) {

    // матрица длин путей
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
}

vector<vector<int>> Prima(vector<vector<int>>& matrix, int V) {

    vector<vector<int>> resultMatrix(V, vector<int>(V, 0));

    set<int> place; // посещенные вершины

    place.insert(0);

    while (place.size() < V) {

        int minimum = INT_MAX;
        int from = -1;
        int to = -1;

        // поиск минимума
        for (int vertex : place) {
            for (int i = 0; i < V; i++) {
                if (matrix[vertex][i] != 0 && matrix[vertex][i] < minimum && place.count(i) == 0) {
                    minimum = matrix[vertex][i];
                    from = vertex;
                    to = i;
                }
            }
        }

        if (minimum == INT_MAX) break;

        resultMatrix[from][to] = minimum;
        resultMatrix[to][from] = minimum; // так как граф неориентированный

        place.insert(to);
    }

    return resultMatrix;
}
vector<vector<int>> Krascala(vector<vector<int>>& matrix, int V) {
    vector<vector<int>> resultMatrix(V, vector<int>(V, 0));

    vector<set<int>> subset(V);

    for (int i = 0; i < V; i++) {
        subset[i].insert(i);
    }

    int counter_edges = 0;
    while (counter_edges < V) {
        int minimum = INT_MAX;
        int from = -1;
        int to = -1;
        int min_i_group = -1;
        int min_j_group = -1;

        // поиск минимума 
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (matrix[i][j] != 0 && matrix[i][j] < minimum) {
                    int group_i = -1;
                    int group_j = -1;
                    for (int k = 0; k < V; k++) {
                        if (subset[k].count(i)) { group_i = k; }
                        if (subset[k].count(j)) { group_j = k; }
                    }

                    if (group_i != group_j) {
                        minimum = matrix[i][j];
                        from = i;
                        to = j;
                        min_i_group = group_i;
                        min_j_group = group_j;
                    }
                }
            }
        }

        if (minimum == INT_MAX) break;
        
        resultMatrix[from][to] = minimum;
        resultMatrix[to][from] = minimum;
        counter_edges++;

        // объединение групп
        subset[min_i_group].insert(subset[min_j_group].begin(), subset[min_j_group].end());
        subset[min_j_group].clear();
    }
    
    return resultMatrix;
}
