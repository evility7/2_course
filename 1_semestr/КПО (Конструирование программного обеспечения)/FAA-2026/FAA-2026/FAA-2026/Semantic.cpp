#include "Semantic.h"
#include <cstring>

namespace Semantic
{
    IT::IDDATATYPE ParseDataType(const LT::Entry& typeEntry) {
        if (typeEntry.op == 'i') return IT::INT;
        if (typeEntry.op == 's') return IT::STR;
        return IT::UNTYPE;
    }

    void RegisterBuiltins(SemanticContext& ctx) {
        auto addBuiltin = [&](const char* name, IT::IDDATATYPE retType, std::vector<IT::IDDATATYPE> params) {
            int idx = IT::IsId(ctx.lex->idtable, name, 0);
            if (idx == TI_NULLIDX) {
                IT::Entry entry;
                strncpy_s(entry.id, name, ID_MAXSIZE - 1);
                entry.iddatatype = retType;
                entry.idtype = IT::F;
                entry.scopeId = 0;
                entry.idxfirstLE = -1;
                IT::Add(ctx.lex->idtable, entry);
                idx = ctx.lex->idtable.size - 1;
            }
            else {
                ctx.lex->idtable.table[idx].iddatatype = retType;
                ctx.lex->idtable.table[idx].idtype = IT::F;
                ctx.lex->idtable.table[idx].scopeId = 0;
            }

            FuncSignature sig;
            sig.returnType = { retType, false };
            for (IT::IDDATATYPE p : params) {
                sig.paramTypes.push_back({ p, false });
            }
            ctx.signatures[idx] = sig;
            };

        addBuiltin("copy", IT::STR, { IT::STR });
        addBuiltin("to_int", IT::INT, { IT::STR });
        addBuiltin("to_str", IT::STR, { IT::INT });
        addBuiltin("pow", IT::INT, { IT::INT, IT::INT });
    }

    int DeclareIdentifier(
        SemanticContext& ctx,
        int leIdx,
        IT::IDDATATYPE dataType,
        IT::IDTYPE idType,
        int currentScope,
        bool isArray,
        int arrSize
    ) {
        LT::Entry& le = ctx.lex->lextable.table[leIdx];
        int rawItIdx = le.idxTI;
        const char* name = ctx.lex->idtable.table[rawItIdx].id;

        int existing = IT::IsId(ctx.lex->idtable, name, currentScope);
        if (existing != TI_NULLIDX && ctx.lex->idtable.table[existing].idtype != IT::UNDEF) {
            throw ERROR_THROW_IN(300, le.sn, 0);
        }

        int targetIdx = rawItIdx;
        if (ctx.lex->idtable.table[rawItIdx].idtype != IT::UNDEF) {
            IT::Entry newEntry;
            strncpy_s(newEntry.id, name, ID_MAXSIZE - 1);
            IT::Add(ctx.lex->idtable, newEntry);
            targetIdx = ctx.lex->idtable.size - 1;
            le.idxTI = targetIdx;
        }

        IT::Entry& entry = ctx.lex->idtable.table[targetIdx];
        entry.iddatatype = dataType;
        entry.idtype = idType;
        entry.scopeId = currentScope;
        entry.idxfirstLE = leIdx;
        entry.is_array = isArray;

        if (isArray) {
            if (dataType == IT::INT) entry.value.varr_int.size = arrSize;
            else if (dataType == IT::STR) entry.value.varr_str.size = arrSize;
        }
        else if (idType == IT::V || idType == IT::P) {
            if (dataType == IT::INT) entry.value.vint = TI_INT_DEFAULT;
            else if (dataType == IT::STR) {
                entry.value.vstr.len = 0;
                entry.value.vstr.str[0] = '\0';
            }
        }

        return targetIdx;
    }

    int ResolveVariableOrFunc(SemanticContext& ctx, int leIdx) {
        LT::Entry& le = ctx.lex->lextable.table[leIdx];
        const char* name = ctx.lex->idtable.table[le.idxTI].id;
        int foundIdx = IT::FindInScopes(ctx.lex->idtable, name, ctx.scopeStack);

        if (foundIdx == TI_NULLIDX || ctx.lex->idtable.table[foundIdx].idtype == IT::UNDEF) {
            throw ERROR_THROW_IN(301, le.sn, 0);
        }
        le.idxTI = foundIdx;
        return foundIdx;
    }

    void CheckCondition(SemanticContext& ctx, int& pos, int line) {
        ExprType left = EvaluateExpression(ctx, pos);
        char cmpOp = ctx.lex->lextable.table[pos].op;
        pos++; // 'c'
        ExprType right = EvaluateExpression(ctx, pos);

        if (left != right) throw ERROR_THROW_IN(305, line, 0);
        if (left.isArray) throw ERROR_THROW_IN(313, line, 0);

        // ƒл€ строк разрешены только == ('=') и != ('!')
        if (left.dataType == IT::STR && cmpOp != '=' && cmpOp != '!') {
            throw ERROR_THROW_IN(303, line, 0);
        }
    }

