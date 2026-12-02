#include "Lexer.h"
#include "FST.h"
#include "Error.h"

#include <string>
#include <cerrno>

namespace Lex
{
    void SkipComment(const In::IN& in, int& i, int& line, int& col) {
        int start_line = line;
        int start_col = col;

        i += 2;
        col += 2;

        while (i + 1 < in.size) {
            if (in.text[i] == '*' && in.text[i + 1] == '*') {
                i += 1;
                col += 1;
                return;
            }

            else if (in.text[i] == '\n') {
                line++;
                col = 0;
            }
            else {
                col++;
            }
            i++;
        }
        throw ERROR_THROW_IN(103, start_line, start_col);
    }

    int ProcessIdentifier(const char* token, LT::LexTable& lextable,
        IT::IdTable& idtable) {

        for (int i = 0; i < idtable.size; i++) {
            if (idtable.table[i].idtype != IT::L &&
                std::strncmp(idtable.table[i].id, token, ID_MAXSIZE) == 0) {
                return i;
            }
        }

        IT::Entry entry_it;
        std::memset(&entry_it, 0, sizeof(entry_it));

        entry_it.idxfirstLE = lextable.size;
        strncpy_s(entry_it.id, sizeof(entry_it.id), token, _TRUNCATE);

        // заглушки
        entry_it.iddatatype = IT::UNTYPE;
        entry_it.idtype = IT::UNDEF;
        entry_it.scopeId = 0;
        entry_it.is_array = false;

        IT::Add(idtable, entry_it);
        return idtable.size - 1;
    }

    int ProcessNumericLiteral(const char* token, int line, int col, LT::LexTable& lextable, IT::IdTable& idtable) {
        if (token == nullptr || token[0] == '\0') {
            throw ERROR_THROW_IN(117, line, col);
        }

        size_t len = std::strlen(token);
        bool is_octal = (len >= 3 &&
            (token[len - 2] == 'x' || token[len - 2] == 'X') &&
            token[len - 1] == '0');

        char buf[32] = "";
        int base = 10;

        if (is_octal) {
            base = 8;
            size_t digits_len = len - 2;
            if (digits_len >= sizeof(buf)) {
                throw ERROR_THROW_IN(102, line, col);
            }
            std::memcpy(buf, token, digits_len);
            buf[digits_len] = '\0';
        }
        else {
            if (len >= sizeof(buf)) {
                throw ERROR_THROW_IN(102, line, col);
            }
            std::memcpy(buf, token, len);
            buf[len] = '\0';
        }

        errno = 0;
        char* endptr = nullptr;
        long long val = std::strtoll(buf, &endptr, base);

        if (errno == ERANGE || endptr == buf || *endptr != '\0' ||
            val > (long long)INT_MAX || val < (long long)INT_MIN) {
            throw ERROR_THROW_IN(102, line, col);
        }

        int int_val = (int)val;

        for (int i = 0; i < idtable.size; i++) {
            const IT::Entry& item = idtable.table[i];
            if (item.idtype == IT::L && item.iddatatype == IT::INT &&
                !item.is_array && item.value.vint == int_val) {
                return i;
            }
        }

        IT::Entry itEntry;
        std::memset(&itEntry, 0, sizeof(itEntry));
        itEntry.idxfirstLE = lextable.size;
        strncpy_s(itEntry.id, sizeof(itEntry.id), token, _TRUNCATE);

        itEntry.idtype = IT::L;
        itEntry.iddatatype = IT::INT;
        itEntry.is_array = false;
        itEntry.scopeId = 0;
        itEntry.value.vint = int_val;

        IT::Add(idtable, itEntry);
        return idtable.size - 1;
    }

    void ProcessStringLiteral(In::IN& in, int& i, int current_line, int& start_col,
        LT::LexTable& lextable, IT::IdTable& idtable) {
        char str_buf[TI_STR_MAXSIZE] = "";
        int str_len = 0;
        const int quote_col = start_col;
        i++;
        start_col++;

        while (i < in.size && in.text[i] != '\'' && in.text[i] != IN_CODE_ENDL)
        {
            unsigned char ch = in.text[i];

            if (str_len >= TI_STR_MAXSIZE - 1)
            {
                throw ERROR_THROW_IN(105, current_line, quote_col);
            }
            str_buf[str_len++] = char(ch);
            start_col++;
            i++;
        }

        if (i >= in.size || in.text[i] != '\'')
        {
            throw ERROR_THROW_IN(101, current_line, quote_col);
        }

        str_buf[str_len] = '\0';

        IT::Entry itEntry;
        std::memset(&itEntry, 0, sizeof(itEntry));
        itEntry.idxfirstLE = lextable.size;
        itEntry.idtype = IT::L;
        itEntry.iddatatype = IT::STR;
        itEntry.is_array = false;
        itEntry.scopeId = 0;

        itEntry.value.vstr.len = (unsigned char)str_len;
        strncpy_s(itEntry.value.vstr.str, TI_STR_MAXSIZE, str_buf, _TRUNCATE);

        snprintf(itEntry.id, sizeof(itEntry.id), "L%d", idtable.size + 1);

        IT::Add(idtable, itEntry);

        LT::Entry entry(LEX_LITERAL, current_line, idtable.size - 1, '\0');
        LT::Add(lextable, entry);
    }

