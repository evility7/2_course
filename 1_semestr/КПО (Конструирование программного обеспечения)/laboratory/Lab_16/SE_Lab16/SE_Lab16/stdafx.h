#pragma once
#include <iostream> 
#include <string>
#include "FST.h"
#include <cstdarg>

#define TEST_CREATE_01    // Cтроки "aaabbbaba" и "aaabbbabba"
// #define TEST_CREATE_02    // main□□return;
// #define TEST_CREATE_03    // main send; wait;□□return;
// #define TEST_CREATE_04    // main send; wait; show;□□return;
// #define TEST_CREATE_05    // main send; show; □□return;
// #define TEST_CREATE_06    // main send; send;□□return;
// #define TEST_CREATE_07    // main show; send;□□return;
// #define TEST_CREATE_08    // main send;□□return;
// #define TEST_CREATE_09    // разбор проходит все символы входной цепочки, но при этом, цепочка не распознается
// #define TEST_CREATE_10    //  разбор завершается, не перебрав все символы входной цепочки