#pragma once
#define IN_MAX_LEN_TEXT  1024*1024       // максимальный размер исходного кода = 1МВ
#define IN_CODE_ENDL '\n'                // символ конца строки

// таблица проверки входной информации, индекс = код (Windows-1251) символа
// значения IN::F - запрещенный символ, IN::T - разрешенный символ, IN::I -игнорировать (не вводить),
//          если  0 <= значение < 256 - то вводится данное значение
#define IN_CODE_TABLE { \
    /* 0 - 15 */    IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F,'/', IN::F, IN::F, IN::I, IN::F, IN::F, \
    /* 16 - 31 */   IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 32 - 47 */   IN::T, IN::T, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 48 - 63 */   IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 64 - 79 */   IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::T, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 80 - 95 */   IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::T, IN::I, '!',   IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 96 - 111 */  IN::F, IN::F, IN::F, IN::F, IN::T, IN::T, IN::F, IN::F, IN::F, IN::F, IN::F, IN::T, IN::T, IN::F, IN::F, IN::T, \
    /* 112 - 127 */ IN::F, IN::F, IN::T, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 128 - 143 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 144 - 159 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 160 - 175 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 176 - 191 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 192 - 207 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::T, IN::T, IN::F, IN::T, \
    /* 208 - 223 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
    /* 224 - 239 */ IN::F, IN::F, IN::T, IN::F, IN::F, IN::T, IN::F, IN::F, IN::T, IN::F, IN::F, IN::F, IN::F, IN::T, IN::F, IN::F, \
    /* 240 - 255 */ IN::T, IN::F, IN::T, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F  \
}

namespace In
{
    struct IN                        // исходные данные
    {
        enum { T = 1024, F = 2048, I = 4096 };   // T - допустимый символ, F - недопустимый, I - игнорировать, иначе заменить
        int size;                    // размер исходного кода
        int lines;                   // количество строк
        int ignor;                   // количество проигнорированных символов
        unsigned char* text;         // исходный код (Windows - 1251)
        int code[256];               // таблица проверки: T, F, I  новое значение
    };
    IN getin(wchar_t infile[]);      // ввести и проверить входной поток
}