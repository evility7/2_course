#include "stdafx.h"
#include "Lexical.h"
#include "FST.h"
#include "Error.h"
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cstdio>
#include <climits>

namespace LEX
{
    // Статическая переменная для отслеживания начала текущей функции/области видимости в IT
    static int current_scope_start_idx = 0;

    // Обработка идентификаторов
    int ProcessIdentifier(const char* token, LT::LexTable& lextable,
        IT::IdTable& idtable, IT::IDDATATYPE current_type, IT::IDTYPE current_idtype)
    {
        // Поиск существующего идентификатора в текущей области видимости
        int existing_idx = TI_NULLIDX;
        for (int i = current_scope_start_idx; i < idtable.size; i++)
        {
            if (std::strcmp(idtable.table[i].id, token) == 0)
            {
                existing_idx = i;
                break;
            }
        }

        if (existing_idx != TI_NULLIDX)
        {
            return existing_idx;
        }

        // Создание новой записи переменной или параметра
        IT::Entry itEntry;
        std::memset(&itEntry, 0, sizeof(itEntry));
        itEntry.idxfirstLE = lextable.size;
        strncpy_s(itEntry.id, sizeof(itEntry.id), token, _TRUNCATE);

        itEntry.idtype = current_idtype;    // Тип идентификатора (V, F, P)
        itEntry.iddatatype = current_type; // Контекстный тип (INT/STR)

        IT::Add(idtable, itEntry);
        return idtable.size - 1;
    }

    // Обработка числовых литералов
    int ProcessNumericLiteral(const char* token, int line, LT::LexTable& lextable, IT::IdTable& idtable)
    {
        // Поиск существующего литерала в IT
        int existing_idx = IT::IsId(idtable, const_cast<char*>(token));
        if (existing_idx != TI_NULLIDX)
        {
            return existing_idx;
        }

        // Преобразование в число и валидация границ int
        errno = 0;
        char* endptr = nullptr;
        long val = std::strtol(token, &endptr, 10);

        if (errno == ERANGE || val > INT_MAX || val < INT_MIN)
        {
            throw ERROR_THROW_IN(102, line, 1); // Переполнение числа
        }

        // Создание новой записи литерала
        IT::Entry itEntry;
        std::memset(&itEntry, 0, sizeof(itEntry));
        itEntry.idxfirstLE = lextable.size;
        strncpy_s(itEntry.id, sizeof(itEntry.id), token, _TRUNCATE);

        itEntry.idtype = IT::L;
        itEntry.iddatatype = IT::INT;
        itEntry.value.vint = static_cast<int>(val);

        IT::Add(idtable, itEntry);
        return idtable.size - 1;
    }

    // Обработка строковых литералов в кавычках
    void ProcessStringLiteral(In::IN& in, int& i, int current_line,
        LT::LexTable& lextable, IT::IdTable& idtable)
    {
        char str_buf[TI_STR_MAXSIZE] = "";
        int str_len = 0;
        i++; // Пропуск открывающей кавычки

        // Чтение содержимого строки
        while (i < in.size && in.text[i] != '\'' && in.text[i] != IN_CODE_ENDL)
        {
            if (str_len >= TI_STR_MAXSIZE - 1)
            {
                throw ERROR_THROW_IN(105, current_line, str_len + 1); // Ошибка длины строки
            }
            str_buf[str_len++] = in.text[i];
            i++;
        }

        // Проверка закрывающей кавычки
        if (i >= in.size || in.text[i] != '\'')
        {
            throw ERROR_THROW_IN(101, current_line, str_len + 1); // Незакрытый литерал
        }

        str_buf[str_len] = '\0';

        // Создание записи строкового литерала в IT
        IT::Entry itEntry;
        std::memset(&itEntry, 0, sizeof(itEntry));
        itEntry.idxfirstLE = lextable.size;
        itEntry.idtype = IT::L;
        itEntry.iddatatype = IT::STR;

        itEntry.value.vstr->len = static_cast<char>(str_len);
        strncpy_s(itEntry.value.vstr->str, TI_STR_MAXSIZE, str_buf, _TRUNCATE);

        snprintf(itEntry.id, sizeof(itEntry.id), "L%d", idtable.size + 1);

        IT::Add(idtable, itEntry);

        // Создание лексемы 'l' в LT
        LT::Entry entry;
        entry.sn = current_line;
        entry.lexema[0] = LEX_LITERAL;
        entry.lexema[1] = '\0';
        entry.idxTI = idtable.size - 1;

        LT::Add(lextable, entry);
    }

