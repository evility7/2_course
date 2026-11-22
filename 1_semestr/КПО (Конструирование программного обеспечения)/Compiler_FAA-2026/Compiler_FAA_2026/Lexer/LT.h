#pragma once
#define LEXEMA_FIXSIZE 1
#define LT_MAXSIZE     4096
#define LT_TI_NULLIDX  0xffffffff
#define LEX_START      's'
#define LEX_END        'e'
#define LEX_INTEGER    't'
#define LEX_STRING     't'
#define LEX_COLLECTION 'c'
#define LEX_ID         'i'
#define LEX_LITERAL    'l'
#define LEX_FUNCTION   'f'
#define LEX_RETURN     'r'
#define LEX_PRINT      'p'
#define LEX_GET        'u'
#define LEX_IF         'a'
#define LEX_THEN       'h'
#define LEX_ELSE       'k'
#define LEX_WHILE      'w'
#define LEX_GIVEN      'g'
#define LEX_YIELD      'y'
#define LEX_OTHERWISE  'o'
#define LEX_SEMICOLON  ';'
#define LEX_COMMA      ','
#define LEX_DOT        '.'
#define LEX_LEFTBRACE  '{'
#define LEX_BRACELET   '}'
#define LEX_LEFTTHESIS '('
#define LEX_RIGHTTHESIS ')'
#define LEX_LEFTBRACKET '['
#define LEX_RIGHTBRACKET ']'
#define LEX_ASSIGN     '='
#define LEX_LESS       '<'
#define LEX_MORE       '>'
#define LEX_PLUS       '+'
#define LEX_MINUS      '-'
#define LEX_STAR       '*'
#define LEX_DIRSLASH   '/'
#define LEX_PERCENT    '%'
#define LEX_EQ         'q'
#define LEX_NOTEQ      'n'
#define LEX_LESSEQ     'x'
#define LEX_MOREEQ     'z'
#define LEX_ARROW      'b'

namespace LT
{
    struct Entry       // строка таблицы лексем
    {
        char lexema[LEXEMA_FIXSIZE];   // лексема
        int sn;                        // номер строки в исходном тексте
        int idxTI;                     // индекс в таблице идентификаторов или LT_TI_NULLIDX
    };

    struct LexTable    // экземпл€р таблицы лексем
    {
        int maxsize;                   // емкость таблицы лексем < LT_MAXSIZE
        int size;                      // текущий размер таблицы лексем < maxsize
        Entry* table;                  // массив строк таблицы лексем
    };

    LexTable Create(       // создать таблицу лексем
        int size       // емкость таблицы лексем < LT_MAXSIZE
    );

    void Add(              // добавить строку в таблицу лексем
        LexTable& lextable,    // экземпл€р таблицы лексем
        Entry entry            // строка таблицы лексем
    );

    Entry GetEntry(        // получить строку таблицы лексем
        LexTable& lextable,    // экземпл€р таблицы лексем
        int n                  // номер получаемой строки
    );

    void Delete(LexTable& lextable);   // удалить таблицу лексем (освободить пам€ть)
};