    ExprType EvaluateFunctionCall(SemanticContext& ctx, int funcItIdx, int& pos, int line) {
        IT::Entry& entry = ctx.lex->idtable.table[funcItIdx];
        if (entry.idtype != IT::F) throw ERROR_THROW_IN(306, line, 0);
        pos++; // '('

        std::vector<ExprType> argTypes;
        if (ctx.lex->lextable.table[pos].lexema[0] != LEX_RIGHTTHESIS) {
            while (true) {
                argTypes.push_back(EvaluateExpression(ctx, pos));
                if (ctx.lex->lextable.table[pos].lexema[0] == LEX_COMMA) pos++;
                else break;
            }
        }
        pos++; // ')'

        const auto& sig = ctx.signatures.at(funcItIdx);
        if (argTypes.size() != sig.paramTypes.size()) {
            throw ERROR_THROW_IN(308, line, 0);
        }
        for (size_t k = 0; k < argTypes.size(); k++) {
            if (argTypes[k] != sig.paramTypes[k]) {
                throw ERROR_THROW_IN(309, line, 0);
            }
        }
        return sig.returnType;
    }

    ExprType EvaluateArrayAccess(SemanticContext& ctx, int arrItIdx, int& pos, int line) {
        IT::Entry& entry = ctx.lex->idtable.table[arrItIdx];
        if (!entry.is_array) throw ERROR_THROW_IN(313, line, 0);
        pos++; // '['

        if (ctx.lex->lextable.table[pos].lexema[0] == LEX_LITERAL &&
            ctx.lex->lextable.table[pos + 1].lexema[0] == LEX_RIGHTBRACKET) {
            int litIdx = ctx.lex->lextable.table[pos].idxTI;
            if (ctx.lex->idtable.table[litIdx].iddatatype == IT::INT) {
                int indexVal = ctx.lex->idtable.table[litIdx].value.vint;
                int maxArr = (entry.iddatatype == IT::INT) ? entry.value.varr_int.size : entry.value.varr_str.size;
                if (indexVal < 0 || (maxArr > 0 && indexVal >= maxArr)) {
                    throw ERROR_THROW_IN(315, line, 0);
                }
            }
        }

        ExprType idxType = EvaluateExpression(ctx, pos);
        if (idxType.dataType != IT::INT || idxType.isArray) {
            throw ERROR_THROW_IN(314, line, 0);
        }
        pos++; // ']'
        return { entry.iddatatype, false };
    }

    ExprType EvaluateExpression(SemanticContext& ctx, int& pos) {
        ExprType leftType;
        int line = ctx.lex->lextable.table[pos].sn;
        char tok = ctx.lex->lextable.table[pos].lexema[0];

        if (tok == LEX_IF) { // if (E1 c E2) then E3 else E4
            pos += 2; // 'u', '('
            CheckCondition(ctx, pos, line);
            pos += 2; // ')', 'h'
            ExprType thenType = EvaluateExpression(ctx, pos);
            pos++; // 'e'
            ExprType elseType = EvaluateExpression(ctx, pos);
            if (thenType != elseType) throw ERROR_THROW_IN(304, line, 0);
            leftType = thenType;
        }
        else if (tok == LEX_MINUS) {
            pos++;
            ExprType opType = EvaluateExpression(ctx, pos);
            if (opType.isArray) {
                throw ERROR_THROW_IN(313, line, 0);
            }
            if (opType.dataType != IT::INT) {
                throw ERROR_THROW_IN(303, line, 0);
            }
            return { IT::INT, false };
        }
        else if (tok == LEX_LEFTHESIS) {
            pos++;
            leftType = EvaluateExpression(ctx, pos);
            pos++; // ')'
        }
        else if (tok == LEX_LITERAL) {
            int itIdx = ctx.lex->lextable.table[pos].idxTI;
            leftType = { ctx.lex->idtable.table[itIdx].iddatatype, false };
            pos++;
        }
        else if (tok == LEX_ID) {
            int foundIdx = ResolveVariableOrFunc(ctx, pos);
            IT::Entry& entry = ctx.lex->idtable.table[foundIdx];
            pos++;

            if (pos < ctx.lex->lextable.size && ctx.lex->lextable.table[pos].lexema[0] == LEX_LEFTHESIS) {
                leftType = EvaluateFunctionCall(ctx, foundIdx, pos, line);
            }
            else if (pos < ctx.lex->lextable.size && ctx.lex->lextable.table[pos].lexema[0] == LEX_LEFTBRACKET) {
                leftType = EvaluateArrayAccess(ctx, foundIdx, pos, line);
            }
            else {
                if (entry.idtype == IT::F) throw ERROR_THROW_IN(307, line, 0);
                leftType = { entry.iddatatype, entry.is_array };
            }
        }

        // ’вост выражени€ M: арифметические операции (+, -, *, /, %)
        while (pos < ctx.lex->lextable.size) {
            char nextTok = ctx.lex->lextable.table[pos].lexema[0];
            if (nextTok != LEX_PLUS && nextTok != LEX_MINUS) break;

            char op = ctx.lex->lextable.table[pos].op;
            int opLine = ctx.lex->lextable.table[pos].sn;
            pos++;

            if (leftType.isArray) throw ERROR_THROW_IN(313, opLine, 0);
            if (leftType.dataType == IT::STR) throw ERROR_THROW_IN(303, opLine, 0);

            if ((op == '/' || op == '%') && ctx.lex->lextable.table[pos].lexema[0] == LEX_LITERAL) {
                int litIdx = ctx.lex->lextable.table[pos].idxTI;
                if (ctx.lex->idtable.table[litIdx].iddatatype == IT::INT && ctx.lex->idtable.table[litIdx].value.vint == 0) {
                    throw ERROR_THROW_IN((op == '/') ? 316 : 317, opLine, 0);
                }
            }

            ExprType rightType = EvaluateExpression(ctx, pos);
            if (rightType.isArray) throw ERROR_THROW_IN(313, opLine, 0);
            if (leftType != rightType) throw ERROR_THROW_IN(304, opLine, 0);
        }

        return leftType;
    }

