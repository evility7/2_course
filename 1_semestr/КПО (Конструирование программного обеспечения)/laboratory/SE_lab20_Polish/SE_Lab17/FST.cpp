#include "stdafx.h"
#include "FST.h"
#include <cstdarg>
#include <cstring>

namespace FST {

    RELATION::RELATION(char c, short n) {
        symbol = c;
        nnode = n;
    }

    NODE::NODE() {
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

    FST::FST(const char* s, short ns, NODE n, ...) {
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
        if (fst.string == nullptr) return false;

        fst.rstates[0] = 0;
        short* collection_node = new short[fst.nstates];
        size_t str_len = strlen(fst.string);

        while (fst.position < str_len) {
            char symbol = fst.string[fst.position];
            for (int i = 0; i < fst.nstates; i++) {
                collection_node[i] = -1;
            }

            for (int i = 0; i < fst.nstates; i++) {
                if (fst.rstates[i] == fst.position) {
                    for (int j = 0; j < fst.nodes[i].n_relation; j++) {
                        if (fst.nodes[i].relations[j].symbol == symbol) {
                            collection_node[fst.nodes[i].relations[j].nnode] = fst.position + 1;
                        }
                    }
                }
            }

            bool thereisway = false;
            for (int i = 0; i < fst.nstates; i++) {
                fst.rstates[i] = collection_node[i];
                if (collection_node[i] != -1) {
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
        return (fst.rstates[fst.nstates - 1] == str_len);
    }

    // --- Автоматы ключевых слов ---

    FST getFstInteger(const char* str) {
        return FST(str, 8,
            NODE(1, RELATION('i', 1)),
            NODE(1, RELATION('n', 2)),
            NODE(1, RELATION('t', 3)),
            NODE(1, RELATION('e', 4)),
            NODE(1, RELATION('g', 5)),
            NODE(1, RELATION('e', 6)),
            NODE(1, RELATION('r', 7)),
            NODE()
        );
    }

    FST getFstString(const char* str) {
        return FST(str, 7,
            NODE(1, RELATION('s', 1)),
            NODE(1, RELATION('t', 2)),
            NODE(1, RELATION('r', 3)),
            NODE(1, RELATION('i', 4)),
            NODE(1, RELATION('n', 5)),
            NODE(1, RELATION('g', 6)),
            NODE()
        );
    }

    FST getFstFunction(const char* str) {
        return FST(str, 9,
            NODE(1, RELATION('f', 1)),
            NODE(1, RELATION('u', 2)),
            NODE(1, RELATION('n', 3)),
            NODE(1, RELATION('c', 4)),
            NODE(1, RELATION('t', 5)),
            NODE(1, RELATION('i', 6)),
            NODE(1, RELATION('o', 7)),
            NODE(1, RELATION('n', 8)),
            NODE()
        );
    }

    FST getFstDeclare(const char* str) {
        return FST(str, 8,
            NODE(1, RELATION('d', 1)),
            NODE(1, RELATION('e', 2)),
            NODE(1, RELATION('c', 3)),
            NODE(1, RELATION('l', 4)),
            NODE(1, RELATION('a', 5)),
            NODE(1, RELATION('r', 6)),
            NODE(1, RELATION('e', 7)),
            NODE()
        );
    }

    FST getFstReturn(const char* str) {
        return FST(str, 7,
            NODE(1, RELATION('r', 1)),
            NODE(1, RELATION('e', 2)),
            NODE(1, RELATION('t', 3)),
            NODE(1, RELATION('u', 4)),
            NODE(1, RELATION('r', 5)),
            NODE(1, RELATION('n', 6)),
            NODE()
        );
    }

    FST getFstPrint(const char* str) {
        return FST(str, 6,
            NODE(1, RELATION('p', 1)),
            NODE(1, RELATION('r', 2)),
            NODE(1, RELATION('i', 3)),
            NODE(1, RELATION('n', 4)),
            NODE(1, RELATION('t', 5)),
            NODE()
        );
    }

    FST getFstMain(const char* str) {
        return FST(str, 5,
            NODE(1, RELATION('m', 1)),
            NODE(1, RELATION('a', 2)),
            NODE(1, RELATION('i', 3)),
            NODE(1, RELATION('n', 4)),
            NODE()
        );
    }

    // --- Автоматы литералов и идентификаторов ---

    FST getFstIntLiteral(const char* str) {
        return FST(str, 2,
            NODE(10,
                RELATION('0', 1), RELATION('1', 1), RELATION('2', 1), RELATION('3', 1), RELATION('4', 1),
                RELATION('5', 1), RELATION('6', 1), RELATION('7', 1), RELATION('8', 1), RELATION('9', 1)),
            NODE(10,
                RELATION('0', 1), RELATION('1', 1), RELATION('2', 1), RELATION('3', 1), RELATION('4', 1),
                RELATION('5', 1), RELATION('6', 1), RELATION('7', 1), RELATION('8', 1), RELATION('9', 1))
        );
    }

    FST getFstStrLiteral(const char* str) {
        return FST(str, 3,
            NODE(1, RELATION('\'', 1)),
            NODE(86,
                RELATION('\'', 2),
                RELATION(' ', 1), RELATION(',', 1), RELATION('.', 1),
                RELATION('!', 1), RELATION('?', 1), RELATION(':', 1),
                RELATION(';', 1), RELATION('-', 1), RELATION('_', 1),
                RELATION('+', 1), RELATION('*', 1), RELATION('/', 1),
                RELATION('=', 1), RELATION('(', 1), RELATION(')', 1),
                RELATION('0', 1), RELATION('1', 1), RELATION('2', 1),
                RELATION('3', 1), RELATION('4', 1), RELATION('5', 1),
                RELATION('6', 1), RELATION('7', 1), RELATION('8', 1),
                RELATION('9', 1),
                RELATION('a', 1), RELATION('b', 1), RELATION('c', 1),
                RELATION('d', 1), RELATION('e', 1), RELATION('f', 1),
                RELATION('g', 1), RELATION('h', 1), RELATION('i', 1),
                RELATION('j', 1), RELATION('k', 1), RELATION('l', 1),
                RELATION('m', 1), RELATION('n', 1), RELATION('o', 1),
                RELATION('p', 1), RELATION('q', 1), RELATION('r', 1),
                RELATION('s', 1), RELATION('t', 1), RELATION('u', 1),
                RELATION('v', 1), RELATION('w', 1), RELATION('x', 1),
                RELATION('y', 1), RELATION('z', 1),
                RELATION('A', 1), RELATION('B', 1), RELATION('C', 1),
                RELATION('D', 1), RELATION('E', 1), RELATION('F', 1),
                RELATION('G', 1), RELATION('H', 1), RELATION('I', 1),
                RELATION('J', 1), RELATION('K', 1), RELATION('L', 1),
                RELATION('M', 1), RELATION('N', 1), RELATION('O', 1),
                RELATION('P', 1), RELATION('Q', 1), RELATION('R', 1),
                RELATION('S', 1), RELATION('T', 1), RELATION('U', 1),
                RELATION('V', 1), RELATION('W', 1), RELATION('X', 1),
                RELATION('Y', 1), RELATION('Z', 1)
            ),
            NODE()
        );
    }

    FST getFstIdent(const char* str) {
        return FST(str, 2,
            NODE(52,
                RELATION('a', 1), RELATION('b', 1), RELATION('c', 1), RELATION('d', 1), RELATION('e', 1),
                RELATION('f', 1), RELATION('g', 1), RELATION('h', 1), RELATION('i', 1), RELATION('j', 1),
                RELATION('k', 1), RELATION('l', 1), RELATION('m', 1), RELATION('n', 1), RELATION('o', 1),
                RELATION('p', 1), RELATION('q', 1), RELATION('r', 1), RELATION('s', 1), RELATION('t', 1),
                RELATION('u', 1), RELATION('v', 1), RELATION('w', 1), RELATION('x', 1), RELATION('y', 1), RELATION('z', 1),
                RELATION('A', 1), RELATION('B', 1), RELATION('C', 1), RELATION('D', 1), RELATION('E', 1),
                RELATION('F', 1), RELATION('G', 1), RELATION('H', 1), RELATION('I', 1), RELATION('J', 1),
                RELATION('K', 1), RELATION('L', 1), RELATION('M', 1), RELATION('N', 1), RELATION('O', 1),
                RELATION('P', 1), RELATION('Q', 1), RELATION('R', 1), RELATION('S', 1), RELATION('T', 1),
                RELATION('U', 1), RELATION('V', 1), RELATION('W', 1), RELATION('X', 1), RELATION('Y', 1), RELATION('Z', 1)
            ),
            NODE(62,
                RELATION('a', 1), RELATION('b', 1), RELATION('c', 1), RELATION('d', 1), RELATION('e', 1),
                RELATION('f', 1), RELATION('g', 1), RELATION('h', 1), RELATION('i', 1), RELATION('j', 1),
                RELATION('k', 1), RELATION('l', 1), RELATION('m', 1), RELATION('n', 1), RELATION('o', 1),
                RELATION('p', 1), RELATION('q', 1), RELATION('r', 1), RELATION('s', 1), RELATION('t', 1),
                RELATION('u', 1), RELATION('v', 1), RELATION('w', 1), RELATION('x', 1), RELATION('y', 1), RELATION('z', 1),
                RELATION('A', 1), RELATION('B', 1), RELATION('C', 1), RELATION('D', 1), RELATION('E', 1),
                RELATION('F', 1), RELATION('G', 1), RELATION('H', 1), RELATION('I', 1), RELATION('J', 1),
                RELATION('K', 1), RELATION('L', 1), RELATION('M', 1), RELATION('N', 1), RELATION('O', 1),
                RELATION('P', 1), RELATION('Q', 1), RELATION('R', 1), RELATION('S', 1), RELATION('T', 1),
                RELATION('U', 1), RELATION('V', 1), RELATION('W', 1), RELATION('X', 1), RELATION('Y', 1), RELATION('Z', 1),
                RELATION('0', 1), RELATION('1', 1), RELATION('2', 1), RELATION('3', 1), RELATION('4', 1),
                RELATION('5', 1), RELATION('6', 1), RELATION('7', 1), RELATION('8', 1), RELATION('9', 1)
            ),
            NODE()
        );
    }

    char IdentifySymbol(char c) {
        switch (c) {
        case ';': return ';';
        case ',': return ',';
        case '{': return '{';
        case '}': return '}';
        case '(': return '(';
        case ')': return ')';
        case '=': return '=';
        case '+':
        case '-':
        case '*':
        case '/': return 'v';
        default: return '\0';
        }
    }

    const FSTRule FST_TABLE[] = {
        { 'm', getFstMain },
        { 'd', getFstDeclare },
        { 'f', getFstFunction },
        { 'r', getFstReturn },
        { 'p', getFstPrint },
        { 't', getFstInteger },
        { 't', getFstString },
        { 'l', getFstIntLiteral },
        { 'l', getFstStrLiteral },
        { 'i', getFstIdent }
    };

    const size_t FST_TABLE_SIZE = sizeof(FST_TABLE) / sizeof(FST_TABLE[0]);
}