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

    void WriteInOut(OUT out, In::IN in)
    {
        if (out.stream && out.stream->is_open())
        {
            *(out.stream) << in.text << "\n";
        }
    }

    void WriteError(OUT out, Error::ERROR error)
    {
        if (out.stream && out.stream->is_open())
        {
            *(out.stream) << "Ошибка " << error.id << ": " << error.message << ", ";
            *(out.stream) << "cтрока " << error.inext.line << ", ";
            *(out.stream) << "позиция " << error.inext.col << "\n";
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
