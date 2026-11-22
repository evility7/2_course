#pragma execution_character_set("utf-8") // сохранение текста в кодировке UTF-8

#include <iostream>
#include <queue>
#include <vector>
#include <map>
#include <iomanip>
#include <string>
#include <clocale>

struct Node {
	std::string ch;
	double price;
	Node* left;
	Node* right;

	Node(std::string ch, double pr) { // конструктор для добавление листьев с символами
		this->ch = ch;
		this->price = pr;
		left = nullptr;
		right = nullptr;
	}

	Node(double price, Node* left, Node* right) { // конструктор для родителей
		ch = "";
		this->price = price;
		this->left = left;
		this->right = right;

	}
};

Node* getXoffmanTree(std::string userStr) {
	std::map<std::string, int> map;

	auto cmp = [](Node* left, Node* right) {
		return left->price > right->price;
		};

	std::priority_queue<Node*, std::vector<Node*>, decltype(cmp)> pq(cmp);

	for (size_t i = 0; i < userStr.length();) {
		std::string s = "";
		if ((userStr[i] & 0x80) == 0) { s += userStr[i]; i += 1; } // английский символ
		else { s += userStr[i]; s += userStr[i + 1]; i += 2; } // русский символ
		map[s]++;
	}

	for (auto const& element : map) { 
		Node* node = new Node(element.first, element.second);
		pq.push(node);
	}


	while (pq.size() > 1) {
		Node* leftChild = pq.top();
		pq.pop();

		Node* rightChild = pq.top();
		pq.pop();

		Node* parent = new Node(leftChild->price + rightChild->price, leftChild, rightChild);

		pq.push(parent);
	}

	Node* root = pq.top();
	pq.pop();

	return root;
}

// вывод таблицы символ -> количество повторений
void printCountOfSymbols(std::string userStr) {
	std::map<std::string, int> map;

	for (size_t i = 0; i < userStr.length();) {
		std::string s = "";
		if ((userStr[i] & 0x80) == 0) { s += userStr[i]; i += 1; }
		else { s += userStr[i]; s += userStr[i + 1]; i += 2; }
		map[s]++;
	}

	if (map.empty()) return;

	std::cout << "\nКоличество символов\n";
	for (auto const& element : map) {
		std::string displayCh = element.first;
		if (displayCh == " ") displayCh = "' '";

		std::cout << displayCh << " -> " << element.second << '\n';
	}
}

void getCodeSumbolsTable(Node* root, std::string code, std::map<std::string, std::string>& CodeXoffmanTable) {
	if (root == nullptr) return;

	if (root->left == nullptr && root->right == nullptr) {
		CodeXoffmanTable[root->ch] = code;
	}

	getCodeSumbolsTable(root->left, code + '0', CodeXoffmanTable);
	getCodeSumbolsTable(root->right, code + '1', CodeXoffmanTable);
}

// вывод таблицы символ -> код
void printHuffmanCodes(Node* root) {
	if (!root) return;

	std::map<std::string, std::string> huffmanCodes;

	if (!root->left && !root->right) {
		huffmanCodes[root->ch] = "0";
	}
	else {
		getCodeSumbolsTable(root, "", huffmanCodes);
	}

	std::cout << "\nКоды символов\n";
	for (auto const& el : huffmanCodes) {
		std::string displayCh = el.first;
		if (displayCh == " ") displayCh = "' '";

		std::cout << displayCh << " -> " << el.second << '\n';
	}
}

// вывод итогового результата
void printOutputSequence(std::string userStr, Node* root) {
	if (!root || userStr.empty()) return;

	std::map<std::string, std::string> huffmanCodes;
	if (!root->left && !root->right) {
		huffmanCodes[root->ch] = "0";
	}
	else {
		getCodeSumbolsTable(root, "", huffmanCodes);
	}

	std::string outputStr = "";
	for (size_t i = 0; i < userStr.length();) {
		std::string s = "";
		if ((userStr[i] & 0x80) == 0) { s += userStr[i]; i += 1; } // если анлийский символ
		else { s += userStr[i]; s += userStr[i + 1]; i += 2; } // если русский символ
		outputStr += huffmanCodes[s];
	}

	std::cout << "Результат: " << outputStr << "\n";
}

int main()
{

#ifdef _WIN32
	system("chcp 65001 > nul");
#endif
	setlocale(LC_ALL, ".utf8");

	std::string userStr = "";
	std::cout << "Введите строку: ";
	std::getline(std::cin, userStr);

	// построение дерева
	Node* root = getXoffmanTree(userStr);

	// вывод таблицы встречаемости символов
	printCountOfSymbols(userStr);

	// вывод таблицы символ - код
	printHuffmanCodes(root);

	// вывод итоговой последовательности
	printOutputSequence(userStr, root);
}
