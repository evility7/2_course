#include "stdafx.h"
#include "Lexical.h"
#include "FST.h"
#include "Error.h"
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cstdio>
#include <climits>
#include <stack>

namespace Lex
{
	// анализ токена
	// анализ идетификатора
	// анализ коллекции
	// анализ целочисленного литерала (8, 10)
	// сброс буфера

	void StringLiteralAnalyze(In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable, int &line, int &col, int &i) {
		unsigned char str_buf[TI_STR_MAXSIZE];
		int str_len = 0;
		i++; // пропуск открывающей кавычки

		while (str_len < in.size || str_buf[str_len] != '\'') {
			if (str_len >= TI_STR_MAXSIZE - 1) {
				throw ERROR_THROW_IN(105, line, col);
			}

			if (str_buf[str_len] == '\n') {
				line++;
				col = 0;
			}

			str_buf[str_len++] = in.text[i];
			i++;
			col++;
		}

		// проверка закрывающей кавычки
		if (str_len >= in.size || in.text[i] != '\'') {
			throw ERROR_THROW_IN(101, line, col); // незакрытый литерал
		}

		str_buf[str_len] = '\0';

		// добавление записи в таблицу идетификаторов
		IT::Entry ItEntry;
		ItEntry.iddatatype = IT::STR;
		ItEntry.idtype = IT::L;
		ItEntry.idxfirstLE = lextable.size;
		ItEntry.ScopeId = TI_SCORE_DEFAULT;
		ItEntry.value.vstr->len = str_len;                         //????????????????/// + 1
		strncpy_s(ItEntry.value.vstr->str, TI_STR_MAXSIZE, str_buf, str_len + 1); // ?????????????????/
		strncpy_s(ItEntry.id, sizeof(ItEntry.id), "L%d", idtable.size + 1);
		idtable.size++;

		IT::Add(idtable, ItEntry);

		// добавление записи в таблицу лексем
		LT::Entry entry;
		entry.idxTI = idtable.size - 1;
		entry.lexema[0] = LEX_LITERAL;
		entry.lexema[1] = '\0';
		entry.sn = line;

		LT::Add(lextable, entry);
	}


	void Analyze(In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable) {
		int line = 1;
		int col = 1;
		int ScopeId = 0; // глобальная область видимости
		bool isFun = false;
		bool hasToken = false;
		int elementType = IT::INT; // тип по умолчанию
		unsigned char buf[256];
		int buf_idx = 0;

		for (int i = 0; i < in.size; i++) {
			unsigned char ch = in.text[i];

			if (ch = '\n' && hasToken) {
				// сброс буфера
				line++;
				col = 0;
				hasToken = false;
				continue;
			}

			if (ch == '\'') {
				// анализ строки
				// спрос буфера
				hasToken = true;
				continue;
			}
			

			// разделители пробел \r space 0xA0
			if (std::strchr(";,/(){}[]'*", ch) != nullptr) {
				// обработка области видимости
				// обработка токена
				// сброс буфера
				continue;
			}

			// добавление символа в буфер
			if (buf_idx < sizeof(buf) - 1) {
				buf[buf_idx] = ch;
				col++;
			}
			else {
				// ошибка переполнение буфера
			}
		}
		}
		// финальная очистка
	}
}