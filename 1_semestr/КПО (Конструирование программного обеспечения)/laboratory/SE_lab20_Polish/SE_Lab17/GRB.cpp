#include "GRB.h"
#include <cstdarg>
#include <cstring>
#include <string>

#define GRB_ERROR_SERIES 600
namespace GRB
{
#define NS(n) Rule::Chain::N(n)
#define TS(n) Rule::Chain::T(n)
	Greibach greibach(NS('S'), TS('$'),	// стартовый символ, дно стека
		7,				
		Rule(NS('S'), GRB_ERROR_SERIES + 0,	// неверная структура программы
			5,	// S->m{NrE;}; | tfi(F)B | m{NrE;};S | m{rE;}; | m{rE;};S
			Rule::Chain(8, TS('m'), TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), TS(';')),
			Rule::Chain(7, TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), NS('B')),
			Rule::Chain(9, TS('m'), TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), TS(';'), NS('S')),
			Rule::Chain(7, TS('m'), TS('{'), TS('r'), NS('E'), TS(';'), TS('}'), TS(';')),
			Rule::Chain(8, TS('m'), TS('{'), TS('r'), NS('E'), TS(';'), TS('}'), TS(';'), NS('S'))
		),
		Rule(NS('B'), GRB_ERROR_SERIES + 0, // неверная структура программы
			2,	// B->{NrE;}; | {NrE;};S
			Rule::Chain(7, TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), TS(';')),
			Rule::Chain(8, TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), TS(';'), NS('S'))
		),
		Rule(NS('N'), GRB_ERROR_SERIES + 1, // ошибочный оператор
			10,	// N->dti; | rE; | i=E; | dtfi(F); | pE; | dti;N | rE;N | i=E;N | dtfi(F);N | pE;N
			Rule::Chain(4, TS('d'), TS('t'), TS('i'), TS(';')),
			Rule::Chain(3, TS('r'), NS('E'), TS(';')),
			Rule::Chain(4, TS('i'), TS('='), NS('E'), TS(';')),
			Rule::Chain(8, TS('d'), TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';')),
			Rule::Chain(3, TS('p'), NS('E'), TS(';')),
			Rule::Chain(5, TS('d'), TS('t'), TS('i'), TS(';'), NS('N')),
			Rule::Chain(4, TS('r'), NS('E'), TS(';'), NS('N')),
			Rule::Chain(5, TS('i'), TS('='), NS('E'), TS(';'), NS('N')),
			Rule::Chain(9, TS('d'), TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS(';'), NS('N')),
			Rule::Chain(4, TS('p'), NS('E'), TS(';'), NS('N'))
		),
		Rule(NS('E'), GRB_ERROR_SERIES + 2, // ошибка в выражении
			8,	// E->i | l | (E) | i(W) | iM | lM | (E)M | i(W)M
			Rule::Chain(1, TS('i')),
			Rule::Chain(1, TS('l')),
			Rule::Chain(3, TS('('), NS('E'), TS(')')),
			Rule::Chain(4, TS('i'), TS('('), NS('W'), TS(')')),
			Rule::Chain(2, TS('i'), NS('M')),
			Rule::Chain(2, TS('l'), NS('M')),
			Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('M')),
			Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), NS('M'))
		),
		Rule(NS('M'), GRB_ERROR_SERIES + 2, // ошибка в выражении
			2,  // M->vE | vEM
			Rule::Chain(2, TS('v'), NS('E')),
			Rule::Chain(3, TS('v'), NS('E'), NS('M'))
		),
		Rule(NS('F'), GRB_ERROR_SERIES + 3, // ошибка в параметрах функции
			2,  // F->ti,F | ti
			Rule::Chain(4, TS('t'), TS('i'), TS(','), NS('F')),
			Rule::Chain(2, TS('t'), TS('i'))
		),
		Rule(NS('W'), GRB_ERROR_SERIES + 4, // ошибка в параметрах вызываемой функции
			4,  // W->i,W | l,W | i | l
			Rule::Chain(3, TS('i'), TS(','), NS('W')),
			Rule::Chain(3, TS('l'), TS(','), NS('W')),
			Rule::Chain(1, TS('i')),
			Rule::Chain(1, TS('l'))
		)
	);

	Rule::Chain::Chain(short psize, GRBALPHABET s, ...) {
		size = psize;
		nt = new GRBALPHABET[size];
		nt[0] = s;

		va_list p;
		va_start(p, s);

		for (int i = 1; i < size; i++) {
			nt[i] = GRBALPHABET(va_arg(p, int));
		}

		va_end(p);
	}

	Rule::Rule(GRBALPHABET pnn, int piderror, short psize, Chain c, ...) {
		nn = pnn;
		iderror = piderror;
		size = psize;

		chains = new Chain[size];
		chains[0] = c;

		va_list p;
		va_start(p, c);

		for (int i = 1; i < size; i++) {
			chains[i] = va_arg(p, Chain);
		}

		va_end(p);
	}

	Greibach::Greibach(GRBALPHABET pstartN, GRBALPHABET pstbottomT, short psize, Rule r, ...) {
		size = psize;
		startN = pstartN;
		stbottomT = pstbottomT;
		rules = new Rule[size];
		rules[0] = r;

		va_list p;
		va_start(p, r);

		for (int i = 1; i < size; i++) {
			rules[i] = va_arg(p, Rule);
		}

		va_end(p);
	}

	char* Rule::Chain::getCChain(char* b) {
		for (int i = 0; i < size; i++) {
			b[i] = Chain::alphabet_to_char(nt[i]);
		}

		b[size] = '\0';
		return b;
	}

	char* Rule::getCRule(char* b, short nchain) {
		char bchain[200];

		b[0] = Chain::alphabet_to_char(nn);
		b[1] = '-';
		b[2] = '>';
		b[3] = '\0';

		if (nchain >= 0 && nchain < size) {
			chains[nchain].getCChain(bchain);
			strcat_s(b, 205, bchain);
		}

		return b;
	}

	short Rule::getNextChain(GRBALPHABET t, Rule::Chain& pchain, short j) {
		short result = -1;

		for (int i = j + 1; i < size; i++) {
			if (chains[i].size > 0 && chains[i].nt[0] == t) {
				pchain = chains[i];
				result = (short)i;
				break;
			}
		}

		return result;
	}

	short Greibach::getRule(GRBALPHABET pnn, Rule& prule) {
		short result = -1;

		for (int i = 0; i < size; i++) {
			if (rules[i].size > 0 && rules[i].nn == pnn) {
				result = (short)i;
				prule = rules[i];
				break;
			}
		}

		return result;
	}

	Rule Greibach::getRule(short n) {
		Rule result;

		if (n >= 0 && n < size) {
			result = rules[n];
		}

		return result;
	}

	Greibach getGreibach() {
		return greibach;
	}
}