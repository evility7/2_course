#include "stdafx.h"

namespace FST {
    RELATION::RELATION(char c, short n) {
        symbol = c;
        nnode = n;
    }

    NODE::NODE() { // конструктор по умолчанию
        n_relation = 0;
        relations = nullptr;
    }

    NODE::NODE(short n, RELATION rel, ...) {
        n_relation = n;
        relations = new RELATION[n_relation];
        relations[0] = rel;

        va_list args;
        va_start(args, rel);

        for (int i = 1; i < n_relation; i++) {
            relations[i] = va_arg(args, RELATION);
        }

        va_end(args);
    }

    FST::FST(char* s, short ns, NODE n, ...) {
        string = s;
        position = 0;
        nstates = ns;
        nodes = new NODE[ns];
        nodes[0] = n;

        va_list args;
        va_start(args, n);

        for (int i = 1; i < nstates; i++) {
            nodes[i] = va_arg(args, NODE);
        }

        va_end(args);

        rstates = new short[nstates];
        for (int i = 0; i < nstates; i++) {
            rstates[i] = -1;
        }
    }

    bool execute(FST& fst) {
        fst.rstates[0] = 0; // начало работы автомата
        short* collection_node = new short[fst.nstates]; // массив следующих доступных состояний


        while (fst.position < strlen(fst.string)) {
            char symbol = fst.string[fst.position]; // получаем символ
            for (int i = 0; i < fst.nstates; i++) {
                collection_node[i] = -1; // обнуляем массив следующих состояний
            }
            
            for (int i = 0; i < fst.nstates; i++) { // перебираем все состояния
                if (fst.rstates[i] == fst.position) { // если автомат находится в данном узле
                    for (int j = 0; j < fst.nodes[i].n_relation; j++) { // перебираем все ребра исходящие из данного узла
                        if (fst.nodes[i].relations[j].symbol == symbol) { // если ребро соответсвует условию перехода
                            collection_node[fst.nodes[i].relations[j].nnode] = fst.position + 1;
                        }
                    }
                }
            }

            bool thereisway = false;
            for (int i = 0; i < fst.nstates; i++) {
                fst.rstates[i] = collection_node[i];
                if (collection_node[i] != -1) { // переносим значения в основной массив
                    thereisway = true;
                }
            }
            if (!thereisway) {
                delete[] collection_node;
                return false;
            }
            fst.position++;
        }

        delete[] collection_node;

        if (fst.rstates[fst.nstates - 1] == strlen(fst.string)) {
            return true;
        }
        else {
            return false;
        }
    }
}