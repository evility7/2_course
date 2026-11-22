#include "stdafx.h"
#include <cwchar>
#include <iostream>
#include "Error.h"    // обработка ошибок
#include "Parm.h"     // обработка параметров
#include "Log.h"      // работа с протоколом
#include "In.h"       // ввод исходного файла
#include "Out.h"

#if defined(TEST_CREATE_01) + defined(TEST_CREATE_02) + \
    defined(TEST_CREATE_03) + defined(TEST_CREATE_04) + \
    defined(TEST_CREATE_05) + defined(TEST_CREATE_06) + \
    defined(TEST_CREATE_07) + defined(TEST_CREATE_08) + \
    defined(TEST_CREATE_09) + defined(TEST_CREATE_10) > 1
#error "Можно определить только один макрос тестирования!"
#endif

int wmain(int argc, wchar_t* argv[])
{
    setlocale(LC_ALL, "rus");
    std::cout << "---  тест Error::geterror   ---" << std::endl << std::endl;
    try { throw ERROR_THROW(100); }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl << std::endl;
    };

    std::cout << "---  тест Error::geterrorin  ---" << std::endl << std::endl;
    try { throw ERROR_THROW_IN(111, 7, 7); }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message
            << ", строка " << e.inext.line
            << ",позиция " << e.inext.col << std::endl << std::endl;
    };

    std::cout << "---  тест Parm::getparm   ---" << std::endl << std::endl;
    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        std::wcout << "-in:" << parm.in << ", -out:" << parm.out << ", -log:" << parm.log << std::endl << std::endl;
    }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl << std::endl;
    };

    std::cout << "---  тест In::getin   ---" << std::endl << std::endl;
    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        In::IN in = In::getin(parm.in);
        std::cout << in.text << std::endl;
        std::cout << "Всего символов: " << in.size << std::endl;
        std::cout << "Всего строк: " << in.lines << std::endl;
        std::cout << "Пропущено: " << in.ignor << std::endl;
    }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl << std::endl;
    };

    std::cout << "---  тест In::getin   ---" << std::endl << std::endl;
    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        In::IN in = In::getin(parm.in);
        std::cout << in.text << std::endl;
        std::cout << "Всего символов: " << in.size << std::endl;
        std::cout << "Всего строк: " << in.lines << std::endl;
        std::cout << "Пропущено: " << in.ignor << std::endl;
    }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl;
        std::cout << "строка  " << e.inext.line << "  позиция " << e.inext.col
            << std::endl << std::endl;
    };

    std::cout << "---- тест   In::getin   ---" << std::endl << std::endl;
    Log::LOG log = Log::INITLOG;
    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        log = Log::getlog(parm.log);
        Log::WriteLine(log, (char*)"Тест:", (char*)" без ошибок \n", "");
        Log::WriteLine(log, (wchar_t*)L"Тест:", (wchar_t*)L" без ошибок \n", L"");
        Log::WriteLog(log);
        Log::WriteParm(log, parm);
        In::IN in = In::getin(parm.in);
        Log::WriteIn(log, in);
        Log::Close(log);
    }
    catch (Error::ERROR e) {
        Log::WriteError(log, e);
    };

    Out::OUT out = Out::INITOUT;
    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        out = Out::getout(parm.out);
        In::IN in = In::getin(parm.in);
        Out::WriteInOut(out, in);
        Out::Close(out);
    }
    catch (Error::ERROR e) {
        Out::WriteError(out, e);
    };

    system("pause");
    return 0;
};