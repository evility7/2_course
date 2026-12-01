#pragma once
#include "LT.h"
#include "IT.h"
#include <stack>
#include <vector>
#include <iostream>

namespace Polish {
    struct funCall {
        LT::Entry funcEntry;
        int depth = 0;
        int argCount = 0;
        bool hasArgTokens = false;
    };

    bool PolishNotation(    // построение польской записи в таблице лексем
        int lextable_pos,              //позиция выражения в lextable
        LT::LexTable& lextable,       //таблица лексем
        IT::IdTable& idtable         //таблица идентификаторов
    );

    int getPriority(LT::Entry lex);
}