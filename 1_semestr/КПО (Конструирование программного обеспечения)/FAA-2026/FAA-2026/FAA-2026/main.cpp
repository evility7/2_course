#include <iostream>
#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "Out.h"
#include "LT.h"
#include "IT.h"
#include "Lexer.h"
#include "Mfst.h"
#include "Semantic.h"

int wmain(int argc, wchar_t* argv[])
{
    setlocale(LC_ALL, "rus");

    Log::LOG log = Log::INITLOG;
    Out::OUT out = Out::INITOUT;

    Lex::Lex lex;
    lex.lextable = LT::Create(LT_MAXSIZE);
    lex.idtable = IT::Create(TI_MAXSIZE);

    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        log = Log::getlog(parm.log);
        out = Out::getout(parm.out);

        In::IN in = In::getin(parm.in);
        Log::WriteIn(log, in);

        Lex::Analyze(in, lex.lextable, lex.idtable);
        std::cout << "Лексический анализ успешно завершен!\n\n";

        GRB::Greibach grb = GRB::getGreibach();
        std::cout << "Грамматика загружена" << std::endl;

        MFST::Mfst mfst(lex, grb);
        std::cout << "MFST инициализирован, лента: " << mfst.lenta_size << std::endl;

        if (mfst.start())
        {
            mfst.savededucation();
            mfst.printrules();
            std::cout << "\nСинтаксический анализ успешно завершен!" << std::endl;

            Semantic::Analyze(lex);
            std::cout << "Семантический анализ успешно завершен!" << std::endl;

            Log::WriteTables(log, lex.lextable);
            Out::WriteInOut(out, lex.idtable);
        }
        else
        {
            std::cout << "\nОшибка при синтаксическом анализе!" << std::endl;
        }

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
