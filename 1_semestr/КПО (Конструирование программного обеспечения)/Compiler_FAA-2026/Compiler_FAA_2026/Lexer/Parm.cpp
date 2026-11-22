#include "stdafx.h"
#include "Parm.h"
#include "Error.h"

namespace Parm
{
	PARM getparm(int argc, wchar_t* argv[]) {
		bool isIN = false;
		bool isOUT = false;
		bool isLOG = false;
		PARM p;

		for (int i = 1; i < argc; i++) { // argv[0] - имя программы
			if (std::wcslen(argv[i]) > PARM_MAX_SIZE) { // превышение максимально размера параметра
				throw ERROR_THROW(104);
			}

			if (wcsstr(argv[i], PARM_IN) == argv[i]) { // проверка наличия префикса
				wcscpy_s(p.in, PARM_MAX_SIZE, argv[i] + std::wcslen(PARM_IN)); // сдвигаем текущую позицию на длину префикса
				isIN = true;
			}
			else if (wcsstr(argv[i], PARM_OUT) == argv[i]) {
				wcscpy_s(p.out, PARM_MAX_SIZE, argv[i] + std::wcslen(PARM_OUT));
				isOUT = true;
			}
			else if (wcsstr(argv[i], PARM_LOG) == argv[i]) {
				wcscpy_s(p.log, PARM_MAX_SIZE, argv[i] + std::wcslen(PARM_LOG));
				isLOG = true;
			}
		}

		if (!isIN) {  // проверка наличия параметра -in
			throw ERROR_THROW(100);
		}

		if (!isOUT) {  // создание названия файла out при его отсутствии
			wcscpy_s(p.out, PARM_MAX_SIZE, p.in);
			wcscat_s(p.out, PARM_MAX_SIZE, PARM_OUT_DEFAULT_EXT);
		}

		if (!isLOG) {  // создание названия файла out при его отсутствии
			wcscpy_s(p.log, PARM_MAX_SIZE, p.in);
			wcscat_s(p.log, PARM_MAX_SIZE, PARM_LOG_DEFAULT_EXT);
		}

		return p;
	}
};