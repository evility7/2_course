#pragma once
#include "In.h"
#include "LT.h"
#include "IT.h"

namespace LEX
{
    struct LEX
    {
        LT::LexTable lextable; // таблица лексем
        IT::IdTable idtable;   // таблица идентификаторов
    };

    // Обработка идентификаторов (переменных)
    int ProcessIdentifier(const char* token, LT::LexTable& lextable,
        IT::IdTable& idtable, IT::IDDATATYPE current_type);

    // Обработка числовых литералов
    int ProcessNumericLiteral(const char* token, int line,
        LT::LexTable& lextable, IT::IdTable& idtable);

    // Обработка строковых литералов в кавычках
    void ProcessStringLiteral(In::IN& in, int& i, int current_line,
        LT::LexTable& lextable, IT::IdTable& idtable);

    // Маршрутизатор токенов (распознает лексему через FST)
    LT::Entry AnalyzeToken(const char* token, int line, LT::LexTable& lextable,
        IT::IdTable& idtable, IT::IDDATATYPE current_type);

    // Вспомогательная функция сброса накопленного буфера токена
    void FlushTokenBuffer(char* token_buf, int& buf_idx, int line,
        LT::LexTable& lextable, IT::IdTable& idtable,
        IT::IDDATATYPE& current_type, bool& line_has_tokens);

    // Главная функция лексического анализа
    void Analyze(In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable);
}