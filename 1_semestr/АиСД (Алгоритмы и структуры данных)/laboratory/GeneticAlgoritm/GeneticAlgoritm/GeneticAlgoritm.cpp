#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

const int COUNT_CHILDREN_IN_PARE = 2;

class Element {
public:

    vector<int> way;
    int way_count;
    Element(vector<int>& w, int c) {
        way = w;
        way_count = c;
    }
    Element() {
        way = {};
        way_count = 0;
    }
};

class Graph {
private:
    vector<vector<int>> adjMatrix;
public:
    Graph(int size) {
        adjMatrix.assign(size, vector<int>(size, -1));
        for (int i = 0; i < size; ++i) {
            adjMatrix[i][i] = 0;
        }
    }

    int size() const {
        return adjMatrix.size();
    }

    void addEdge(int i, int j, int price) {
        if (i >= 0 && i < adjMatrix.size() && j >= 0 && j < adjMatrix.size() && i != j && price >= 0) {
            adjMatrix[i][j] = price;
        }
    }

    void removeEdge(int i, int j) {
        if (i >= 0 && i < adjMatrix.size() && j >= 0 && j < adjMatrix.size() && i != j) {
            adjMatrix[i][j] = -1;
        }
    }

    void addCity() {
        int newSize = adjMatrix.size() + 1;
        for (auto& row : adjMatrix) {
            row.push_back(-1);
        }
        adjMatrix.push_back(vector<int>(newSize, -1));
        adjMatrix[newSize - 1][newSize - 1] = 0;
    }

    void removeCity(int cityIndex) {
        if (cityIndex >= 0 && cityIndex < adjMatrix.size()) {
            adjMatrix.erase(adjMatrix.begin() + cityIndex);

            for (auto& row : adjMatrix) {
                row.erase(row.begin() + cityIndex);
            }
        }
    }
    int getWeight(int u, int v) const {
        return adjMatrix[u][v];
    }
};

    int calculateWay(const vector<int>& path, const Graph& graph) {
        int result = 0;
        int n = graph.size();
        for (int i = 0; i < n - 1; ++i) {
            int w = graph.getWeight(path[i], path[i + 1]);
            if (w == -1) return 1e9;
            result += w;
        }

        int back = graph.getWeight(path[n - 1], path[0]);
        if (back == -1) return 1e9;
        result += back;

        return result;
    }

    Element createRandomElement(const Graph& graph) {
        int size = graph.size();
        vector<int> path(size);
        for (int i = 0; i < size; i++) {
            path[i] = i;
        }
        
        for (int i = 1; i < size; i++) {
            int j = i + rand() % ((size - i));
            swap(path[i], path[j]);
        }

        return { path, calculateWay(path, graph) };
    }

    vector<Element> crossover(Element& p1, Element& p2, Graph& graph) {
        int size = graph.size();
        int breakPoint = 1 + rand() % (p1.way.size() - 2);

        auto makeChild = [&](Element& p1, Element& p2) {
            Element child;
            vector<bool> visited(size, false);

            for (int i = 0; i <= breakPoint; i++) {
                child.way.push_back(p1.way[i]);
                visited[p1.way[i]] = true;
            }

            for (int j = breakPoint + 1; j < size; j++) {
                if (!visited[p2.way[j]]) {
                    child.way.push_back(p2.way[j]);
                    visited[p2.way[j]] = true;
                }
            }

            for (int j = breakPoint + 1; j < size; j++) {
                if (!visited[p1.way[j]]) {
                    child.way.push_back(p1.way[j]);
                }
            }

            child.way_count = calculateWay(child.way, graph);
            return child;
            };

        return { makeChild(p1, p2), makeChild(p2, p1) };
    }

    void mutate(Element& el, Graph& graph) {
        int i = 1 + rand() % (el.way.size() - 1);
        int j = 1 + rand() % (el.way.size() - 1);
        swap(el.way[i], el.way[j]);
        el.way_count = calculateWay(el.way, graph);
    }

    void printWay(Element& el) {
        for (int city : el.way) {
            cout << city << " -> ";
        }
        if (el.way_count >= 1e9) {
            cout << "Цена пути: нет маршрута (тупик)\n";
        }
        else {
            cout << "Цена пути " << el.way_count << "\n";
        }
    }

