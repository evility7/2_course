#pragma once
#include <cstddef>

namespace FST
{
    struct RELATION
    {
        char symbol;
        short nnode;
        RELATION(
            char c = 0x00,
            short ns = 0
        );
    };

    struct NODE
    {
        short n_relation;
        RELATION* relations;
        NODE();
        NODE(
            short n,
            RELATION rel, ...
        );
    };

    struct FST
    {
        const char* string;
        short position;
        short nstates;
        NODE* nodes;
        short* rstates;
        FST(
            const char* s,
            short ns,
            NODE n, ...
        );
    };

    typedef FST(*FSTFactory)(const char*);

    struct FSTRule {
        char lexeme;
        FSTFactory createFST;
    };

    bool execute(
        FST& fst
    );

    FST getFstStart(const char* str = nullptr);
    FST getFstEnd(const char* str = nullptr);
    FST getFstFunction(const char* str = nullptr);
    FST getFstInteger(const char* str = nullptr);
    FST getFstString(const char* str = nullptr);
    FST getFstCollection(const char* str = nullptr);
    FST getFstIf(const char* str = nullptr);
    FST getFstThen(const char* str = nullptr);
    FST getFstElse(const char* str = nullptr);
    FST getFstWhile(const char* str = nullptr);
    FST getFstReturn(const char* str = nullptr);
    FST getFstGiven(const char* str = nullptr);
    FST getFstYield(const char* str = nullptr);
    FST getFstOtherwise(const char* str = nullptr);
    FST getFstPrint(const char* str = nullptr);
    FST getFstGet(const char* str = nullptr);
    FST getFstDecLiteral(const char* str = nullptr);
    FST getFstDecDLiteral(const char* str = nullptr);
    FST getFstOctLiteral(const char* str = nullptr);
    FST getFstIdent(const char* str = nullptr);

    char IdentifySymbol(char c);
    char IdentifyOperator(const char* s);

    extern const FSTRule FST_TABLE[];
    extern const size_t FST_TABLE_SIZE;
}