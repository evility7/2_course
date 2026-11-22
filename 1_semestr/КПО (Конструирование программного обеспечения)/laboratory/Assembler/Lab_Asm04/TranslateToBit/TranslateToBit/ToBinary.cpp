#include <iostream>
#include <fstream>
#include <vector>

std::vector<uint8_t> binaryResult;

// Обозначения типов
enum type : uint8_t {
	LONG = 0x01,
    UINT8 = 0x02
};

void addLong(long v) {
	// перевод в последовательноcть байтов
	const uint8_t* pLong = reinterpret_cast<const uint8_t*>(&v);

	// добавление данных
	binaryResult.push_back(LONG);
	binaryResult.insert(binaryResult.end(), pLong, pLong + sizeof(long));
}

void addUInt8(uint8_t v) {
	binaryResult.push_back(UINT8);
	binaryResult.push_back(v);
}
int main() {
	setlocale(LC_ALL, "rus");

	addLong(-123456);
	addLong(0);
	addLong(2147483647);
	addLong(-2147483647 - 1);
	addUInt8(0);
	addUInt8(200);
	addUInt8(111);

	// поток для запись в файл
	std::ofstream f("../data.bin", std::ios::binary);
	f.write(reinterpret_cast<const char*>(binaryResult.data()), binaryResult.size());
	std::cout << "Записано байт: " << binaryResult.size() << "\n";
	system("pause");
	return 1;
}