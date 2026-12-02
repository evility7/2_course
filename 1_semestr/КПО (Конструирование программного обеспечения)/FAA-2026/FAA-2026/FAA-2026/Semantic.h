#pragma once
#include <stack>
#include <vector>
#include <map>
#include "Lexer.h"
#include "Error.h"
#include "LT.h"

namespace Semantic
{
    // Описание типа выражения (базовый тип данных и признак массива)
    struct ExprType {
        IT::IDDATATYPE dataType = IT::UNTYPE;
        bool isArray = false;

        bool operator==(const ExprType& other) const {
            return dataType == other.dataType && isArray == other.isArray;
        }
        bool operator!=(const ExprType& other) const {
            return !(*this == other);
        }
    };

    // Сигнатура функции (возвращаемый тип и список типов параметров)
    struct FuncSignature {
        ExprType returnType;
        std::vector<ExprType> paramTypes;
    };

    // Рабочий контекст семантического анализатора
    struct SemanticContext {
        Lex::Lex* lex = nullptr;
        std::stack<int> scopeStack;
        int nextScopeId = 1;
        std::map<int, FuncSignature> signatures;

        bool insideFunction = false;
        ExprType currentFuncReturnType;
        bool currentFuncHasReturn = false;
        int currentFuncLine = 0;
    };

    // Определение базового типа данных (INT или STR) по признаку op лексемы типа
    IT::IDDATATYPE ParseDataType(const LT::Entry& typeEntry);

    // Регистрация встроенных функций стандартной библиотеки (copy, to_int, to_str, pow)
    void RegisterBuiltins(SemanticContext& ctx);

    // Регистрация нового идентификатора в текущей области видимости и заполнение его атрибутов в IT
    int DeclareIdentifier(
        SemanticContext& ctx,
        int leIdx,
        IT::IDDATATYPE dataType,
        IT::IDTYPE idType,
        int currentScope,
        bool isArray = false,
        int arrSize = 0
    );

    // Поиск объявления идентификатора по стеку областей видимости и привязка индекса idxTI в LT
    int ResolveVariableOrFunc(SemanticContext& ctx, int leIdx);

    // Проверка согласования типов и допустимости операторов сравнения в логических условиях
    void CheckCondition(SemanticContext& ctx, int& pos, int line);

    // Проверка вызова функции (вида идентификатора, количества и типов фактических аргументов)
    ExprType EvaluateFunctionCall(SemanticContext& ctx, int funcItIdx, int& pos, int line);

    // Проверка обращения к элементу массива по индексу (признака массива, типа и границ индекса)
    ExprType EvaluateArrayAccess(SemanticContext& ctx, int arrItIdx, int& pos, int line);

    // Рекурсивный разбор и проверка совместимости типов в арифметических и тернарных выражениях
    ExprType EvaluateExpression(SemanticContext& ctx, int& pos);

    // Обработка объявления функции, её параметров и инициализация контроля оператора return
    void HandleFunction(SemanticContext& ctx, int& i, int line);

    // Обработка инструкций объявления переменных/массивов и присваивания значений (set)
    void HandleSet(SemanticContext& ctx, int& i, int line);

    // Обработка заголовков условных конструкций (if, loop) и вход в новую область видимости
    void HandleConditionBlock(SemanticContext& ctx, int& i, int line);

    // Проверка оператора ввода с клавиатуры (input допускает только скалярные переменные типа str)
    void HandleInput(SemanticContext& ctx, int& i, int line);

    // Проверка оператора возврата из функции (return) и соответствия возвращаемого типа
    void HandleReturn(SemanticContext& ctx, int& i, int line);

    // Проверка оператора вывода на экран (print допускает только выражения типа str)
    void HandlePrint(SemanticContext& ctx, int& i, int line);

    // Главная функция семантического анализа и дополнения таблиц LT и IT
    void Analyze(Lex::Lex& lex);
}
