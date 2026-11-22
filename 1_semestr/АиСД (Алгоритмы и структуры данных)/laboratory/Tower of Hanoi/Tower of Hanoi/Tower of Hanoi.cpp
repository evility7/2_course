#include <iostream>

using namespace std;

void hanoi(int i, int k, int n)
{
	if (n == 1) {
		cout << "Переместить диск 1 с " << i << " на " << k << ".\n";
	}
	else {
		int tmp = 6 - i - k;
		hanoi(i, tmp, n - 1);
		cout << "Переместить диск " << n << " с " << i << " на " << k << ".\n";
		hanoi(tmp, k, n - 1);
	}
}

void main() {
	setlocale(LC_ALL, "rus");
	int i = 0, k = 0;
	double n = 0;
	while (true) {
		cout << "Введите количество дисков: ";
		cin >> n;
		cout << "Введите конечный стержень стержень (1-3): ";
		cin >> k;
		cout << "Введите номер исходного столба (1-3), отличный от конечного: ";
		cin >> i;

		if (cin.fail() || n <= 0 || k < 1 || k > 3 || i < 1 || i > 3) {
			cout << "\nОшибка! Введены некорректные данные или символы. Попробуйте снова.\n\n";

			cin.clear();
			cin.ignore();
			continue;
		}
	if (k == i) {
		cout << "Измените номер исходного столба, чтобы продолжить: ";
		continue;
	}
	break;
	}
	
	hanoi(i, k, n);
}