int main()
{
    setlocale(LC_ALL, "rus");

    srand(time(nullptr));
    int size = 0;
    int count_children = 0;
    int percent_mutation = 0;
    int evolution = 0;

    cout << "Введите размер популяции: ";
    cin >> size;
    while (size <= 0) {
        cout << "Количество размер популяции должен быть числом >0!\nПопробуйте ещё раз: ";
        cin >> size;
    }

    cout << "Введите количество эволюций: ";
    cin >> evolution;

    while (evolution < 0) {
        cout << "Количество эволюций должно быть положительным числом!\nПопробуйте ещё раз: ";
        cin >> evolution;
    }

    cout << "Введите количество потомков при скрещивании(чётное число, т.к. 2 родителя -> 2 потомка): ";
    cin >> count_children;
    while (count_children <= 0 || count_children % 2 != 0) {
        cout << "Количество потомков должно быть чётным числом >0 !\nПопробуйте ещё раз: ";
        cin >> count_children;
    }

    cout << "Введите процент мутаций: ";
    cin >> percent_mutation;

    while (percent_mutation < 0 || percent_mutation > 100) {
        cout << "Процент мутаций должен находиться в диапазоне от 0 до 100!\nПопробуйте ещё раз: ";
        cin >> percent_mutation;
    }

   /* vector<vector<int>> matrix = {
        {0,  25, 40, 31, 27},
        {5,  0,  17, 30, 25},
        {19, 15, 0,  6,  1},
        {9,  50, 24, 0,  6},
        {22, 8,  7,  10, 0}
    };*/

    vector<vector<int>> matrix = {
    {  0,  4,  2,  8,  6,  6, -1,  4 },
    {  6,  0,  7, -1,  9, 10,  3,  8 },
    {  6,  3,  0,  6, 10,  7, 10, 12 },
    { -1, 11,  4,  0,  9,  2, 11, -1 },
    {  8,  4,  7,  5,  0,  8,  7,  2 },
    {  1,  7,  8, -1,  3,  0,  2,  8 },
    { 12,  6, 10,  9, -1,  7,  0,  4 },
    {  5,  1,  8,  3,  7, 10,  5,  0 }
    };

    Graph graph(matrix.size());
    
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix.size(); j++) {
            graph.addEdge(i, j, matrix[i][j]);
        }
    }

    vector<Element> population;

    for (int i = 0; i < size; i++) {
        population.push_back(createRandomElement(graph));
    }

    auto sortPop = [&](vector<Element>& pop) {
        sort(pop.begin(), pop.end(), [](const Element& a, const Element& b) {
            return a.way_count < b.way_count;
            });
        };

    sortPop(population);

    
    for (int i = 0; i < evolution; i++) {

        
        for (int p = 0; p < count_children / 2; p++) {
            int p1_index = rand() % size;
            int p2_index = rand() % size;
            while (p1_index == p2_index && size > 1) {
                p2_index = rand() % size;
            }

            vector<Element> pair = crossover(population[p1_index], population[p2_index], graph);

            
            if (rand() % 100 < percent_mutation) {
                mutate(pair[0], graph);
            }

            if (rand() % 100 < percent_mutation) {
                mutate(pair[1], graph);
            }

            population.insert(population.end(), pair.begin(), pair.end());
        }

        sortPop(population);
        population.resize(size);
        cout << "Поколение №" << i << " ИТОГ: ";
        printWay(population[0]);
    }

    cout << "ИТОГ\n";
    for (int i = 0; i < size; i++) {
        cout << i << ": ";
        printWay(population[i]);
    }

    cout << "\nЛУЧШИЙ МАРШРУТ: ";
    printWay(population[0]);


   /* cout << "\nПРОСТО RANDOM\n";
    int totalEvaluations = size + evolution * count_children;
    vector<Element> elements;

    for (int i = 0; i < totalEvaluations; i++) {
        elements.push_back(createRandomElement(graph));
    }

    sortPop(elements);
    elements.resize(size);

    cout << "Топ-" << size << " случайных маршрутов:\n";
    for (int i = 0; i < size; i++) {
        cout << i << ": ";
        printWay(elements[i]);
    }

    cout << "\nЛУЧШИЙ МАРШРУТ (RANDOM): ";
    printWay(elements[0]);*/
}