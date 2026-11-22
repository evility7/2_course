#include "stdafx.h"
#include "In.h"
#include "Error.h"

namespace In {
	IN getin(wchar_t infile[]) {
		unsigned char ch;
		int rule[256] = IN_CODE_TABLE;
		IN out_struct;
		out_struct.size = 0;
		out_struct.ignor = 0;
		out_struct.lines = 1;
		int col = 0;
		out_struct.text = new unsigned char[IN_MAX_LEN_TEXT];

		std::ifstream file(infile, std::ios::binary);
		if (!file.is_open())
		{
			delete[] out_struct.text;
			throw ERROR_THROW(110); // Ошибка: Файл не открылся
		}

		while (file.get((char&)ch)) {
			int code = (int)ch;
			if (rule[code] == IN::F) {
				col++;
				delete[] out_struct.text;
				file.close();
				throw ERROR_THROW_IN(111, out_struct.lines, col);
			}
			else if (rule[code] == IN::I) {
				if (code != 13) {
					out_struct.ignor++;
				}

				col++;
			}
			else {
				if (rule[code] != IN::T) {
					ch = (unsigned char)rule[code]; // Автоматическая подмена 'Y' на '!'
				}

				out_struct.text[out_struct.size] = ch;
				out_struct.size++;

				if (ch == IN_CODE_ENDL) {
					out_struct.lines++;
					col = 0;
				}
				else {
					col++;
				}
			}
		}
		file.close();
		out_struct.text[out_struct.size] = '\0';
		return out_struct;
	}
};