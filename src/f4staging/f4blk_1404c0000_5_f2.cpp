// src/f4staging/f4blk_1404c0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "ScriptLocals.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

// @f4 0x1404c5110
namespace f4m_1404c5110 {
class TESObjectREFR;

// src: PDB 1.10.155
enum EXPRESSION_OPERATORS
{
    EXP_LEFTPAREN = 0,
    EXP_RIGHTPAREN = 1,
    EXP_AND = 2,
    EXP_OR = 3,
    EXP_LESSEQUAL = 4,
    EXP_LESS = 5,
    EXP_GREATEREQUAL = 6,
    EXP_GREATER = 7,
    EXP_EQUAL = 8,
    EXP_NOTEQUAL = 9,
    EXP_SUBTRACT = 10,
    EXP_ADD = 11,
    EXP_MULTIPLY = 12,
    EXP_DIVIDE = 13,
    EXP_MODULUS = 14,
    EXP_UNARYMINUS = 15,
    EXP_COUNT = 16
};

// src: PDB 1.10.155
enum EXPRESSION_ERROR
{
    ERROR_EXPRESSION_NOERROR = 0,
    ERROR_EXPRESSION_OUTOFMEMORY = 1,
    ERROR_EXPRESSION_STACKOVERFLOW = 2,
    ERROR_EXPRESSION_STACKUNDERFLOW = 3,
    ERROR_EXPRESSION_DIVIDEBYZERO = 4,
    ERROR_EXPRESSION_SYNTAX = 5,
    ERROR_EXPRESSION_BADOBJECTPOINTER = 6,
    ERROR_EXPRESSION_COUNT = 7
};

// src: PDB 1.10.155
struct ExpressionOperand
{
    char Type;
    union
    {
        int eoLong;
        float eoDouble;
    };
};

// src: PDB 1.10.155 (members); method names src: reasoned
template <class TStackElement, int iStackCapacity>
struct Stack
{
    enum
    {
        FullStack = iStackCapacity,
        EmptyStack = -1
    };

    TStackElement items[iStackCapacity];
    int top;

    bool IsEmpty() const { return top == EmptyStack; }
    TStackElement Pop() { return items[top--]; }
    void Push(const TStackElement& item) { items[++top] = item; }
};

class Script
{
public:
    static bool GetValue(float& arValue, const char* apString, unsigned int& auiOffset,
                         TESObjectREFR* apFunctionOwner, TESObjectREFR* apContainer, Script* apScript,
                         ScriptLocals* apScriptLocals, bool abEndian);
};

namespace TESScript
{
    // src: PC_PDB_2019 0x1404c5cc0
    inline bool IsAnInteger(char* apString)
    {
        if (nullptr == apString)
            return false;
        if ((apString[0] < '0' || apString[0] > '9') && apString[0] != '-')
            return false;
        char cChar = apString[1];
        if (cChar == '\0' && apString[0] == '-')
            return false;
        char* pChar = apString + 2;
        bool bInteger = true;
        while (bInteger && cChar)
        {
            if (cChar < '0' || cChar > '9')
                bInteger = false;
            cChar = *pChar++;
        }
        return bInteger;
    }

    bool IsAFloat(char* apString);
}

class CExpression
{
public:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;

