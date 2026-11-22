#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    setlocale(LC_ALL, "rus");
    int n = 0;
    cout << "Введите количество элементов исходной последовательности\n";
    cin >> n;

    vector<int> numbers(n);
        cout << "Введите элементы последовательности: \n";
        for (int i = 0; i < n; i++) {
            cin >> numbers[i];
        }

        // создание массивов
        vector<int> positionInResult(n, 1);
        vector<int> position(n, -1);
        vector<int> result;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (numbers[i] > numbers[j] && positionInResult[j] + 1 > positionInResult[i]) {
                    positionInResult[i] = positionInResult[j] + 1;
                    position[i] = j;
                }
            }
        }

        // Сборка подпоследовательности (с position)
        int start = 0;
        for (int i = 0; i < positionInResult.size(); i++) {
            if (positionInResult[i] > positionInResult[start]) {
                start = i;
            }
        }

        cout << "Длина подпоследовательности: " << positionInResult[start] << "\n";

        int curr = start;
        while (curr != -1) {
            result.push_back(numbers[curr]);
            curr = position[curr];
        }

        reverse(result.begin(), result.end());

        // вывод результата
        for (int i = 0; i < result.size(); i++) {
            cout << result[i] << " ";
        }
        cout << endl;
}
