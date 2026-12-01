#include "stdafx.h"
#include <iostream>
#include <iomanip>
#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "Out.h"
#include "LT.h"
#include "IT.h"
#include "Lexical.h"
#include "Mfst.h"
#include "Polish.h"


int wmain(int argc, wchar_t* argv[])
{
    setlocale(LC_ALL, "rus");

    Log::LOG log = Log::INITLOG;
    Out::OUT out = Out::INITOUT;

    LEX::LEX lex;
    lex.lextable = LT::Create(LT_MAXSIZE);
    lex.idtable = IT::Create(TI_MAXSIZE);

    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        log = Log::getlog(parm.log);
        out = Out::getout(parm.out);

        In::IN in = In::getin(parm.in);
        Log::WriteIn(log, in);

        LEX::Analyze(in, lex.lextable, lex.idtable);

        Log::WriteTables(log, lex.lextable);
        Out::WriteInOut(out, lex.idtable);

        std::cout << "Лексический анализ успешно завершен!\n\n";

        MFST::Mfst mfst(lex, GRB::getGreibach());

        if (mfst.start())
        {
            mfst.savededucation();
            mfst.printrules();
            std::cout << "\nСинтаксический анализ успешно завершен!" << std::endl;
        }
        else
        {
            std::cout << "\nОшибка при синтаксическом анализе!" << std::endl;
        }

        std::vector<LT::Entry> before_table(lex.lextable.table, lex.lextable.table + lex.lextable.size);

        for (int i = 0; i < lex.lextable.size; i++)
        {
            if (lex.lextable.table[i].lexema[0] == '=' ||
                lex.lextable.table[i].lexema[0] == LEX_RETURN ||
                lex.lextable.table[i].lexema[0] == LEX_PRINT)
            {
                if (!Polish::PolishNotation(i + 1, lex.lextable, lex.idtable))
                {
                    std::cout << "Ошибка преобразования выражения в ПОЛИЗ (позиция в LT: " << i + 1 << ")" << std::endl;
                }
            }
        }

        std::cout << std::left
            << std::setw(35) << "входная таблица лексем"
            << "выходная таблица лексем" << std::endl;
        std::cout << std::string(60, '-') << std::endl;

        for (int i = 0; i < lex.lextable.size; i++)
        {
            char left_col[32];
            char right_col[32];

            snprintf(left_col, sizeof(left_col), "%d  %c", i, before_table[i].lexema[0]);

            char r_ch = lex.lextable.table[i].lexema[0];
            if (r_ch == '@')
            {
                int param_cnt = unsigned char(lex.lextable.table[i].op);
                snprintf(right_col, sizeof(right_col), "%d  @%d", i, param_cnt);
            }
            else if (r_ch == '#')
            {
                snprintf(right_col, sizeof(right_col), "%d  null", i);
            }
            else
            {
                snprintf(right_col, sizeof(right_col), "%d  %c", i, r_ch);
            }

            std::cout << std::left << std::setw(35) << left_col << right_col << std::endl;
        }


        Log::WriteTables(log, lex.lextable);

        LT::Delete(lex.lextable);
        IT::Delete(lex.idtable);
        delete[] in.text;
        Log::Close(log);
        Out::Close(out);
    }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl;
        if (e.inext.line != -1)
        {
            std::cout << "Строка: " << e.inext.line << ", Позиция: " << e.inext.col << std::endl;
        }

        Log::WriteError(log, e);
        Out::WriteError(out, e);

        LT::Delete(lex.lextable);
        IT::Delete(lex.idtable);
        Log::Close(log);
        Out::Close(out);
    }

    system("pause");
    return 0;
}
