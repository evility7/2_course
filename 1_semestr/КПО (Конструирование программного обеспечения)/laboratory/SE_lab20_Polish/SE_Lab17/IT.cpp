#include "stdafx.h"
#include "Error.h"
#include "IT.h"
#include <string>

namespace IT {
    IdTable Create(int size) {
        if (size <= 0 || size > TI_MAXSIZE) {
            throw ERROR_THROW(117);;
        }
        Entry* ArrayInd = new Entry[size];
        IdTable itable;
        itable.size = 0;
        itable.maxsize = size;
        itable.table = ArrayInd;
        return itable;
    }

    void Add(IdTable& idtable, Entry entry) {
        if (idtable.size >= idtable.maxsize) {
            throw ERROR_THROW(116);
        }
        idtable.table[idtable.size] = entry;
        idtable.size++;
    }

    Entry GetEntry(IdTable& idtable, int n) {
        if (n < 0 || n >= idtable.size) {
            throw ERROR_THROW(115); // ќшибка: Ёлемент не найден
        }

        return idtable.table[n];
    }

    int IsId(IdTable& idtable, char id[ID_MAXSIZE]) {
        for (int i = 0; i < idtable.size; i++) {
            if (strncmp(idtable.table[i].id, id, ID_MAXSIZE) == 0) {
                return i;
            }
        }
        return TI_NULLIDX;
    }

    void Delete(IdTable& idtable) {
        if (idtable.table != nullptr) {
            delete[] idtable.table;
            idtable.table = nullptr;
        }
        idtable.size = 0;
        idtable.maxsize = 0;
    }
}