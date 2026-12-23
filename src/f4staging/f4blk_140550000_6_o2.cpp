// src/f4staging/f4blk_140550000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"

// @f4 0x140556000
namespace f4m_140556000 {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* egptr() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kConstant = 2,  // the buffer may not be written
        kNoread = 4     // the buffer may not be read
    };

    virtual int underflow();

    char* _Seekhigh;
    int _Mystate;
};

// src: PC_PDB_2019 0x140556000 (std::basic_stringbuf<char>::underflow)
int ConsoleStringBuf::underflow()
{
    const int eof = -1;
    if (gptr() == nullptr) {
        return eof;
    } else if (gptr() < egptr()) {
        return static_cast<unsigned char>(*gptr());
    } else if ((_Mystate & kNoread) || pptr() == nullptr || (pptr() <= gptr() && _Seekhigh <= gptr())) {
        return eof;
    } else {
        if (_Seekhigh < pptr()) {
            _Seekhigh = pptr();
        }
        setg(eback(), gptr(), _Seekhigh);
        return static_cast<unsigned char>(*gptr());
    }
}
}   // namespace f4m_140556000

// @f4 0x140556530
namespace f4m_140556530 {
class TESGlobal;
class TESObject;

// src: PC_PDB_2019 callee signature and reasoned layout of a script reference.
struct SCRIPT_REFERENCED_OBJECT
{
    char editorID[16];
    TESForm* form;
    unsigned int variableIndex;
};

// src: Reasoned name for the script header and its bytecode length.
struct SCRIPT_HEADER
{
    unsigned int variableCount;
    unsigned int referenceCount;
    unsigned int dataLength;
    unsigned int lastID;
    bool isQuestScript;
    bool isMagicEffectScript;
    bool isCompiled;
};

// src: PC_PDB_2019 base and callee signature. The bytecode fields follow the script header.
class Script : public TESForm
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int index, ScriptLocals* locals);

    SCRIPT_HEADER header;
    char* text;
    const char* data;
};

// src: PDB 1.10.155 expression parser types and working buffers.
enum EXPRESSION_ERROR : int;
enum EXPRESSION_OPERATORS : int;

struct ExpressionOperand
{
    char Type;
    union
    {
        int eoLong;
        float eoDouble;
    } uValue;
};

template <class T, int Capacity>
struct Stack
{
    T items[Capacity];
    int top;
};

class CExpression;
void FUN_1404c4a20(CExpression* expression);

class CExpression
{
public:
    CExpression();

private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};

// src: PC_PDB_2019 callee signature. The opcodes identify begin blocks and explicit references.
enum SCRIPT_OUTPUT
{
    kBeginBlock = 0x10,
    kReference = 0x1c
};

// src: Reasoned names for the command descriptor and its block execution callback.
struct SCRIPT_FUNCTION
{
    typedef bool (*Execute)(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                            Script*, ScriptLocals*, float&, unsigned int&);

    const char* name;
    const char* shortName;
    unsigned int opcode;
    const char* helpText;
    bool needsParent;
    unsigned short parameterCount;
    const SCRIPT_PARAMETER* parameters;
    Execute execute;
    void (*parse)();
    void (*evaluate)();
    unsigned int flags;
};

extern SCRIPT_FUNCTION DAT_1436f5d90[];
extern const char DAT_142ca2860[];
extern const char DAT_142ca28b0[];

// src: PC_PDB_2019 GetFunctionDef declaration.
class ScriptCompiler
{
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT opcode);
};

enum SCRIPT_ERROR : int;

// src: PC_PDB_2019 ScriptRunner layout.
class ScriptRunner
{
public:
    bool InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars);

protected:
    void ScriptError(Script* script, const char* format, ...);

