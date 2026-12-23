// src/f4staging/f4blk_141a20000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a21760
namespace f4m_141a21760 {
namespace hkbInternal {
struct lua_State;

namespace hks {
class CompilerStateInterface;
class InternString;

class CompilerTokens {};
class BinOperatorEnum {};
class UnOperatorEnum {};

// src: PC_PDB_2019 0x141a2bfe0
class CompilerToken
{
public:
    int m_id;
    InternString* m_string;
};

// The lexer's members before the current token are not in the facts; they are named by their offsets.
class CompilerLexer
{
public:
    void readToken();
    const CompilerToken& FUN_141a1ecf0() const;

    void* m_pUnknown00;   // 0x00
    void* m_pUnknown08;   // 0x08
    void* m_pUnknown10;   // 0x10
    void* m_pUnknown18;   // 0x18
    void* m_pUnknown20;   // 0x20
    void* m_pUnknown28;   // 0x28
    void* m_pUnknown30;   // 0x30
    void* m_pUnknown38;   // 0x38
    void* m_pUnknown40;   // 0x40
    void* m_pUnknown48;   // 0x48
    void* m_pUnknown50;   // 0x50
    void* m_pUnknown58;   // 0x58
    CompilerToken m_currentToken;   // 0x60
};

// src: reasoned name (unnamed member of the same unit, hkbScriptInternal.cpp, kept out of line under /Ob1: the
// lexer's current token; its kept copy 0x141a1ecf0 is lea rax,[rcx+0x60] / ret).
// Q14: defined here (not only declared) because the game's unit saw this body: the compiler then knows the call
// writes no memory and keeps m_lexer in a register across it at the switch, as the game does.
// @f4-second-body 0x141a1ecf0
const CompilerToken& CompilerLexer::FUN_141a1ecf0() const
{
    return m_currentToken;
}

// src: PC_PDB_2019 (vftable ??_7CompilerParseAcceptor; slot names and signatures from its override in Preprocessor,
// ??_7Preprocessor 0x142df7738)
class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();   // slot 0
    virtual void onParseStart() = 0;   // slot 1 (+0x8)
    virtual void onParseEnd() = 0;   // slot 2 (+0x10)
    virtual void onEnterBlock(int) = 0;   // slot 3 (+0x18)
    virtual void onLeaveBlock() = 0;   // slot 4 (+0x20)
    virtual void onIfBranch() = 0;   // slot 5 (+0x28)
    virtual void onIfThenStart() = 0;   // slot 6 (+0x30)
    virtual void onIfThenEnd() = 0;   // slot 7 (+0x38)
    virtual void onIfStart() = 0;   // slot 8 (+0x40)
    virtual void onElseifStart() = 0;   // slot 9 (+0x48)
    virtual void onElseStart() = 0;   // slot 10 (+0x50)
    virtual void onElseEnd() = 0;   // slot 11 (+0x58)
    virtual void onIfEnd() = 0;   // slot 12 (+0x60)
    virtual void onWhileStart() = 0;   // slot 13 (+0x68)
    virtual void onWhileEnd() = 0;   // slot 14 (+0x70)
    virtual void onWhileConditionStart() = 0;   // slot 15 (+0x78)
    virtual void onWhileConditionEnd() = 0;   // slot 16 (+0x80)
    virtual void onWhileBodyStart() = 0;   // slot 17 (+0x88)
    virtual void onWhileBodyEnd() = 0;   // slot 18 (+0x90)
    virtual void onForStart() = 0;   // slot 19 (+0x98)
    virtual void onForEnd() = 0;   // slot 20 (+0xa0)
    virtual void onForBody() = 0;   // slot 21 (+0xa8)
    virtual void onForBodyStart() = 0;   // slot 22 (+0xb0)
    virtual void onForBodyEnd() = 0;   // slot 23 (+0xb8)
    virtual void onForNumericStart(unsigned int) = 0;   // slot 24 (+0xc0)
    virtual void onForNumericEnd() = 0;   // slot 25 (+0xc8)
    virtual void onForNumericIterator(InternString*) = 0;   // slot 26 (+0xd0)
    virtual void onForNumericInitValueStart() = 0;   // slot 27 (+0xd8)
    virtual void onForNumericInitValueEnd() = 0;   // slot 28 (+0xe0)
    virtual void onForNumericLimitValueStart() = 0;   // slot 29 (+0xe8)
    virtual void onForNumericLimitValueEnd() = 0;   // slot 30 (+0xf0)
    virtual void onForNumericStepValueStart() = 0;   // slot 31 (+0xf8)
    virtual void onForNumericStepValueEnd() = 0;   // slot 32 (+0x100)
    virtual void onForNumericDefaultStep() = 0;   // slot 33 (+0x108)
    virtual void onForListStart() = 0;   // slot 34 (+0x110)
    virtual void onForListEnd() = 0;   // slot 35 (+0x118)
    virtual void onForListIteratorsStart() = 0;   // slot 36 (+0x120)
    virtual void onForListIteratorsEnd() = 0;   // slot 37 (+0x128)
    virtual void onForListIterator(InternString*) = 0;   // slot 38 (+0x130)
    virtual void onForListIterSourceStart() = 0;   // slot 39 (+0x138)
    virtual void onForListIterSourceEnd(unsigned int) = 0;   // slot 40 (+0x140)
    virtual void onRepeatStart() = 0;   // slot 41 (+0x148)
    virtual void onRepeatEnd() = 0;   // slot 42 (+0x150)
    virtual void onRepeatBodyStart() = 0;   // slot 43 (+0x158)
    virtual void onRepeatBodyEnd() = 0;   // slot 44 (+0x160)
    virtual void onRepeatConditionalStart() = 0;   // slot 45 (+0x168)
    virtual void onRepeatConditionalEnd() = 0;   // slot 46 (+0x170)
    virtual void onFunctionStart() = 0;   // slot 47 (+0x178)
    virtual void onFunctionEnd(unsigned int) = 0;   // slot 48 (+0x180)
    virtual void onFunctionFirstName(InternString*) = 0;   // slot 49 (+0x188)
    virtual void onFunctionNameField(InternString*) = 0;   // slot 50 (+0x190)
    virtual void onFunctionNeedsSelf(InternString*) = 0;   // slot 51 (+0x198)
    virtual void onFunctionArglistStart() = 0;   // slot 52 (+0x1a0)
    virtual void onFunctionArglistEnd() = 0;   // slot 53 (+0x1a8)
    virtual void onFunctionParam(InternString*) = 0;   // slot 54 (+0x1b0)
    virtual void onFunctionParamVararg() = 0;   // slot 55 (+0x1b8)
    virtual void onFunctionArglistEmpty() = 0;   // slot 56 (+0x1c0)
    virtual void onFunctionBodyStart() = 0;   // slot 57 (+0x1c8)
    virtual void onFunctionBodyEnd() = 0;   // slot 58 (+0x1d0)
    virtual void onFunctionCall() = 0;   // slot 59 (+0x1d8)
    virtual void onLocalFunctionStart() = 0;   // slot 60 (+0x1e0)
    virtual void onLocalFunctionName(InternString*) = 0;   // slot 61 (+0x1e8)
    virtual void onLocalFunctionEnd() = 0;   // slot 62 (+0x1f0)
    virtual void onLocalDefStart() = 0;   // slot 63 (+0x1f8)
    virtual void onLocalDefEnd() = 0;   // slot 64 (+0x200)
    virtual void onLocalDefined(InternString*) = 0;   // slot 65 (+0x208)
    virtual void onLocalDefAssignmentStart() = 0;   // slot 66 (+0x210)
    virtual void onLocalDefAssignmentEnd(unsigned int) = 0;   // slot 67 (+0x218)
    virtual void onLocalDefNoAssignment() = 0;   // slot 68 (+0x220)
    virtual void onReturnEmpty() = 0;   // slot 69 (+0x228)
    virtual void onReturnListStart() = 0;   // slot 70 (+0x230)
    virtual void onReturnListEnd(unsigned int) = 0;   // slot 71 (+0x238)
    virtual void onBreak() = 0;   // slot 72 (+0x240)
    virtual void onPrefixSubExpressionStart() = 0;   // slot 73 (+0x248)
    virtual void onPrefixSubExpressionEnd() = 0;   // slot 74 (+0x250)
    virtual void onPrefixIdent(InternString*) = 0;   // slot 75 (+0x258)
    virtual void onFieldSeparator() = 0;   // slot 76 (+0x260)
    virtual void onField(InternString*) = 0;   // slot 77 (+0x268)
    virtual void onIndexStart() = 0;   // slot 78 (+0x270)
    virtual void onIndexEnd() = 0;   // slot 79 (+0x278)
    virtual void onFunctionArgumentsStart() = 0;   // slot 80 (+0x280)
    virtual void onFunctionArgumentsEnd(unsigned int) = 0;   // slot 81 (+0x288)
    virtual void onFunctionArgumentsEmpty() = 0;   // slot 82 (+0x290)
    virtual void onFunctionArgumentsTable() = 0;   // slot 83 (+0x298)
    virtual void onFunctionArgumentsLiteral(InternString*) = 0;   // slot 84 (+0x2a0)
    virtual void onFunctionArgumentsListStart() = 0;   // slot 85 (+0x2a8)
    virtual void onFunctionArgumentsListEnd() = 0;   // slot 86 (+0x2b0)
    virtual void onFunctionBodystatStart(int, unsigned int) = 0;   // slot 87 (+0x2b8)
    virtual void onFunctionBodystatEnd() = 0;   // slot 88 (+0x2c0)
    virtual void onFunctionNameParsed() = 0;   // slot 89 (+0x2c8)
    virtual void onConstructorStart() = 0;   // slot 90 (+0x2d0)
    virtual void onConstructorEnd() = 0;   // slot 91 (+0x2d8)
    virtual void onConstructorNextField() = 0;   // slot 92 (+0x2e0)
    virtual void onConstructorListFieldStart() = 0;   // slot 93 (+0x2e8)
    virtual void onConstructorListFieldEnd() = 0;   // slot 94 (+0x2f0)
    virtual void onRecordFieldStart() = 0;   // slot 95 (+0x2f8)
    virtual void onRecordFieldEnd() = 0;   // slot 96 (+0x300)
    virtual void onRecordFieldIdent(InternString*) = 0;   // slot 97 (+0x308)
    virtual void onRecordFieldAssignment() = 0;   // slot 98 (+0x310)
    virtual void onExpressionStart() = 0;   // slot 99 (+0x318)
    virtual void onExpressionEnd() = 0;   // slot 100 (+0x320)
    virtual void onExpressionNumber(float) = 0;   // slot 101 (+0x328)
    virtual void onExpressionString(InternString*) = 0;   // slot 102 (+0x330)
    virtual void onExpressionIntLiteral(unsigned __int64, int) = 0;   // slot 103 (+0x338)
    virtual void onExpressionNil() = 0;   // slot 104 (+0x340)
    virtual void onExpressionTrue() = 0;   // slot 105 (+0x348)
    virtual void onExpressionFalse() = 0;   // slot 106 (+0x350)
    virtual void onExpressionDots() = 0;   // slot 107 (+0x358)
    virtual void onExpressionListNext() = 0;   // slot 108 (+0x360)
    virtual void onSingleExpressionStart() = 0;   // slot 109 (+0x368)
    virtual void onSingleExpressionEnd() = 0;   // slot 110 (+0x370)
    virtual void onSubexpressionStart() = 0;   // slot 111 (+0x378)
    virtual void onUnaryOperatorStart(unsigned int) = 0;   // slot 112 (+0x380)
    virtual void onUnaryOperatorEnd(unsigned int) = 0;   // slot 113 (+0x388)
    virtual void onInfixOperatorStart(unsigned int) = 0;   // slot 114 (+0x390)
    virtual void onInfixOperatorEnd(unsigned int) = 0;   // slot 115 (+0x398)
    virtual void onSubexpressionEnd() = 0;   // slot 116 (+0x3a0)
    virtual void onExpressionIndexStart() = 0;   // slot 117 (+0x3a8)
    virtual void onExpressionIndexEnd() = 0;   // slot 118 (+0x3b0)
    virtual void onPrimaryExpressionStart() = 0;   // slot 119 (+0x3b8)
    virtual void onPrimaryExpressionEnd() = 0;   // slot 120 (+0x3c0)
    virtual void onSelfCall(InternString*) = 0;   // slot 121 (+0x3c8)
    virtual void onAssignmentStart(unsigned int) = 0;   // slot 122 (+0x3d0)
    virtual void onAssignmentEnd(unsigned int) = 0;   // slot 123 (+0x3d8)
    virtual void onAssignmentNextStart() = 0;   // slot 124 (+0x3e0)
};

// src: PC_PDB_2019 (layout, 0x38 bytes)
class Parser : CompilerTokens, BinOperatorEnum, UnOperatorEnum
{
protected:
    void parsePrimaryExpression(int& isExpressionCall);
    void parsePrefixExpression();
    void parseField();
    void parseIndex();
    void parseFunctionArguments();
    void checkCurrentToken(int expected);

    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
}
}


namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a21760
void Parser::parsePrimaryExpression(int& isExpressionCall)
{
    m_acceptor->onPrimaryExpressionStart();
    parsePrefixExpression();

    for (;;)
    {
        switch (m_lexer->FUN_141a1ecf0().m_id)
        {
        case ':':
        {
            m_lexer->readToken();
            checkCurrentToken(0x400022);
            InternString* name = m_lexer->FUN_141a1ecf0().m_string;
            m_lexer->readToken();
            m_acceptor->onSelfCall(name);
            parseFunctionArguments();
            isExpressionCall = 1;
            break;
        }
        case '.':
            parseField();
            isExpressionCall = 0;
            break;
        case '[':
            m_acceptor->onExpressionIndexStart();
            parseIndex();
            m_acceptor->onExpressionIndexEnd();
            isExpressionCall = 0;
            break;
        case '(':
        case '{':
        case 0x400023:
            m_acceptor->onFunctionCall();
            parseFunctionArguments();
            isExpressionCall = 1;
            break;
        default:
            return m_acceptor->onPrimaryExpressionEnd();
        }
    }
}

}
}
}   // namespace f4m_141a21760