    void HandleFunction(SemanticContext& ctx, int& i, int line) {
        IT::IDDATATYPE retBaseType = ParseDataType(ctx.lex->lextable.table[i + 1]);

        int funcItIdx = DeclareIdentifier(ctx, i + 2, retBaseType, IT::F, 0, false, 0);
        i += 4; // 'f', 't', 'i', '('
        ctx.insideFunction = true;
        ctx.currentFuncReturnType = { retBaseType, false };
        ctx.currentFuncHasReturn = false;
        ctx.currentFuncLine = line;
        int funcScope = IT::EnterScope(ctx.scopeStack, ctx.nextScopeId);
        FuncSignature sig;
        sig.returnType = ctx.currentFuncReturnType;
        while (ctx.lex->lextable.table[i].lexema[0] != LEX_RIGHTTHESIS) {
            if (ctx.lex->lextable.table[i].lexema[0] == LEX_INT) {
                IT::IDDATATYPE pBaseType = ParseDataType(ctx.lex->lextable.table[i]);
                i++; // 't'
                bool pIsArray = false;
                if (ctx.lex->lextable.table[i].lexema[0] == LEX_LEFTBRACKET) {
                    pIsArray = true;
                    i += 2; // '[' ']'
                }
                DeclareIdentifier(ctx, i, pBaseType, IT::P, funcScope, pIsArray, 0);
                sig.paramTypes.push_back({ pBaseType, pIsArray });
                i++; // 'i'
            }
            else {
                i++; // ','
            }
        }
        ctx.signatures[funcItIdx] = sig;
        i += 2; // ')' и ':'
    }
    void HandleSet(SemanticContext& ctx, int& i, int line) {
        i++; // 's'
        if (ctx.lex->lextable.table[i].lexema[0] == LEX_INT) { // объ€вление
            IT::IDDATATYPE varType = ParseDataType(ctx.lex->lextable.table[i]);
            i++; // 't'
            if (ctx.lex->lextable.table[i].lexema[0] == LEX_LEFTBRACKET) {
                int sizeLitIdx = ctx.lex->lextable.table[i + 1].idxTI;
                int arrSize = ctx.lex->idtable.table[sizeLitIdx].value.vint;
                if (ctx.lex->idtable.table[sizeLitIdx].iddatatype != IT::INT || arrSize <= 0 || arrSize > TI_ARR_MAXSIZE) {
                    throw ERROR_THROW_IN(312, line, 0);
                }
                DeclareIdentifier(ctx, i + 3, varType, IT::V, ctx.scopeStack.top(), true, arrSize);
                i += 5; // '[', 'l', ']', 'i', ';'
            }
            else if (ctx.lex->lextable.table[i + 1].lexema[0] == LEX_ASSIGN) {
                DeclareIdentifier(ctx, i, varType, IT::V, ctx.scopeStack.top(), false);
                i += 2; // 'i', '='
                ExprType exprType = EvaluateExpression(ctx, i);
                if (exprType.isArray) throw ERROR_THROW_IN(313, line, 0);
                if (varType != exprType.dataType) throw ERROR_THROW_IN(302, line, 0);
                i++; // ';'
            }
            else {
                DeclareIdentifier(ctx, i, varType, IT::V, ctx.scopeStack.top(), false);
                i += 2; // 'i', ';'
            }
        }
        else { // присваивание
            int foundIdx = ResolveVariableOrFunc(ctx, i);
            IT::Entry& entry = ctx.lex->idtable.table[foundIdx];
            if (entry.idtype == IT::F) throw ERROR_THROW_IN(307, line, 0);
            i++; // 'i'
            if (ctx.lex->lextable.table[i].lexema[0] == LEX_LEFTBRACKET) {
                EvaluateArrayAccess(ctx, foundIdx, i, line);
            }
            else if (entry.is_array) {
                throw ERROR_THROW_IN(313, line, 0);
            }
            i++; // '='
            ExprType exprType = EvaluateExpression(ctx, i);
            if (exprType.isArray) throw ERROR_THROW_IN(313, line, 0);
            if (entry.iddatatype != exprType.dataType) throw ERROR_THROW_IN(302, line, 0);
            i++; // ';'
        }
    }
    void HandleConditionBlock(SemanticContext& ctx, int& i, int line) {
        i += 2; // 'w'/'u', '('
        CheckCondition(ctx, i, line);
        i += 2; // ')', ':'
        IT::EnterScope(ctx.scopeStack, ctx.nextScopeId);
    }
    void HandleInput(SemanticContext& ctx, int& i, int line) {
        i++; // 'q'
        int foundIdx = ResolveVariableOrFunc(ctx, i);
        IT::Entry& entry = ctx.lex->idtable.table[foundIdx];
        if (entry.idtype == IT::F) throw ERROR_THROW_IN(307, line, 0);
        if (entry.is_array) throw ERROR_THROW_IN(313, line, 0);
        if (entry.iddatatype != IT::STR) throw ERROR_THROW_IN(318, line, 0);
        i += 2; // 'i', ';'
    }
    void HandleReturn(SemanticContext& ctx, int& i, int line) {
        if (!ctx.insideFunction) throw ERROR_THROW_IN(311, line, 0);
        i++; // 'r'
        ExprType retExprType = EvaluateExpression(ctx, i);
        if (retExprType != ctx.currentFuncReturnType) {
            throw ERROR_THROW_IN(310, line, 0);
        }
        ctx.currentFuncHasReturn = true;
        i++; // ';'
    }
    void HandlePrint(SemanticContext& ctx, int& i, int line) {
        i++; // 'p'
        ExprType exprType = EvaluateExpression(ctx, i);
        if (exprType.isArray) throw ERROR_THROW_IN(313, line, 0);
        if (exprType.dataType != IT::STR) throw ERROR_THROW_IN(320, line, 0);
        i++; // ';'
    }
    void Analyze(Lex::Lex& lex) {
        SemanticContext ctx;
        ctx.lex = &lex;
        ctx.scopeStack.push(0);
        RegisterBuiltins(ctx);
        int i = 0;
        while (i < lex.lextable.size) {
            char tok = lex.lextable.table[i].lexema[0];
            int line = lex.lextable.table[i].sn;
            switch (tok) {
            case LEX_FUN:
                HandleFunction(ctx, i, line);
                break;
            case LEX_START:
                ctx.insideFunction = false;
                ctx.currentFuncReturnType = { IT::UNTYPE, false };
                IT::EnterScope(ctx.scopeStack, ctx.nextScopeId);
                i += 2;
                break;
            case LEX_END:
                IT::LeaveScope(ctx.scopeStack);
                i += 2;
                break;
            case LEX_SET:
                HandleSet(ctx, i, line);
                break;
            case LEX_LOOP:
            case LEX_IF:
                HandleConditionBlock(ctx, i, line);
                break;
            case LEX_ELSE:
                IT::LeaveScope(ctx.scopeStack);
                IT::EnterScope(ctx.scopeStack, ctx.nextScopeId);
                i += 2;
                break;
            case LEX_BLOCK_END:
                IT::LeaveScope(ctx.scopeStack);
                if (ctx.scopeStack.size() == 1 && ctx.insideFunction) {
                    if (!ctx.currentFuncHasReturn) {
                        throw ERROR_THROW_IN(319, ctx.currentFuncLine, 0);
                    }
                    ctx.insideFunction = false;
                    ctx.currentFuncReturnType = { IT::UNTYPE, false };
                }
                i += 2;
                break;
            case LEX_PRINT:
                HandlePrint(ctx, i, line);
                break;
            case LEX_INPUT:
                HandleInput(ctx, i, line);
                break;
            case LEX_RETURN:
                HandleReturn(ctx, i, line);
                break;
            case LEX_ID:
                EvaluateExpression(ctx, i);
                i++;
                break;
            default:
                i++;
                break;
            }
        }
    }
}