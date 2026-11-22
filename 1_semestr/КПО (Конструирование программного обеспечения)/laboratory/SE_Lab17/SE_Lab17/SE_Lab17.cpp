#include "stdafx.h"
#include <iostream>
#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "Out.h"
#include "LT.h"
#include "IT.h"
#include "Lexical.h"

int wmain(int argc, wchar_t* argv[])
{
    setlocale(LC_ALL, "Russian");
 

    Log::LOG log = Log::INITLOG;
    Out::OUT out = Out::INITOUT;

    LT::LexTable lextable = LT::Create(LT_MAXSIZE);
    IT::IdTable idtable = IT::Create(TI_MAXSIZE);

    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        log = Log::getlog(parm.log);
        out = Out::getout(parm.out);

        In::IN in = In::getin(parm.in);
        Log::WriteIn(log, in);

        Lex::Analyze(in, lextable, idtable);

        Log::WriteTables(log, lextable);
        Out::WriteInOut(out, idtable);

        std::cout << "Лексический анализ успешно completed!" << std::endl;

        LT::Delete(lextable);
        IT::Delete(idtable);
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

        LT::Delete(lextable);
        IT::Delete(idtable);
        Log::Close(log);
        Out::Close(out);
    }

    system("pause");
    return 0;
}