private:
    TESObjectREFR* m_currentContainer;
    TESObject* m_currentObject;
    ScriptLocals* m_currentVars;
    TESGlobal* m_global;
    Script* m_scriptRunning;
    SCRIPT_ERROR m_error;
    EXPRESSION_ERROR m_expError;
    int m_ifNested;
    int m_ifFlags[10];
    bool m_bScriptErrorFound;
    bool m_bStopObjectScriptExecution;
};

// src: PC_PDB_2019 0x140556530
bool ScriptRunner::InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars)
{
    if (!apScript)
        return false;

    // src: Reasoned name for the form flag that gates execution of compiled scripts.
    const unsigned char initializedFlag = static_cast<unsigned char>(apScript->iFormFlags >> 3);
    if (!(initializedFlag & 1) || m_scriptRunning)
        return false;

    m_scriptRunning = apScript;
    CExpression ce;

    // src: Reasoned names for the bytecode cursor, line metadata and command context.
    unsigned int offset = 0;
    if (apOwnerObject)
        m_currentObject = reinterpret_cast<TESObject*>(apOwnerObject->data.pObjectReference);
    else
        m_currentObject = nullptr;
    m_currentVars = apOwnerVars;
    TESObjectREFR* target = nullptr;
    int linesToSkip = 0;

    while (offset < apScript->header.dataLength)
    {
        m_global = nullptr;
        const char* data = apScript->data;
        const bool skipping = linesToSkip != 0;
        SCRIPT_OUTPUT opcode = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(data + offset));
        offset += sizeof(short);

        if (opcode == kReference)
        {
            const int referenceIndex = *reinterpret_cast<const short*>(data + offset);
            bool localReference = false;
            offset += sizeof(short);
            if (!skipping)
            {
                SCRIPT_REFERENCED_OBJECT* reference = apScript->GetReferencedObject(referenceIndex, m_currentVars);
                if (reference)
                {
                    localReference = reference->variableIndex > 0;
                    TESForm* form = reference->form;
                    if (form)
                        target = dynamic_cast<TESObjectREFR*>(form);
                }
            }

            data = apScript->data;
            opcode = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(data + offset));
            offset += sizeof(short);
            if (!skipping && !target && !localReference)
            {
                SCRIPT_FUNCTION* function = ScriptCompiler::GetFunctionDef(opcode);
                if (function)
                    ScriptError(apScript, DAT_142ca2860, function->name, apScript->GetFormEditorID());
                else
                    ScriptError(apScript, DAT_142ca28b0, apScript->GetFormEditorID());
                apScript->header.dataLength = 0;
                break;
            }
        }
        else
        {
            target = nullptr;
        }

        int lineLength = *reinterpret_cast<const short*>(data + offset);
        offset += sizeof(short);
        if (linesToSkip)
        {
            --linesToSkip;
        }
        else
        {
            unsigned int argumentOffset = offset;
            TESObjectREFR* executionTarget = target;
            if (!executionTarget)
                executionTarget = apOwnerObject;
            target = executionTarget;

            if (opcode == kBeginBlock)
            {
                const int block = *reinterpret_cast<const short*>(data + argumentOffset);
                argumentOffset += sizeof(short);
                if (static_cast<unsigned int>(block) > 35)
                    break;

                const int bodyLength = *reinterpret_cast<const int*>(data + argumentOffset);
                argumentOffset += sizeof(int);
                SCRIPT_FUNCTION::Execute execute = DAT_1436f5d90[block].execute;
                if (DAT_1436f5d90[block].needsParent && !target)
                    break;
                if (!execute)
                    break;

                float result;
                if (execute(DAT_1436f5d90[block].parameters, data, executionTarget, m_currentContainer, apScript,
                            m_currentVars, result, argumentOffset))
                {
                    lineLength += bodyLength;
                    for (int i = 0; i < 0; ++i) {} // Q14: never-run loop, kept for the alignment of the next block
                }
                else
                    break;
            }
        }
        offset += lineLength;
    }

    m_scriptRunning = nullptr;
    FUN_1404c4a20(&ce);
    return true;
}
}   // namespace f4m_140556530
