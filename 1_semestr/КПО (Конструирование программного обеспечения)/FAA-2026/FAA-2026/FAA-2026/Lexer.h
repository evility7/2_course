#pragma once
#include "In.h"
#include "LT.h"
#include "IT.h"

namespace Lex
{
    struct Lex
    {
        LT::LexTable lextable; // таблица лексем
        IT::IdTable idtable;   // таблица идентификаторов
    };

    void SkipComment(const In::IN& in, int& i, int& line, int& col);

    int ProcessIdentifier(const char* token, LT::LexTable& lextable,
        IT::IdTable& idtable);

    int ProcessNumericLiteral(const char* token, int line, int col,
        LT::LexTable& lextable, IT::IdTable& idtable);

    void ProcessStringLiteral(In::IN& in, int& i, int current_line, int& start_col,
        LT::LexTable& lextable, IT::IdTable& idtable);

    LT::Entry AnalyzeToken(const char* token, int line, int current_col,
        LT::LexTable& lextable, IT::IdTable& idtable);

    void FlushTokenBuffer(char* token, int& token_idx, int current_line, int current_col,
        LT::LexTable& lextable, IT::IdTable& idtable);

    void Analyze(In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable);
}