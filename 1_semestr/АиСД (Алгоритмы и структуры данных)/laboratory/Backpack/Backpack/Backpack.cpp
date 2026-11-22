#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Product {
    string name;
    int weight = 0;
    double price = 0;
};

int main() {
    setlocale(LC_ALL, "rus");

    vector<Product> products;
    int maxWeight = 0;

    cout << "Введите вместимость рюкзака (целое число): ";
    cin >> maxWeight;
    while (maxWeight < 0) {
        cout << "Вместимость не может быть отрицательным числом\n";
        cin >> maxWeight;
    }

    cout << "Ввод доступных товаров (stop - окончание ввода): \n";
    while (true) {
        Product product;

        cout << "Введите название товара: ";
        cin >> product.name;
        if (product.name == "stop") break;

        cout << "Введите вес товара: ";
        cin >> product.weight;
        while (product.weight <= 0) {
            cout << "Вес товара должен быть положительным числом!\n";
            cout << "Введите вес товара: ";
            cin >> product.weight;
        }

        cout << "Введите стоимость товара: ";
        cin >> product.price;
        while (product.price <= 0) {
            cout << "Стоимость товара должна быть положительным числом!\n";
            cout << "Введите стоимость товара: ";
            cin >> product.price;
        }

        products.push_back(product);
    }

    int n = products.size();
    if (n == 0 || maxWeight <= 0) {
        cout << "Нет товаров или вместимость рюкзака равна 0." << endl;
        return 0;
    }

    vector<vector<double>> matrix(n + 1, vector<double>(maxWeight + 1, 0.0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= maxWeight; j++) {
            if (products[i - 1].weight <= j) {
                matrix[i][j] = max(matrix[i - 1][j],
                    matrix[i - 1][j - products[i - 1].weight] + products[i - 1].price);
            }
            else {
                matrix[i][j] = matrix[i - 1][j];
            }
        }
    }

    int w = maxWeight;
    double allPrice = 0;

    cout << "\nРезультат" << endl;
    for (int i = n; i > 0 && w > 0; i--) {
        if (matrix[i][w] != matrix[i - 1][w]) {
            cout << "Взят товар: " << products[i - 1].name
                << " (вес: " << products[i - 1].weight
                << " стоимость: " << products[i - 1].price << ")\n";

            allPrice += products[i - 1].price;
            w -= products[i - 1].weight;
        }
    }

    cout << "ОБЩАЯ СТОИМОСТЬ: " << allPrice << endl;
    return 0;
}
