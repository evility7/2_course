#include "stdafx.h"
#include "Error.h"
#include "LT.h"

namespace LT {
    Entry::Entry()
    {
        lexema[0] = '\0';
        sn = 0;
        idxTI = LT_TI_NULLIDX;
    }

    Entry::Entry(char lex, int sn, int idxTI)
    {
        this->lexema[0] = lex;
        this->sn = sn;
        this->idxTI = idxTI;
    }


    LexTable Create(int size) {
        if (size <= 0 || size > LT_MAXSIZE) {
            throw ERROR_THROW(103);;
        }
        Entry *ArrayLex = new Entry[size];
        LexTable ltable;
        ltable.size = 0;
        ltable.maxsize = size;
        ltable.table = ArrayLex;
        return ltable;
    }

    void Add(LexTable& lextable, Entry entry) {
        if (lextable.size >= lextable.maxsize) {
            throw ERROR_THROW(114);
        }
        lextable.table[lextable.size] = entry;
        lextable.size++;
    }

    Entry GetEntry(LexTable& lextable, int n) {
        if (n < 0 || n >= lextable.size) {
            throw ERROR_THROW(115); // ќшибка: Ёлемент не найден
        }
       
        return lextable.table[n];
    }

    void Delete(LexTable& lextable) {
        if (lextable.table != nullptr) {
            delete[] lextable.table;
            lextable.table = nullptr;
        }
        lextable.size = 0;
        lextable.maxsize = 0;
    }
}