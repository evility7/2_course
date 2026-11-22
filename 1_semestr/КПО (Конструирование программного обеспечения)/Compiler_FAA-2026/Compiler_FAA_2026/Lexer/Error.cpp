#include "stdafx.h"
#include "Error.h"
namespace Error
{
    // серии ошибок:  0 -  99 - системные ошибки
    //               100 - 109 - ошибки параметров
    //               110 - 119 - ошибки открытия и чтения файлов / лексического анализа
    ERROR errors[ERROR_MAX_ENTRY] =  //таблица ошибок
    {
        ERROR_ENTRY(0, "Недопустимый код ошибки"),
        ERROR_ENTRY(1, "Системный сбой"),
        ERROR_ENTRY(2, "Недопустимый размер таблицы лексем"),
        ERROR_ENTRY(3, "Переполнение таблицы лексем"),
        ERROR_ENTRY(4, "Недопустимый размер таблицы идентификаторов"),
        ERROR_ENTRY(5, "Переполнение таблицы идентификаторов"),
        ERROR_ENTRY(6, "Элемент таблицы не найден"),
        ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),
        ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50),
        ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),
        ERROR_ENTRY(100, "Параметр -in должен быть задан"),
        ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102), ERROR_ENTRY_NODEF(103),
        ERROR_ENTRY(104, "Превышена длина входного параметра"),
        ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107),
        ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),
        ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"),
        ERROR_ENTRY(111, "Недопустимый символ в исходном тексте"),
        ERROR_ENTRY(112, "Ошибка при создании файла протокола(-log)"),
        ERROR_ENTRY(113, "Не закрыта строковая константа (отсутствует завершающая кавычка)"),
        ERROR_ENTRY(114, "Переполнение целочисленного литерала"),
        ERROR_ENTRY(115, "Строковый литерал превышает допустимую длину"),
        ERROR_ENTRY(116, "Недопустимая запись числового литерала"),
        ERROR_ENTRY(117, "Превышена допустимая длина лексемы"),
        ERROR_ENTRY(118, "Нераспознанный символ"),
        ERROR_ENTRY(119, "Не закрыт комментарий"),
        ERROR_ENTRY_NODEF10(120), ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
        ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),
        ERROR_ENTRY_NODEF100(200), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
        ERROR_ENTRY_NODEF100(600), ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };
    ERROR geterror(int id) {
        if (id > 0 && id < ERROR_MAX_ENTRY) {
            return errors[id];
        }
        else return errors[0];
    }

    ERROR geterrorin(int id, int line, int col) {
        ERROR err;

        if (id > 0 && id < ERROR_MAX_ENTRY) {
            err = errors[id];
        }
        else {
            err = errors[0];
        }

        err.inext.col = (short)col;
        err.inext.line = (short)line;
        return err;
    }
};