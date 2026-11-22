#include "stdafx.h"
#include "Error.h"
namespace Error
{
    // ñåğèè îøèáîê:  0 -  99 - ñèñòåìíûå îøèáêè
    //               100 - 109 - îøèáêè ïàğàìåòğîâ
    //               110 - 119 - îøèáêè îòêğûòèÿ è ÷òåíèÿ ôàéëîâ / ëåêñè÷åñêîãî àíàëèçà
    ERROR errors[ERROR_MAX_ENTRY] =  //òàáëèöà îøèáîê
    {
        ERROR_ENTRY(0, "Íåäîïóñòèìûé êîä îøèáêè"),
        ERROR_ENTRY(1, "Ñèñòåìíûé ñáîé"), // êîä îøèáêè âíå äèàïàçîíà 0 - ERROR_MAX_ENTRY
        ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5),
        ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),
        ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50),
        ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),
        ERROR_ENTRY(100, "Ïàğàìåòğ -in äîëæåí áûòü çàäàí"),
        ERROR_ENTRY(101, "Íå çàêğûòà ñòğîêîâàÿ êîíñòàíòà (îòñóòñòâóåò çàâåğøàşùàÿ êàâû÷êà)"),
        ERROR_ENTRY(102, "Ïåğåïîëíåíèå öåëî÷èñëåííîãî ëèòåğàëà"),
        ERROR_ENTRY_NODEF(103),
        ERROR_ENTRY(104, "Ïğåâûøåíà äëèíà âõîäíîãî ïàğàìåòğà"),
        ERROR_ENTRY(105, "Ñòğîêîâûé ëèòåğàë ïğåâûøàåò äîïóñòèìóş äëèíó"),
        ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107),
        ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),
        ERROR_ENTRY(110, "Îøèáêà ïğè îòêğûòèè ôàéëà ñ èñõîäíûì êîäîì (-in)"),
        ERROR_ENTRY_NODEF(111, "Íåèçâåñòàÿ îøèáêà"),
        ERROR_ENTRY(112, "Îøèáêà ïğè ñîçäàíèè ôàéëà ïğîòîêîëà(-log)"),
        ERROR_ENTRY_NODEF(113), ERROR_ENTRY(114, "Ïåğåïîëíåíèå òàáëèöû ëåêñåì"), ERROR_ENTRY(115, "İëåìåíò íå íàéäåí"),
        ERROR_ENTRY(116, "Ïåğåïîëíåíèå òàáëèöû èäåíòèôèêàòîğîâ"), ERROR_ENTRY_NODEF(117), ERROR_ENTRY(118, "Íåğàñïîçíàííûé ñèìâîë"), ERROR_ENTRY_NODEF(119),
        ERROR_ENTRY_NODEF10(120), ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
        ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),
        ERROR_ENTRY_NODEF100(200), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
        ERROR_ENTRY(600, "Íåâåğíàÿ ñòğóêòóğà ïğîãğàììû"),
        ERROR_ENTRY(601, "Îøèáî÷íûé îïåğàòîğ"),
        ERROR_ENTRY(602, "Îøèáêà â âûğàæåíèè"),
        ERROR_ENTRY(603, "Îøèáêà â ïàğàìåòğàõ ôóíêöèè"),
        ERROR_ENTRY(604, "Îøèáêà â ïàğàìåòğàõ âûçûâàåìîé ôóíêöèè"),
        ERROR_ENTRY_NODEF(605), ERROR_ENTRY_NODEF(606), ERROR_ENTRY_NODEF(607), ERROR_ENTRY_NODEF(608), ERROR_ENTRY_NODEF(609),
        ERROR_ENTRY_NODEF10(610), ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640),
        ERROR_ENTRY_NODEF10(650), ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680),
        ERROR_ENTRY_NODEF10(690),
        ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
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