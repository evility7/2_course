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
#include "Mfst.h"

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

//#include <iostream>
//#include <locale>
//#include "LT.h"     // таблица лексем
//#include "IT.h"     // таблица идентификаторов
//
//#define EXP1 28     // позиция первого выражения
//#define EXP2 50     // позиция второго выражения
//#define EXP3 66     // позиция третьего выражения
//// и т.д.
//bool PolishNotation(    // построение польской записи в таблице лексем
//    int             lextable_pos,   //позиция выражения в lextable
//    LT::LexTable& lextable,       //таблица лексем
//    IT::IdTable& idtable         //таблица идентификаторов
//);
//// PolishNotation() == true построение польской записи выполнено успешно
//// PolishNotation() == false построение польской записи не выполнено
//int _tmain(int argc, _TCHAR* argv[])
//{
//    setlocale(LC_ALL, "rus");
//    LT::LexTable lextable;  //таблица лексем
//    IT::IdTable idtable;    //таблица идентификаторов
//    std::cout << 28 << ": польская запись построена" << std::endl;
//    // заполнение таблиц lextable и idtable см. лаб. 14
//    if (PolishNotation(EXP1, lextable, idtable))
//        std::cout << EXP1 << ": польская запись построена" << std::endl;
//    else    std::cout << EXP1 << ": польская запись не построена" << std::endl;
//    if (PolishNotation(EXP2, lextable, idtable))
//        std::cout << EXP2 << ": польская запись построена" << std::endl;
//    else    std::cout << EXP2 << ": польская запись не построена" << std::endl;
//    if (PolishNotation(EXP3, lextable, idtable))
//        std::cout << EXP3 << ": польская запись построена" << std::endl;
//    else    std::cout << EXP3 << ": польская запись не построена" << std::endl;
//    //...
//    return 0;
//};