    unsigned int GetNextToken(char** apPostfix, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian,
                              char** apScriptData);
    float Eval(const char* sptr, TESObjectREFR* apFunctionOwner, TESObjectREFR* apContainer, Script* script,
               ScriptLocals* scriptLocals, int postfixSize, bool abEndian);
};

struct SCRIPT_OPERATOR
{
    char pOperator[8];
};

extern SCRIPT_OPERATOR scriptOperators[EXP_COUNT];

// @f4-second-body 0x1404c4d40
unsigned int CExpression::GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian,
                                       char** apScriptData)
{
    char* pInput = *appInput;
    char* pToken = apToken;
    bool bFirst = true;
    aeOperator = EXP_COUNT;
    while (*pInput && *pInput < '!')
    {
        ++pInput;
        if (abEndian && apScriptData)
            ++*apScriptData;
    }
    while (*pInput)
    {
        char c = *pInput;
        if (c == 'X')
        {
            short sValue = *(short*)(pInput + 1);
            if ((unsigned short)(sValue - 0x1000) <= 0x331 || (unsigned short)(sValue - 0x100) <= 0x208)
            {
                size_t uiLength = (short)(*(short*)(pInput + 3) + 5);
                memcpy(pToken, pInput, uiLength);
                pToken += uiLength;
                pInput += uiLength;
                break;
            }
        }
        else if (c == 'G' || c == 'Z' || c == 'f' || c == 'l' || c == 's' || c == 'r')
        {
            pToken[0] = c;
            pToken[1] = pInput[1];
            pToken[2] = pInput[2];
            pToken += 3;
            pInput += 3;
            if (c != 'r')
                break;
            bFirst = false;
            continue;
        }
        else if (c == 'n')
        {
            for (int i = 0; i < 5; ++i)
                *pToken++ = *pInput++;
            break;
        }
        else if (c == 'z')
        {
            for (int i = 0; i < 9; ++i)
                *pToken++ = *pInput++;
            break;
        }
        else if (c == '"')
        {
            *pToken++ = *pInput++;
            while (*pInput && *pInput != '"')
                *pToken++ = *pInput++;
            if (*pInput == '"')
                *pToken++ = *pInput++;
            break;
        }
        else if (c == ' ' || c == '\t')
        {
            break;
        }
        bool bPartial = false;
        bool bFound = false;
        unsigned int i;
        for (i = 0; i < EXP_COUNT; ++i)
        {
            const char* pOperator = scriptOperators[i].pOperator;
            int j = 0;
            bFound = true;
            while (pOperator[j] && pOperator[j] == pInput[j])
            {
                bPartial = true;
                ++j;
            }
            if (!pOperator[j])
                break;
            bFound = false;
        }
        aeOperator = (EXPRESSION_OPERATORS)i;
        if (bFound)
        {
            if (bFirst)
            {
                for (const char* pOperator = scriptOperators[i].pOperator; *pOperator; ++pOperator)
                {
                    *pToken++ = *pOperator;
                    ++pInput;
                }
            }
            else
            {
                aeOperator = EXP_COUNT;
            }
            break;
        }
        if (bPartial)
            m_ExpressionError = ERROR_EXPRESSION_SYNTAX;
        *pToken++ = c;
        bFirst = false;
        ++pInput;
    }
    *pToken = '\0';
    *appInput = pInput;
    return (unsigned int)(pToken - apToken);
}

