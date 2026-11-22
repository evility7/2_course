#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

enum type : uint8_t {
    LONG = 0x01,
    UINT8 = 0x02
};

int main()
{
    setlocale(LC_ALL, "rus");
    // открытие файла в бинарным кодом
    ifstream in("../data.bin", ios::binary);
    if (!in) { cerr << "Нет data.bin\n"; return 1; }

    // вычисление размера файла
    in.seekg(0, std::ios::end);
    std::streampos fileSize = in.tellg();
    in.seekg(0, std::ios::beg);

    vector<uint8_t> buffer(fileSize);

    if (fileSize > 0) {
        in.read(reinterpret_cast<char*>(buffer.data()), fileSize);
    }
    in.close();

    std::ofstream asmFile("result.asm");

    if (!asmFile) {
        std::cerr << "Не удалось создать файл для записи!\n";
        return 1;
    }

    // ввод шапки
    asmFile << ".586P\n";
    asmFile << ".MODEL FLAT, STDCALL\n";
    asmFile << ".STACK 4096\n";
    asmFile << ".CONST\n";
    asmFile << ".DATA\n\n";

    // ввод данных
    size_t endPointer = 0;
    int counterLong = 1;
    int counterByte = 1;

    //чтение буфера
    while (endPointer < buffer.size()) {
        uint8_t type = buffer[endPointer++];

        switch (type) {
        case  LONG:
        {
            if (endPointer + sizeof(long) > buffer.size()) {
                std::cerr << "Ошибка: неожиданный конец файла при чтении LONG\n";
                return 1;
            }

            long val = *reinterpret_cast<const long*>(&buffer[endPointer]);
            asmFile << "type_log_" << counterLong << " SDWORD " << val << "    ; переменная типа long (4 байта)\n";

            endPointer += sizeof(long);
            counterLong++;
            break;
        }
        case UINT8:
        {
            if (endPointer >= buffer.size()) {
                std::cerr << "Ошибка: файл поврежден, не хватает байт для UINT8\n";
                return 1;
            }

            uint8_t val = buffer[endPointer++];
            asmFile << "lit_byte_" << counterByte << " BYTE " << static_cast<int>(val) << "  ; Беззнаковый литерал (1 байт)\n";

            counterByte++;
            break;
        }
        default: {
            std::cerr << "Неизвестный маркер типа: " << static_cast<int>(type) << "\n";
            return 1;
        }
        }
    }

    asmFile << "\n.CODE\n";
    asmFile << "main PROC\n";
    asmFile << "START:\n";
    asmFile << "    mov eax, type_log_1         ; Загружаем long в регистр EAX\n";
    asmFile << "    mov bl, lit_byte_1          ; Загружаем литерал в регистр BL\n";
    asmFile << "    ret\n";
    asmFile << "main ENDP\n";
    asmFile << "end main\n";

    // Закрываем файл
    asmFile.close();

    std::cout << "Файл result.asm сгенерирован!\n";
}
