#include "stdafx.h"
#include "Log.h"

namespace Log
{
    LOG getlog(wchar_t logfile[])
    {
        LOG log;
        if (logfile == nullptr || logfile[0] == L'\0')
        {
            return log;
        }

        wcscpy_s(log.logfile, logfile);
        log.stream = new std::ofstream();
        log.stream->open(logfile);

        if (!log.stream->is_open())
        {
            delete log.stream;
            log.stream = nullptr;
        }

        return log;
    }

    void WriteLine(LOG log, char* c, ...)
    {
        if (log.stream && log.stream->is_open())
        {
            char buffer[4096] = "";
            if (c != nullptr)
            {
                strcat_s(buffer, c);
            }

            va_list args;
            va_start(args, c);

            while (true) {
                char* next_str = va_arg(args, char*);

                if (next_str == nullptr || next_str[0] == '\0') {
                    break;
                }

                strcat_s(buffer, next_str);
            }
            va_end(args);

            *(log.stream) << buffer;
            log.stream->flush(); // Принудительно сбрасываем на диск
        }
    }

    void WriteLine(LOG log, wchar_t* c, ...) {
        if (log.stream == nullptr || !log.stream->is_open()) return;

        char main_buffer[4096] = ""; // Итоговый буфер для файла лога
        size_t converted = 0;

        // Переводим самый первый (обязательный) аргумент через встроенную функцию
        if (c != nullptr) {
            char first_part[512] = "";
            wcstombs_s(&converted, first_part, sizeof(first_part), c, _TRUNCATE);
            strcat_s(main_buffer, first_part);
        }

        va_list args;
        va_start(args, c);
        while (true) {
            wchar_t* next_wstr = va_arg(args, wchar_t*);
            if (next_wstr == nullptr || next_wstr[0] == L'\0') {
                break;
            }

            char next_part[512] = "";
            wcstombs_s(&converted, next_part, sizeof(next_part), next_wstr, _TRUNCATE);
            strcat_s(main_buffer, next_part);
        }

        va_end(args);
        (*log.stream) << main_buffer;
    }

    void WriteLog(LOG log) // вывод таблица лексем
    {
        if (log.stream && log.stream->is_open())
        {
            // Получаем текущее системное время
            std::time_t t = std::time(nullptr);
            std::tm now;
            localtime_s(&now, &t);

            char time_str[100];
            std::strftime(time_str, sizeof(time_str), "%d.%m.%Y %H:%M:%S", &now);

            *(log.stream) << "---- Протокол ------ " << time_str << "-----\n";
        }
    }
    void WriteTables(LOG log, LT::LexTable& lextable) // вывод таблицы лексем
    {
        if (!log.stream || !log.stream->is_open()) return;

        int currentLine = -1;
        for (int i = 0; i < lextable.size; i++)
        {
            if (lextable.table[i].sn != currentLine)
            {
                currentLine = lextable.table[i].sn;
                *(log.stream) << "\n" << std::setw(3) << std::setfill('0') << currentLine << ": ";
            }
            *(log.stream) << lextable.table[i].lexema;
        }
        *(log.stream) << "\n\n";
    }

    void WriteParm(LOG log, Parm::PARM parm)
    {
        if (log.stream && log.stream->is_open())
        {
            *(log.stream) << "---- Параметры ------\n";
            *(log.stream) << "-log: ";

            for (int i = 0; parm.log[i] != L'\0'; i++)
                log.stream->put((char)parm.log[i]);

            *(log.stream) << "\n";
            *(log.stream) << "-out: ";

            for (int i = 0; parm.out[i] != L'\0'; i++)
                log.stream->put((char)parm.out[i]);

            *(log.stream) << "\n";
            *(log.stream) << "-in:  ";

            for (int i = 0; parm.in[i] != L'\0'; i++)
                log.stream->put((char)parm.in[i]);

            *(log.stream) << "\n";
        }
    }

    void WriteIn(LOG log, In::IN in)
    {
        if (log.stream && log.stream->is_open())
        {
            *(log.stream) << "---- Исходные данные ------\n";
            *(log.stream) << "Всего символов : " << in.size << "\n";
            *(log.stream) << "Всего строк    : " << in.lines << "\n";
            *(log.stream) << "Пропущено      : " << in.ignor << "\n\n";
        }
    }

    void WriteError(LOG log, Error::ERROR error)
    {
        if (log.stream && log.stream->is_open())
        {
            *(log.stream) << "Ошибка " << error.id << ": " << error.message << ", ";
            *(log.stream) << "cтрока " << error.inext.line << ", ";
            *(log.stream) << "позиция " << error.inext.col << "\n";
        }
    }

    void Close(LOG log)
    {
        if (log.stream)
        {
            if (log.stream->is_open())
            {
                log.stream->close();
            }
            delete log.stream;
        }
    }
}