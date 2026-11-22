#include "stdafx.h"
#include "Out.h"

namespace Out
{
    OUT getout(wchar_t outfile[])
    {
        OUT out;
        if (outfile == nullptr || outfile[0] == L'\0')
        {
            return out;
        }

        wcscpy_s(out.outfile, outfile);
        out.stream = new std::ofstream();
        out.stream->open(outfile);

        if (!out.stream->is_open())
        {
            delete out.stream;
            out.stream = nullptr;
        }

        return out;
    }

    void WriteInOut(OUT out, IT::IdTable& idtable)
    {
        if (out.stream && out.stream->is_open())
        {
            *(out.stream) << "\nÒÀÁËÈÖÀ ÈÄÅÍÒÈÔÈÊÀÒÎĞÎÂ\n\n";

            // Øàïêà ñ ğàâíûìè îòñòóïàìè
            *(out.stream) << std::left
                << std::setw(5) << "¹"
                << std::setw(16) << "Èäåíòèôèêàòîğ"
                << std::setw(8) << "Òèï"
                << std::setw(8) << "Âèä"
                << std::setw(12) << "Èíäåêñ ÒË"
                << "Çíà÷åíèå\n";

            // Ñòğîêè òàáëèöû
            for (int i = 0; i < idtable.size; i++)
            {
                *(out.stream) << std::left
                    << std::setw(5) << i
                    << std::setw(16) << idtable.table[i].id
                    << std::setw(8) << (idtable.table[i].iddatatype == IT::INT ? "INT" : "STR")
                    << std::setw(8) << (idtable.table[i].idtype == IT::V ? "VAR" :
                        (idtable.table[i].idtype == IT::F ? "FUNC" :
                            (idtable.table[i].idtype == IT::P ? "PAR" : "LIT")))
                    << std::setw(12) << idtable.table[i].idxfirstLE;

                if (idtable.table[i].iddatatype == IT::INT)
                {
                    if (idtable.table[i].idtype == IT::L || idtable.table[i].idtype == IT::V)
                        *(out.stream) << idtable.table[i].value.vint;
                    else
                        *(out.stream) << "-";
                }
                else
                {
                    if (idtable.table[i].value.vstr && idtable.table[i].value.vstr->str)
                        *(out.stream) << "\"" << idtable.table[i].value.vstr->str << "\"";
                    else
                        *(out.stream) << "-";
                }

                *(out.stream) << "\n";
            }
            *(out.stream) << "\n";
        }
    }

    void WriteError(OUT out, Error::ERROR error)
    {
        if (out.stream && out.stream->is_open())
        {
            *(out.stream) << "Îøèáêà " << error.id << ": " << error.message << ", ";
            *(out.stream) << "còğîêà " << error.inext.line << ", ";
            *(out.stream) << "ïîçèöèÿ " << error.inext.col << "\n";
        }
    }

    void Close(OUT out)
    {
        if (out.stream)
        {
            if (out.stream->is_open())
            {
                out.stream->close();
            }
            delete out.stream;
        }
    }
}