// src: PC_PDB_2019 0x1404c5110
float CExpression::Eval(const char* sptr, TESObjectREFR* apFunctionOwner, TESObjectREFR* apContainer, Script* script,
                        ScriptLocals* scriptLocals, int postfixSize, bool abEndian)
{
    char tokenBuffer[64];
    char postfix[513];
    char* tokenInPostfix;
    char* pscriptData = (char*)sptr;
    EXPRESSION_OPERATORS eOperator = EXP_COUNT;
    ExpressionOperand reo;
    ExpressionOperand eo;
    ExpressionOperand leo;

    reo.Type = 0;
    reo.eoDouble = 0.0f;
    if (!postfixSize || m_ExpressionError != ERROR_EXPRESSION_NOERROR)
        return 0.0f;
    m_operandStack.top = m_operandStack.EmptyStack;
    if (postfixSize > 512)
    {
        m_ExpressionError = ERROR_EXPRESSION_OUTOFMEMORY;
        return 0.0f;
    }
    memcpy(postfix, sptr, postfixSize);
    postfix[postfixSize] = '\0';
    tokenInPostfix = postfix;

    unsigned int uiTokenOffset = GetNextToken(&tokenInPostfix, tokenBuffer, eOperator, abEndian, &pscriptData);
    while (uiTokenOffset)
    {
        char* pCurrentData = pscriptData;
        if (eOperator >= EXP_AND && eOperator <= EXP_UNARYMINUS)
        {
            if (m_operandStack.IsEmpty())
            {
                m_ExpressionError = ERROR_EXPRESSION_STACKUNDERFLOW;
                return 0.0f;
            }
            eo = m_operandStack.Pop();
            if (eOperator == EXP_UNARYMINUS)
            {
                if (!eo.Type)
                    reo.eoLong = -eo.eoLong;
                else
                    reo.eoDouble = -eo.eoDouble;
                reo.Type = eo.Type;
                m_operandStack.Push(reo);
            }
            else
            {
                if (m_operandStack.IsEmpty())
                {
                    m_ExpressionError = ERROR_EXPRESSION_STACKUNDERFLOW;
                    return 0.0f;
                }
                leo = m_operandStack.Pop();
                switch (eOperator)
                {
                case EXP_AND:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong && eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong && eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble && eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble && eo.eoDouble;
                    }
                    break;
                case EXP_OR:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong || eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong || eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble || eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble || eo.eoDouble;
                    }
                    break;
                case EXP_GREATER:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong > eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong > eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble > eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble > eo.eoDouble;
                    }
                    break;
                case EXP_GREATEREQUAL:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong >= eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong >= eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble >= eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble >= eo.eoDouble;
                    }
                    break;
                case EXP_LESS:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong < eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong < eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble < eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble < eo.eoDouble;
                    }
                    break;
                case EXP_LESSEQUAL:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong <= eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong <= eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble <= eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble <= eo.eoDouble;
                    }
                    break;
                case EXP_EQUAL:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong == eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong == eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble == eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble == eo.eoDouble;
                    }
                    break;
                case EXP_NOTEQUAL:
                    reo.Type = 0;
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoLong != eo.eoLong;
                        else
                            reo.eoLong = leo.eoLong != eo.eoDouble;
                    }
                    else
                    {
                        if (!eo.Type)
                            reo.eoLong = leo.eoDouble != eo.eoLong;
                        else
                            reo.eoLong = leo.eoDouble != eo.eoDouble;
                    }
                    break;
                case EXP_SUBTRACT:
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                        {
                            reo.Type = 0;
                            reo.eoLong = leo.eoLong - eo.eoLong;
                        }
                        else
                        {
                            reo.Type = 1;
                            reo.eoDouble = leo.eoLong - eo.eoDouble;
                        }
                    }
                    else
                    {
                        reo.Type = 1;
                        if (!eo.Type)
                            reo.eoDouble = leo.eoDouble - eo.eoLong;
                        else
                            reo.eoDouble = leo.eoDouble - eo.eoDouble;
                    }
                    break;
                case EXP_ADD:
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                        {
                            reo.Type = 0;
                            reo.eoLong = leo.eoLong + eo.eoLong;
                        }
                        else
                        {
                            reo.Type = 1;
                            reo.eoDouble = leo.eoLong + eo.eoDouble;
                        }
                    }
                    else
                    {
                        reo.Type = 1;
                        if (!eo.Type)
                            reo.eoDouble = leo.eoDouble + eo.eoLong;
                        else
                            reo.eoDouble = leo.eoDouble + eo.eoDouble;
                    }
                    break;
                case EXP_MULTIPLY:
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                        {
                            reo.Type = 0;
                            reo.eoLong = leo.eoLong * eo.eoLong;
                        }
                        else
                        {
                            reo.Type = 1;
                            reo.eoDouble = leo.eoLong * eo.eoDouble;
                        }
                    }
                    else
                    {
                        reo.Type = 1;
                        if (!eo.Type)
                            reo.eoDouble = leo.eoDouble * eo.eoLong;
                        else
                            reo.eoDouble = leo.eoDouble * eo.eoDouble;
                    }
                    break;
                case EXP_DIVIDE:
                case EXP_MODULUS:
                    if (!leo.Type)
                    {
                        if (!eo.Type)
                        {
                            if (eo.eoLong == 0)
                            {
                                if (!abEndian)
                                {
                                    m_ExpressionError = ERROR_EXPRESSION_DIVIDEBYZERO;
                                    return 0.0f;
                                }
                                eo.eoDouble = 1.0f;
                            }
                            reo.Type = 0;
                            if (eOperator == EXP_DIVIDE)
                                reo.eoLong = leo.eoLong / eo.eoLong;
                            else
                                reo.eoLong = leo.eoLong % eo.eoLong;
                        }
                        else
                        {
                            if (eo.eoDouble == 0.0f)
                            {
                                if (!abEndian)
                                {
                                    m_ExpressionError = ERROR_EXPRESSION_DIVIDEBYZERO;
                                    return 0.0f;
                                }
                                eo.eoDouble = 1.0f;
                            }
                            reo.Type = 1;
                            if (eOperator == EXP_DIVIDE)
                                reo.eoDouble = leo.eoLong / eo.eoDouble;
                            else
                                reo.eoDouble = fmodf((float)leo.eoLong, eo.eoDouble);
                        }
                    }
                    else
                    {
                        if (!eo.Type)
                        {
                            if (eo.eoLong == 0)
                            {
                                if (!abEndian)
                                {
                                    m_ExpressionError = ERROR_EXPRESSION_DIVIDEBYZERO;
                                    return 0.0f;
                                }
                                eo.eoDouble = 1.0f;
                            }
                            reo.Type = 1;
                            if (eOperator == EXP_DIVIDE)
                                reo.eoDouble = leo.eoDouble / eo.eoLong;
                            else
                                reo.eoDouble = fmodf(leo.eoDouble, (float)eo.eoLong);
                        }
                        else
                        {
                            if (eo.eoDouble == 0.0f)
                            {
                                if (!abEndian)
                                {
                                    m_ExpressionError = ERROR_EXPRESSION_DIVIDEBYZERO;
                                    return 0.0f;
                                }
                                eo.eoDouble = 1.0f;
                            }
                            reo.Type = 1;
                            if (eOperator == EXP_DIVIDE)
                                reo.eoDouble = leo.eoDouble / eo.eoDouble;
                            else
                                reo.eoDouble = fmodf(leo.eoDouble, eo.eoDouble);
                        }
                    }
                    break;
                default:
                    reo.Type = 0;
                    reo.eoLong = 0;
                    break;
                }
                m_operandStack.Push(reo);
            }
        }
        else
        {
            if (TESScript::IsAnInteger(tokenBuffer))
            {
                reo.Type = 0;
                reo.eoLong = atol(tokenBuffer);
            }
            else if (TESScript::IsAFloat(tokenBuffer))
            {
                reo.Type = 1;
                reo.eoDouble = (float)atof(tokenBuffer);
            }
            else
            {
                reo.Type = 1;
                unsigned int uiOffset = 0;
                if (abEndian)
                {
                    Script::GetValue(reo.eoDouble, pCurrentData, uiOffset, apFunctionOwner, apContainer, script,
                                     scriptLocals, abEndian);
                }
                else if (!Script::GetValue(reo.eoDouble, tokenBuffer, uiOffset, apFunctionOwner, apContainer,
                                           script, scriptLocals, false))
                {
                    m_ExpressionError = ERROR_EXPRESSION_SYNTAX;
                    return 0.0f;
                }
            }
            m_operandStack.Push(reo);
        }
        if (!uiTokenOffset)
            break;
        pscriptData = pCurrentData + uiTokenOffset;
        uiTokenOffset = GetNextToken(&tokenInPostfix, tokenBuffer, eOperator, abEndian, &pscriptData);
    }

    if (!m_operandStack.IsEmpty())
    {
        reo = m_operandStack.Pop();
        if (m_operandStack.IsEmpty())
        {
            if (!reo.Type)
                return (float)reo.eoLong;
            return reo.eoDouble;
        }
    }
    m_ExpressionError = ERROR_EXPRESSION_SYNTAX;
    return 0.0f;
}
}   // namespace f4m_1404c5110