    LT::Entry AnalyzeToken(const char* token, int current_line, int current_col,
        LT::LexTable& lextable, IT::IdTable& idtable) {
        LT::Entry entry('\0', current_line, int(LT_TI_NULLIDX), '\0');

        if (token == nullptr || token[0] == '\0') {
            return entry;
        }

        if (token[1] == '\0') {
            char symbol = token[0];
            char symbol_lex = FST::IdentifySymbol(symbol);

            if (symbol_lex != '\0') {
                entry.lexema[0] = symbol_lex;
                if (symbol_lex == LEX_CMP || symbol_lex == LEX_PLUS || symbol_lex == LEX_MINUS) {
                    entry.op = (unsigned char)symbol;
                }
                return entry;
            }
        }
        for (size_t i = 0; i < FST::FST_TABLE_SIZE; i++) {
            FST::FST fst = FST::FST_TABLE[i].createFST(token);

            if (FST::execute(fst)) {
                entry.lexema[0] = FST::FST_TABLE[i].lexeme;

                switch (entry.lexema[0]) {
                case LEX_CMP:
                    entry.op = (unsigned char)token[0];
                    break;

                case LEX_INT:
                    entry.op = (std::strcmp(token, "int") == 0) ? 'i' : 's';
                    break;

                case LEX_ID:
                    if (std::strlen(token) >= ID_MAXSIZE) {
                        throw ERROR_THROW_IN(121, current_line, current_col); // Ошибка: Превышение длины лексемы
                    }
                    entry.idxTI = ProcessIdentifier(token, lextable, idtable);
                    break;

                case LEX_LITERAL:
                    entry.idxTI = ProcessNumericLiteral(token, current_line, current_col, lextable, idtable);
                    break;

                default:
                    break;
                }

                return entry;
            }
        }
        throw ERROR_THROW_IN(118, current_line, current_col);
    }

    void FlushTokenBuffer(char* token, int& token_idx, int current_line, int current_col,
        LT::LexTable& lextable, IT::IdTable& idtable) {
        if (token_idx <= 0) {
            token_idx = 0;
            return;
        }

        token[token_idx] = '\0';

        LT::Entry entry = AnalyzeToken(token, current_line, current_col, lextable, idtable);
        LT::Add(lextable, entry);

        token_idx = 0;
    }

    void Analyze(In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable) {
        int current_line = 1;
        int current_col = 0;
        int token_start_col = 1;
        char token[256] = "";
        int token_idx = 0;

        for (int i = 0; i < in.size; i++) {
            unsigned char ch = in.text[i];

            switch (ch) {
            case IN_CODE_ENDL:
                FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                current_line++;
                current_col = 0;
                token_start_col = 1;
                continue;

            case '\r':
                FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                continue;

            case 0xA0:
            case ' ':
            case '\t':
            case '\v':
            case '\f':
                FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                current_col++;
                continue;

            case LEX_COMMA:
            case LEX_COLON:
            case LEX_LEFTHESIS:
            case LEX_RIGHTTHESIS:
            case LEX_LEFTBRACKET:
            case LEX_RIGHTBRACKET:
            case LEX_SEMICOLON:
                FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                current_col++;
                if (token_idx == 0) {
                    token[token_idx++] = (char)ch;
                    FlushTokenBuffer(token, token_idx, current_line, current_col, lextable, idtable);
                }
                continue;

            case '+':
            case '-':
            case '/':
            case '*':
            case '%':
            case '=':
            case '!':
            case '<':
            case '>':
                FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                token[token_idx++] = ch;
                current_col++;
                token_start_col = current_col;

                if ((ch == '=' || ch == '!') && i + 1 < in.size && in.text[i + 1] == '=') {
                    token[token_idx++] = in.text[i + 1];
                    i++;
                    current_col++;
                }
                else if (ch == '*' && i + 1 < in.size && in.text[i + 1] == '*') {
                    token_idx = 0;
                    SkipComment(in, i, current_line, current_col);
                    continue;
                }

                FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                continue;

            case '\'':
                FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                current_col++;
                token_start_col = current_col;
                ProcessStringLiteral(in, i, current_line, current_col, lextable, idtable);
                continue;

            default:
                if (std::isspace(ch) != 0) {
                    FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
                    current_col++;
                    continue;
                }

                if (token_idx >= 0 && token_idx < int(sizeof(token)) - 1) {
                    token[token_idx++] = ch;
                    current_col++;
                    if (token_idx == 1) {
                        token_start_col = current_col;
                    }
                }
                else {
                    throw ERROR_THROW_IN(121, current_line, token_start_col);
                }
                break;
            }
        }

        FlushTokenBuffer(token, token_idx, current_line, token_start_col, lextable, idtable);
    }
}