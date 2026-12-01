#include "stdafx.h"
#include "Polish.h"


namespace Polish {

    bool PolishNotation(int lextable_pos, LT::LexTable& lextable, IT::IdTable& idtable) {
        std::stack<LT::Entry> st;   
        std::vector<LT::Entry> out;
        std::stack<funCall> f_st;
        int start_pos = lextable_pos;

        LT::Entry lex_row = lextable.table[lextable_pos];

        while (lex_row.lexema[0] != LEX_SEMICOLON) {
            if (lex_row.lexema[0] == LEX_ID) {
                IT::Entry id_row = IT::GetEntry(idtable, lex_row.idxTI);
                if (id_row.idtype == IT::F || lextable_pos + 1 < lextable.size && lextable.table[lextable_pos + 1].lexema[0] == LEX_LEFTTHESIS) {
                    funCall function_call;
                    function_call.funcEntry = lex_row;

                    f_st.push(function_call);
                }
                else {
                    out.push_back(lex_row);

                    if (!f_st.empty() && f_st.top().depth >= 1) {
                        f_st.top().hasArgTokens = true;
                    }
                }
            }
            else if (lex_row.lexema[0] == LEX_RIGHTTHESIS) {
                    while (!st.empty() && st.top().lexema[0] != LEX_LEFTTHESIS) {
                        out.push_back(st.top());
                        st.pop();
                    }

                    if (st.empty()) return false;
                    st.pop();

                    if (!f_st.empty()) {
                        f_st.top().depth--;

                        if (f_st.top().depth == 0) {
                            if (f_st.top().hasArgTokens) {
                                f_st.top().argCount++;
                            }

                            LT::Entry function_param;
                            function_param.lexema[0] = '@';
                            function_param.idxTI = LT_TI_NULLIDX;
                            function_param.sn = lex_row.sn;
                            function_param.op = f_st.top().argCount;

                            out.push_back(function_param);
                            out.push_back(f_st.top().funcEntry);

                            f_st.pop();
                        }

                        if (!f_st.empty() && f_st.top().depth >= 1) {
                            f_st.top().hasArgTokens = true;
                        }
                    }
                }
            else if (lex_row.lexema[0] == LEX_PLUS) {
                while (!st.empty() && st.top().lexema[0] != LEX_LEFTTHESIS && getPriority(lex_row) <= getPriority(st.top())) {
                    out.push_back(st.top());
                    st.pop();
                }

                st.push(lex_row);

                if (!f_st.empty() && f_st.top().depth >= 1) {
                    f_st.top().hasArgTokens = true;
                }
            }
            else if (lex_row.lexema[0] == LEX_LITERAL) {
                out.push_back(lex_row);

                if (!f_st.empty() && f_st.top().depth >= 1) {
                    f_st.top().hasArgTokens = true;
                }
            }
            else if (lex_row.lexema[0] == LEX_COMMA) {
                while (!st.empty() && st.top().lexema[0] != LEX_LEFTTHESIS) {
                    out.push_back(st.top());
                    st.pop();
                }

                if (st.empty() || f_st.empty()) return false;

                if (f_st.top().depth == 1) {
                    if (f_st.top().hasArgTokens) {
                        f_st.top().argCount++;
                    }
                    f_st.top().hasArgTokens = false;
                }
            }
            else if (lex_row.lexema[0] == LEX_LEFTTHESIS) {
                st.push(lex_row);

                if (!f_st.empty()) f_st.top().depth++;
            }

            lextable_pos++;
            if (lextable_pos >= lextable.size) return false;
            lex_row = lextable.table[lextable_pos];
        }

        if (!f_st.empty()) return false;

        // очитска стека
        while (!st.empty()) {
            if (st.top().lexema[0] == LEX_LEFTTHESIS) return false;
            out.push_back(st.top());
            st.pop();
        }

        out.push_back(lex_row);

        // заполнение таблицы
        for (int i = start_pos; i < start_pos + out.size(); i++) {
            lextable.table[i] = out[i - start_pos];
        }

        // заполнение null
        for (int i = start_pos + out.size(); i <= lextable_pos; i++) {
            lextable.table[i].lexema[0] = '#';
            lextable.table[i].idxTI = -1;
            lextable.table[i].op = '\0';
            lextable.table[i].sn = -1;
        }
        return true;
    }

    int getPriority(LT::Entry lex) {
        if (lex.lexema[0] == '(') return 0;
        if (lex.lexema[0] == LEX_PLUS) {
            if (lex.op == '+' || lex.op == '-') return 1;
            if (lex.op == '*' || lex.op == '/') return 2;
            if (lex.op == '^') return 3;
        }

        return -1;
    }
}