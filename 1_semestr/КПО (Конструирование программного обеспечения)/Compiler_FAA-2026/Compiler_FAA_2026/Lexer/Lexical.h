#pragma once
#include "In.h"
#include "LT.h"
#include "IT.h"

namespace Lex
{
    int ProcessIdentifier(const char* token, LT::LexTable& lextable,
        IT::IdTable& idtable, IT::IDDATATYPE current_type, IT::IDTYPE current_idtype);

    int ProcessNumericLiteral(const char* token, int line,
        LT::LexTable& lextable, IT::IdTable& idtable);

    void ProcessStringLiteral(In::IN& in, int& i, int current_line,
        LT::LexTable& lextable, IT::IdTable& idtable);

    LT::Entry AnalyzeToken(const char* token, int line, LT::LexTable& lextable,
        IT::IdTable& idtable, IT::IDDATATYPE current_type, IT::IDTYPE current_idtype);

    void FlushTokenBuffer(char* token_buf, int& buf_idx, int line,
        LT::LexTable& lextable, IT::IdTable& idtable,
        IT::IDDATATYPE& current_type, bool& line_has_tokens,
        bool& expect_function, bool& in_parameters, IT::IDTYPE& current_idtype);

    void Analyze(In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable);
}