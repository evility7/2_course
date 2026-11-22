#include "stdafx.h"
#include "FST.h"

#if defined(TEST_CREATE_01) + defined(TEST_CREATE_02) + \
    defined(TEST_CREATE_03) + defined(TEST_CREATE_04) + \
    defined(TEST_CREATE_05) + defined(TEST_CREATE_06) + \
    defined(TEST_CREATE_07) + defined(TEST_CREATE_08) + \
    defined(TEST_CREATE_09) + defined(TEST_CREATE_10) > 1
#error "Можно определить только один макрос тестирования!"
#endif

using namespace std;

int wmain(int argc, wchar_t* argv[])
{
    setlocale(LC_ALL, "rus");

#ifdef TEST_CREATE_01
    FST::FST fst1(                 // недетерминированный конечный автомат (a+b)*abf+a
        (char*)"aaabbbabffa",               // цепочка для распознавания
        5,                         // количество состояний
        FST::NODE(3, FST::RELATION('a', 0), FST::RELATION('b', 0), FST::RELATION('a', 1)), // состояние 0 (начальное)
        FST::NODE(1, FST::RELATION('b', 2)), 
        FST::NODE(1, FST::RELATION('f', 3)),                                          
        FST::NODE(2, FST::RELATION('a', 4), FST::RELATION('f', 3)),
        FST::NODE()                                                                   
    );

    if (FST::execute(fst1))   // выполнить разбор
        std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
    else
        std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;

    FST::FST fst2(                 // недетерминированный конечный автомат (a+b)*aba
        (char*)"aaabbbabba",              // цепочка для распознавания
        4,                         // количество состояний
        FST::NODE(3, FST::RELATION('a', 0), FST::RELATION('b', 0), FST::RELATION('a', 1)), // состояние 0 (начальное)
        FST::NODE(1, FST::RELATION('b', 2)),                                              // состояние 1
        FST::NODE(1, FST::RELATION('a', 3)),                                              // состояние 2
        FST::NODE()                                                                        // состояние 3 (конечное)
    );

    if (FST::execute(fst2))   // выполнить разбор
        std::cout << "Цепочка " << fst2.string << " распознана" << std::endl;
    else
        std::cout << "Цепочка " << fst2.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_02
    FST::FST fst1(
        (char*)"main  return;",
        14,
        FST::NODE(1, FST::RELATION('m', 1)),
        FST::NODE(1, FST::RELATION('a', 2)),                                             
        FST::NODE(1, FST::RELATION('i', 3)),
        FST::NODE(1, FST::RELATION('n', 4)),                                             
        FST::NODE(1, FST::RELATION(' ', 5)),
        FST::NODE(1, FST::RELATION(' ', 6)),                                              
        FST::NODE(1, FST::RELATION('r', 7)),
        FST::NODE(1, FST::RELATION('e', 8)),                                            
        FST::NODE(1, FST::RELATION('t', 9)),                                            
        FST::NODE(1, FST::RELATION('u', 10)),
        FST::NODE(1, FST::RELATION('r', 11)),
        FST::NODE(1, FST::RELATION('n', 12)),                                            
        FST::NODE(1, FST::RELATION(';', 13)),
        FST::NODE());

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;

        FST::FST fst2(
            (char*)"main  return",
            14,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),                                             
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),                                             
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION(' ', 6)),                                             
            FST::NODE(1, FST::RELATION('r', 7)),
            FST::NODE(1, FST::RELATION('e', 8)),                                            
            FST::NODE(1, FST::RELATION('t', 9)),                                             
            FST::NODE(1, FST::RELATION('u', 10)),
            FST::NODE(1, FST::RELATION('r', 11)),
            FST::NODE(1, FST::RELATION('n', 12)),                                             
            FST::NODE(1, FST::RELATION(';', 13)),
            FST::NODE());

        if (FST::execute(fst2))
            std::cout << "Цепочка " << fst2.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst2.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_03 // main send; wait;□□return;
        FST::FST fst1(
            (char*)"main send; wait;  return;",
            26,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),                                             
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),                                             
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION('s', 6)),                                             
            FST::NODE(1, FST::RELATION('e', 7)),
            FST::NODE(1, FST::RELATION('n', 8)),                                              
            FST::NODE(1, FST::RELATION('d', 9)),                                             
            FST::NODE(1, FST::RELATION(';', 10)),
            FST::NODE(1, FST::RELATION(' ', 11)),
            FST::NODE(1, FST::RELATION('w', 12)),                                              
            FST::NODE(1, FST::RELATION('a', 13)),
            FST::NODE(1, FST::RELATION('i', 14)),
            FST::NODE(1, FST::RELATION('t', 15)),                                             
            FST::NODE(1, FST::RELATION(';', 16)),
            FST::NODE(1, FST::RELATION(' ', 17)),                                              
            FST::NODE(1, FST::RELATION(' ', 18)),
            FST::NODE(1, FST::RELATION('r', 19)),                                            
            FST::NODE(1, FST::RELATION('e', 20)),
            FST::NODE(1, FST::RELATION('t', 21)),                                             
            FST::NODE(1, FST::RELATION('u', 22)),                                              
            FST::NODE(1, FST::RELATION('r', 23)),
            FST::NODE(1, FST::RELATION('n', 24)),
            FST::NODE(1, FST::RELATION(';', 25)),
            FST::NODE());

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;

        FST::FST fst2(
            (char*)"main send; return;",
            26,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),                                             
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),                                              
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION('s', 6)),                                             
            FST::NODE(1, FST::RELATION('e', 7)),
            FST::NODE(1, FST::RELATION('n', 8)),                                             
            FST::NODE(1, FST::RELATION('d', 9)),                                             
            FST::NODE(1, FST::RELATION(';', 10)),
            FST::NODE(1, FST::RELATION(' ', 11)),
            FST::NODE(1, FST::RELATION('w', 12)),                                             
            FST::NODE(1, FST::RELATION('a', 13)),
            FST::NODE(1, FST::RELATION('i', 14)),
            FST::NODE(1, FST::RELATION('t', 15)),                                              
            FST::NODE(1, FST::RELATION(';', 16)),
            FST::NODE(1, FST::RELATION(' ', 17)),                                            
            FST::NODE(1, FST::RELATION(' ', 18)),
            FST::NODE(1, FST::RELATION('r', 19)),                                             
            FST::NODE(1, FST::RELATION('e', 20)),
            FST::NODE(1, FST::RELATION('t', 21)),                                             
            FST::NODE(1, FST::RELATION('e', 22)),                                              
            FST::NODE(1, FST::RELATION('r', 23)),
            FST::NODE(1, FST::RELATION('n', 24)),
            FST::NODE(1, FST::RELATION(';', 25)),
            FST::NODE());

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst2.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst2.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_04
        FST::FST fst1(
            (char*)"main send; wait; show;  return;", 32,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION('s', 6)),
            FST::NODE(1, FST::RELATION('e', 7)),
            FST::NODE(1, FST::RELATION('n', 8)),
            FST::NODE(1, FST::RELATION('d', 9)),
            FST::NODE(1, FST::RELATION(';', 10)),
            FST::NODE(1, FST::RELATION(' ', 11)),
            FST::NODE(1, FST::RELATION('w', 12)),
            FST::NODE(1, FST::RELATION('a', 13)),
            FST::NODE(1, FST::RELATION('i', 14)),
            FST::NODE(1, FST::RELATION('t', 15)),
            FST::NODE(1, FST::RELATION(';', 16)),
            FST::NODE(1, FST::RELATION(' ', 17)),
            FST::NODE(1, FST::RELATION('s', 18)),
            FST::NODE(1, FST::RELATION('h', 19)),
            FST::NODE(1, FST::RELATION('o', 20)),
            FST::NODE(1, FST::RELATION('w', 21)),
            FST::NODE(1, FST::RELATION(';', 22)),
            FST::NODE(1, FST::RELATION(' ', 23)),
            FST::NODE(1, FST::RELATION(' ', 24)),
            FST::NODE(1, FST::RELATION('r', 25)),
            FST::NODE(1, FST::RELATION('e', 26)),
            FST::NODE(1, FST::RELATION('t', 27)),
            FST::NODE(1, FST::RELATION('u', 28)),
            FST::NODE(1, FST::RELATION('r', 29)),
            FST::NODE(1, FST::RELATION('n', 30)),
            FST::NODE(1, FST::RELATION(';', 31)),
            FST::NODE()
        );

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_05
        FST::FST fst1(
            (char*)"main send; show;  return;", 26,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION('s', 6)),
            FST::NODE(1, FST::RELATION('e', 7)),
            FST::NODE(1, FST::RELATION('n', 8)),
            FST::NODE(1, FST::RELATION('d', 9)),
            FST::NODE(1, FST::RELATION(';', 10)),
            FST::NODE(1, FST::RELATION(' ', 11)),
            FST::NODE(1, FST::RELATION('s', 12)),
            FST::NODE(1, FST::RELATION('h', 13)),
            FST::NODE(1, FST::RELATION('o', 14)),
            FST::NODE(1, FST::RELATION('w', 15)),
            FST::NODE(1, FST::RELATION(';', 16)),
            FST::NODE(1, FST::RELATION(' ', 17)),
            FST::NODE(1, FST::RELATION(' ', 18)),
            FST::NODE(1, FST::RELATION('r', 19)),
            FST::NODE(1, FST::RELATION('e', 20)),
            FST::NODE(1, FST::RELATION('t', 21)),
            FST::NODE(1, FST::RELATION('u', 22)),
            FST::NODE(1, FST::RELATION('r', 23)),
            FST::NODE(1, FST::RELATION('n', 24)),
            FST::NODE(1, FST::RELATION(';', 25)),
            FST::NODE()
        );

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_06
        FST::FST fst1(
            (char*)"main send; send;  return;", 26,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION('s', 6)),
            FST::NODE(1, FST::RELATION('e', 7)),
            FST::NODE(1, FST::RELATION('n', 8)),
            FST::NODE(1, FST::RELATION('d', 9)),
            FST::NODE(1, FST::RELATION(';', 10)),
            FST::NODE(1, FST::RELATION(' ', 11)),
            FST::NODE(1, FST::RELATION('s', 12)),
            FST::NODE(1, FST::RELATION('e', 13)),
            FST::NODE(1, FST::RELATION('n', 14)),
            FST::NODE(1, FST::RELATION('d', 15)),
            FST::NODE(1, FST::RELATION(';', 16)),
            FST::NODE(1, FST::RELATION(' ', 17)),
            FST::NODE(1, FST::RELATION(' ', 18)),
            FST::NODE(1, FST::RELATION('r', 19)),
            FST::NODE(1, FST::RELATION('e', 20)),
            FST::NODE(1, FST::RELATION('t', 21)),
            FST::NODE(1, FST::RELATION('u', 22)),
            FST::NODE(1, FST::RELATION('r', 23)),
            FST::NODE(1, FST::RELATION('n', 24)),
            FST::NODE(1, FST::RELATION(';', 25)),
            FST::NODE()
        );

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_07
        FST::FST fst1(
            (char*)"main show; send;  return;", 26,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION('s', 6)),
            FST::NODE(1, FST::RELATION('h', 7)),
            FST::NODE(1, FST::RELATION('o', 8)),
            FST::NODE(1, FST::RELATION('w', 9)),
            FST::NODE(1, FST::RELATION(';', 10)),
            FST::NODE(1, FST::RELATION(' ', 11)),
            FST::NODE(1, FST::RELATION('s', 12)),
            FST::NODE(1, FST::RELATION('e', 13)),
            FST::NODE(1, FST::RELATION('n', 14)),
            FST::NODE(1, FST::RELATION('d', 15)),
            FST::NODE(1, FST::RELATION(';', 16)),
            FST::NODE(1, FST::RELATION(' ', 17)),
            FST::NODE(1, FST::RELATION(' ', 18)),
            FST::NODE(1, FST::RELATION('r', 19)),
            FST::NODE(1, FST::RELATION('e', 20)),
            FST::NODE(1, FST::RELATION('t', 21)),
            FST::NODE(1, FST::RELATION('u', 22)),
            FST::NODE(1, FST::RELATION('r', 23)),
            FST::NODE(1, FST::RELATION('n', 24)),
            FST::NODE(1, FST::RELATION(';', 25)),
            FST::NODE()
        );

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_08
        FST::FST fst1(
            (char*)"main send;  return;", 20,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION('s', 6)),
            FST::NODE(1, FST::RELATION('e', 7)),
            FST::NODE(1, FST::RELATION('n', 8)),
            FST::NODE(1, FST::RELATION('d', 9)),
            FST::NODE(1, FST::RELATION(';', 10)),
            FST::NODE(1, FST::RELATION(' ', 11)),
            FST::NODE(1, FST::RELATION(' ', 12)),
            FST::NODE(1, FST::RELATION('r', 13)),
            FST::NODE(1, FST::RELATION('e', 14)),
            FST::NODE(1, FST::RELATION('t', 15)),
            FST::NODE(1, FST::RELATION('u', 16)),
            FST::NODE(1, FST::RELATION('r', 17)),
            FST::NODE(1, FST::RELATION('n', 18)),
            FST::NODE(1, FST::RELATION(';', 19)),
            FST::NODE()
        );

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_09 // автомат читает все символы но не приходит в конечное состояние
        FST::FST fst1(
            (char*)"main  return;",
            15,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),                                             
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),                                            
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION(' ', 6)),                                             
            FST::NODE(1, FST::RELATION('r', 7)),
            FST::NODE(1, FST::RELATION('e', 8)),                                             
            FST::NODE(1, FST::RELATION('t', 9)),                                             
            FST::NODE(1, FST::RELATION('u', 10)),
            FST::NODE(1, FST::RELATION('r', 11)),
            FST::NODE(1, FST::RELATION('n', 12)),                                              
            FST::NODE(1, FST::RELATION(';', 13)),
            FST::NODE(1, FST::RELATION(';', 14)), // данный этап не выполняется
            FST::NODE());

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;
#endif

#ifdef TEST_CREATE_10 // автомат завершает работу досрочно так как не может перейти в следующее состояние
        FST::FST fst1(
            (char*)"main  return;",
            14,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),                                              
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),                                              
            FST::NODE(1, FST::RELATION(' ', 5)),
            FST::NODE(1, FST::RELATION(' ', 6)),                                              
            FST::NODE(1, FST::RELATION('h', 7)), // символа для перехода в слудующее состояние не совпадает
            FST::NODE(1, FST::RELATION('e', 8)),                                             
            FST::NODE(1, FST::RELATION('t', 9)),                                              
            FST::NODE(1, FST::RELATION('u', 10)),
            FST::NODE(1, FST::RELATION('r', 11)),
            FST::NODE(1, FST::RELATION('n', 12)),
            FST::NODE(1, FST::RELATION(';', 13)),
            FST::NODE());

        if (FST::execute(fst1))
            std::cout << "Цепочка " << fst1.string << " распознана" << std::endl;
        else
            std::cout << "Цепочка " << fst1.string << " не распознана" << std::endl;
#endif
    system("pause");
    return 0;
}