    // Определение лексемы для токена
    LT::Entry AnalyzeToken(const char* token, int line, LT::LexTable& lextable,
        IT::IdTable& idtable, IT::IDDATATYPE current_type, IT::IDTYPE current_idtype)
    {
        LT::Entry entry;
        entry.sn = line;
        entry.idxTI = LT_TI_NULLIDX;
        entry.lexema[0] = '\0';
        entry.lexema[1] = '\0';

        if (token == nullptr || token[0] == '\0')
            return entry;

        // Одиночные символы (операторы и разделители)
        if (std::strlen(token) == 1)
        {
            char symbol_lex = FST::IdentifySymbol(token[0]);
            if (symbol_lex != '\0')
            {
                entry.lexema[0] = symbol_lex;
                if (symbol_lex == LEX_PLUS) {
                    entry.op = token[0];
                }

                return entry;
            }
        }

        // Распознавание через конечные автоматы (FST)
        for (size_t i = 0; i < FST::FST_TABLE_SIZE; i++)
        {
            FST::FST fst = FST::FST_TABLE[i].createFST(token);

            if (FST::execute(fst))
            {
                entry.lexema[0] = FST::FST_TABLE[i].lexeme;

                // Перенаправление на соответствующие функции
                if (entry.lexema[0] == LEX_ID)
                {
                    entry.idxTI = ProcessIdentifier(token, lextable, idtable, current_type, current_idtype);
                }
                else if (entry.lexema[0] == LEX_LITERAL)
                {
                    entry.idxTI = ProcessNumericLiteral(token, line, lextable, idtable);
                }

                return entry;
            }
        }

        // Ошибка: токен не распознан
        throw ERROR_THROW_IN(118, line, 1);
    }

    // Сброс накапливаемого буфера
    void FlushTokenBuffer(char* token_buf, int& buf_idx, int line,
        LT::LexTable& lextable, IT::IdTable& idtable,
        IT::IDDATATYPE& current_type, bool& line_has_tokens,
        bool& expect_function, bool& in_parameters, IT::IDTYPE& current_idtype)
    {
        if (buf_idx <= 0) return;

        token_buf[buf_idx] = '\0';

        // Переключение текущего типа данных
        if (std::strcmp(token_buf, "integer") == 0)     current_type = IT::INT;
        else if (std::strcmp(token_buf, "string") == 0)    current_type = IT::STR;

        // Определение вида идентификатора на основе текущего состояния
        if (expect_function)
        {
            current_idtype = IT::F;
            expect_function = false;
        }
        else if (in_parameters)
        {
            current_idtype = IT::P;
        }
        else
        {
            current_idtype = IT::V;
        }

        // Анализ токена и запись в LT
        LT::Entry entry = AnalyzeToken(token_buf, line, lextable, idtable, current_type, current_idtype);
        LT::Add(lextable, entry);

        if (std::strcmp(token_buf, "function") == 0)
        {
            expect_function = true;
            current_scope_start_idx = idtable.size; // Обновляем границу области видимости для новой функции
        }

        buf_idx = 0;
        line_has_tokens = true;
    }

    // Главный цикл сканирования
    void Analyze(In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable)
    {
        int current_line = 1;
        char token_buf[256] = "";
        int buf_idx = 0;

        current_scope_start_idx = 0;
        IT::IDDATATYPE current_type = IT::INT; // Базовый тип по умолчанию
        IT::IDTYPE current_idtype = IT::V;     // Базовый тип идентификатора по умолчанию
        bool line_has_tokens = false;
        bool expect_function = false;          // Флаг функции
        bool in_parameters = false;            // Флаг нахождения внутри параметров

        for (int i = 0; i < in.size; i++)
        {
            unsigned char ch = in.text[i];

            // Конец строки
            if (ch == IN_CODE_ENDL)
            {
                FlushTokenBuffer(token_buf, buf_idx, current_line, lextable, idtable, current_type, line_has_tokens, expect_function, in_parameters, current_idtype);
                if (line_has_tokens)
                {
                    current_line++;
                    line_has_tokens = false;
                }
                continue;
            }

            // Кавычка (строковый литерал)
            if (ch == '\'')
            {
                FlushTokenBuffer(token_buf, buf_idx, current_line, lextable, idtable, current_type, line_has_tokens, expect_function, in_parameters, current_idtype);
                ProcessStringLiteral(in, i, current_line, lextable, idtable);
                line_has_tokens = true;
                continue;
            }

            // Пробелы и переносы
            if (std::isspace(ch) || ch == 0xA0 || ch == '\r')
            {
                FlushTokenBuffer(token_buf, buf_idx, current_line, lextable, idtable, current_type, line_has_tokens, expect_function, in_parameters, current_idtype);
                continue;
            }

            // Одиночные символы/разделители
            if (std::strchr(";,(){}-----+*/=", ch) != nullptr)
            {
                FlushTokenBuffer(token_buf, buf_idx, current_line, lextable, idtable, current_type, line_has_tokens, expect_function, in_parameters, current_idtype);

                // Отслеживание начала и конца параметров функции по круглым скобкам
                if (ch == '(') in_parameters = true;
                else if (ch == ')') in_parameters = false;

                char single_symbol[2] = { static_cast<char>(ch), '\0' };
                LT::Entry entry = AnalyzeToken(single_symbol, current_line, lextable, idtable, current_type, current_idtype);
                LT::Add(lextable, entry);

                line_has_tokens = true;
                continue;
            }

            // Запись очередного символа в буфер
            if (buf_idx < static_cast<int>(sizeof(token_buf)) - 1)
            {
                token_buf[buf_idx++] = ch;
            }
        }

        // Финальная зачистка буфера в конце файла
        FlushTokenBuffer(token_buf, buf_idx, current_line, lextable, idtable, current_type, line_has_tokens, expect_function, in_parameters, current_idtype);
    }
}