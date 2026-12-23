// src/f4staging/f4blk_140550000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140556a50
namespace f4m_140556a50 {
struct HeapManager;

extern int DAT_1438cce00;
extern HeapManager DAT_1438cc980;

void FUN_141b0f450(HeapManager* heap, int* initState);
void FUN_141b0f2e0(HeapManager* heap, void* memory, int alignment);

// Returns a block to the engine's heap.
inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// The engine's small heap string: the text pointer and its 16-bit length and capacity.
class BSString {
public:
    char* data;
    uint16_t size;
    uint16_t capacity;

    BSString() : data(0), size(0), capacity(0) {}
    ~BSString()
    {
        if (data)
            HeapFree(data);
    }
};

int FormatBSString(BSString* text, const char* format, ...);

class TESObjectREFR;

class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual bool AddChange(uint32_t changeFlags);
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual TESObjectREFR* IsReference();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual const char* GetFormEditorID() const;

    bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESGlobal : public TESForm {
public:
    BSString formEditorID;
    float value;
};

struct TESFullName {
    void* vtable;
    const char* fullName;
};

class TESObjectCELL : public TESForm {
public:
    TESFullName fullName;
    BSSpinLock grassCreateLock;
    BSSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
};

class TESObjectREFR : public TESForm {
public:
    uint8_t field_20[0x98];
    TESObjectCELL* parentCell;
};

struct SCRIPT_HEADER {
    uint32_t variableCount;
    uint32_t refObjectCount;
    uint32_t dataSize;
    uint32_t lastID;
    bool isQuestScript;
    bool isMagicEffectScript;
    bool isCompiled;
};

class Script : public TESForm {
public:
    SCRIPT_HEADER header;
    char* text;
    char* data;
};

struct ScriptLocals;

struct SCRIPT_PARAMETER {
    const char* paramName;
    int32_t paramType;
    bool optional;
};

struct SCRIPT_REFERENCED_OBJECT {
    BSString editorID;
    TESForm* form;
    uint32_t variableID;
};

typedef bool ExecuteFunction_t(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& returnValue,
                               uint32_t& offset);

struct SCRIPT_FUNCTION {
    const char* functionName;
    const char* shortName;
    int32_t output;
    const char* helpString;
    bool referenceFunction;
    uint16_t paramCount;
    SCRIPT_PARAMETER* parameters;
    ExecuteFunction_t* executeFunction;
    void* compileFunction;
    void* conditionFunction;
    bool editorFilter;
    bool invalidatesCellList;
};

struct CExpression;
CExpression* FUN_1404c49f0(CExpression* expression);
void FUN_1404c4a20(CExpression* expression);

// The script expression evaluator: the error code, the expression text and the two evaluation stacks.
struct CExpression {
    CExpression() { FUN_1404c49f0(this); }
    ~CExpression() { FUN_1404c4a20(this); }

    int m_eExpressionError;
    char m_sExpression[0x200];
    char m_sExpressionBuffer[0x200];
    uint32_t m_kOperators[64];
    int m_iOperatorTop;
    uint64_t m_kOperands[32];
    int m_iOperandTop;
};

struct ScriptRunner {
    TESObjectREFR* m_currentContainer;
    void* m_currentObject;
    ScriptLocals* m_currentVars;
    void* m_currentInfo;
    void* field_20;
    int m_error;
    int m_expError;
    int m_ifNested;
    int m_ifFlags[10];
    bool m_bScriptErrorFound;
    bool m_bStopObjectScriptExecution;
};

enum SCRIPT_OUTPUT {
    SCRIPT_OUTPUT_FLOW_BEGIN = 16,
    SCRIPT_OUTPUT_FLOW_END = 17,
    SCRIPT_OUTPUT_FLOW_SET = 21,
    SCRIPT_OUTPUT_FLOW_IF = 22,
    SCRIPT_OUTPUT_FLOW_ELSE = 23,
    SCRIPT_OUTPUT_FLOW_ELSEIF = 24,
    SCRIPT_OUTPUT_FLOW_ENDIF = 25,
    SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION = 28,
    SCRIPT_OUTPUT_FLOW_SCRIPTNAME = 29,
    SCRIPT_OUTPUT_FLOW_RETURN = 30,
    SCRIPT_OUTPUT_FUNCTION_MESSAGE = 0x1059
};

enum {
    kScriptIfActiveFlag = 1,
    kScriptIfConditionPassedFlag = 2,
    kScriptErrorExpression = 6,
    kScriptBlockCount = 36,
    kCellStateAttached = 8
};

const uint32_t kChangeScriptVariables = 0x80000000;

extern SCRIPT_FUNCTION DAT_1436f5d90[];

bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* data, uint32_t* offset, TESObjectREFR* reference,
                   TESObjectREFR* container, Script* script, ScriptLocals* locals, ...);
SCRIPT_REFERENCED_OBJECT* FUN_1404e36a0(Script* script, int referenceID, ScriptLocals* locals);
float FUN_1404c5110(CExpression* expression, const char* data, TESObjectREFR* owner, TESObjectREFR* container,
                    Script* script, ScriptLocals* locals, int size, bool endian);
void FUN_1404e0f40(ScriptLocals* locals, int variableID, float value);
bool FUN_1404e4170(float& value, const char* data, uint32_t* offset, TESObjectREFR* owner, TESObjectREFR* container,
                   Script* script, ScriptLocals* locals, bool endian);
SCRIPT_FUNCTION* FUN_1404eb800(int opcode);

// Runs one compiled script line: a BEGIN block, SET, the IF/ELSEIF/ELSE/ENDIF flow, or a script function call.
bool FUN_140556a50(ScriptRunner* runner, Script* apScript, SCRIPT_OUTPUT aeExp, TESObjectREFR* apFunctionOwner,
                   int& aiLineSize, uint32_t auiDataOffset, uint32_t& aiSkipLines, uint32_t auiCurrentLine, bool abEndian,
                   bool abActionInit)
{
    uint32_t offset = auiDataOffset;
    const char* data = apScript->data;
    if (aeExp == SCRIPT_OUTPUT_FLOW_BEGIN) {
        int blockID = *reinterpret_cast<const short*>(data + offset);
        offset += 2;
        if (blockID < 0 || blockID >= kScriptBlockCount)
            return false;
        int skipSize = *reinterpret_cast<const int*>(data + offset);
        offset += 4;
        const SCRIPT_PARAMETER* blockParams = DAT_1436f5d90[blockID].parameters;
        ExecuteFunction_t* blockExecute = DAT_1436f5d90[blockID].executeFunction;
        if (abEndian) {
            if (blockParams && aiLineSize)
                FUN_1404e37d0(blockParams, data, &offset, apFunctionOwner, runner->m_currentContainer, apScript,
                              runner->m_currentVars);
        } else {
            if (DAT_1436f5d90[blockID].referenceFunction && !apFunctionOwner)
                return false;
            float result;
            if (!blockExecute || !blockExecute(blockParams, data, apFunctionOwner, runner->m_currentContainer, apScript,
                                               runner->m_currentVars, result, offset))
                return false;
            if (!result || abActionInit)
                aiLineSize += skipSize;
        }
    } else if (!abActionInit) {
        switch (aeExp) {
        case SCRIPT_OUTPUT_FLOW_BEGIN:
        case SCRIPT_OUTPUT_FLOW_END:
            break;
        case SCRIPT_OUTPUT_FLOW_SET: {
            char varType = data[offset];
            offset++;
            short variableID = 0;
            ScriptLocals* currentVars = runner->m_currentVars;
            SCRIPT_REFERENCED_OBJECT* referencedObject = 0;
            switch (varType) {
            case 'G':
            case 'r': {
                short referenceID = *reinterpret_cast<const short*>(data + offset);
                offset += 2;
                if (varType == 'r') {
                    varType = data[offset];
                    offset++;
                }
                referencedObject = FUN_1404e36a0(apScript, referenceID, runner->m_currentVars);
                if (!abEndian) {
                    if (varType != 'r' && referencedObject && referencedObject->form) {
                        if (!currentVars)
                            return false;
                    } else
                        return false;
                }
            } break;
            }
            switch (varType) {
            case 'G':
                break;
            default:
                variableID = *reinterpret_cast<const short*>(data + offset);
                offset += 2;
                break;
            }
            short expressionSize = *reinterpret_cast<const short*>(data + offset);
            offset += 2;
            CExpression expression;
            float value = FUN_1404c5110(&expression, data + offset, apFunctionOwner, runner->m_currentContainer,
                                        apScript, runner->m_currentVars, expressionSize, abEndian);
            offset += expressionSize;
            if (expression.m_eExpressionError) {
                apScript->header.dataSize = 0;
                return false;
            }
            if (!abEndian) {
                if (varType == 'G') {
                    if (referencedObject && referencedObject->form)
                        static_cast<TESGlobal*>(referencedObject->form)->value = value;
                    else {
                        return false;
                    }
                } else {
                    if (currentVars) {
                        switch (varType) {
                        case 'f':
                        case 'l':
                        case 's':
                            FUN_1404e0f40(currentVars, variableID, value);
                            break;
                        }
                        if ((referencedObject && referencedObject->form) || apFunctionOwner) {
                            TESObjectREFR* changedReference = 0;
                            if (referencedObject) {
                                if (referencedObject->form)
                                    changedReference = referencedObject->form->IsReference();
                            } else
                                changedReference = apFunctionOwner;
                            if (changedReference && !changedReference->IsTemporary()) {
                                TESObjectCELL* cell = changedReference->parentCell;
                                if (!cell || cell->cellState != kCellStateAttached)
                                    changedReference->AddChange(kChangeScriptVariables);
                            }
                        }
                    } else {
                        return false;
                    }
                }
            }
            break;
        }
        case SCRIPT_OUTPUT_FLOW_IF:
            if (runner->m_ifFlags[runner->m_ifNested])
                runner->m_ifNested++;
            runner->m_ifFlags[runner->m_ifNested] = kScriptIfActiveFlag;
        case SCRIPT_OUTPUT_FLOW_ELSEIF: {
            short skipCount = *reinterpret_cast<const short*>(data + offset);
            offset += 2;
            short conditionSize = *reinterpret_cast<const short*>(data + offset);
            offset += 2;
            CExpression condition;
            if (abEndian) {
                FUN_1404c5110(&condition, data + offset, apFunctionOwner, runner->m_currentContainer, apScript,
                              runner->m_currentVars, conditionSize, abEndian);
                runner->m_ifFlags[runner->m_ifNested] |= kScriptIfConditionPassedFlag;
            } else {
                if (!(runner->m_ifFlags[runner->m_ifNested] & kScriptIfConditionPassedFlag) &&
                    FUN_1404c5110(&condition, data + offset, apFunctionOwner, runner->m_currentContainer, apScript,
                                  runner->m_currentVars, conditionSize, abEndian))
                    runner->m_ifFlags[runner->m_ifNested] |= kScriptIfConditionPassedFlag;
                else
                    aiSkipLines += skipCount;
            }
            if (condition.m_eExpressionError) {
                runner->m_error = kScriptErrorExpression;
                apScript->header.dataSize = 0;
                runner->m_expError = condition.m_eExpressionError;
                return false;
            }
            offset += conditionSize;
            break;
        }
        case SCRIPT_OUTPUT_FLOW_ELSE: {
            short skipCount = *reinterpret_cast<const short*>(data + offset);
            offset += 2;
            if (!(runner->m_ifFlags[runner->m_ifNested] & kScriptIfConditionPassedFlag))
                runner->m_ifFlags[runner->m_ifNested] |= kScriptIfConditionPassedFlag;
            else if (!abEndian)
                aiSkipLines += skipCount;
            break;
        }
        case SCRIPT_OUTPUT_FLOW_ENDIF:
            runner->m_ifFlags[runner->m_ifNested] = 0;
            if (runner->m_ifNested)
                runner->m_ifNested--;
            break;
        case SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION:
        case SCRIPT_OUTPUT_FLOW_SCRIPTNAME:
            break;
        case SCRIPT_OUTPUT_FLOW_RETURN:
            if (abEndian)
                break;
        default: {
            const SCRIPT_FUNCTION* function = FUN_1404eb800(aeExp);
            if (!function) {
                BSString message;
                FormatBSString(&message, "Unable to find function definition for command %d in script '%s'.", aeExp,
                               apScript->GetFormEditorID());
                return false;
            }
            const SCRIPT_PARAMETER* blockParams = function->parameters;
            if (function->referenceFunction && !apFunctionOwner && !abEndian) {
                BSString message;
                FormatBSString(&message, "Script '%s', line %u: Function '%s' requires a reference.",
                               apScript->GetFormEditorID(), auiCurrentLine, function->functionName);
                return false;
            }
            if (abEndian) {
                if (blockParams && aiLineSize) {
                    FUN_1404e37d0(blockParams, data, &offset, apFunctionOwner, runner->m_currentContainer, apScript,
                                  runner->m_currentVars);
                    if (aeExp == SCRIPT_OUTPUT_FUNCTION_MESSAGE) {
                        short valueCount = *reinterpret_cast<const short*>(data + offset);
                        offset += 2;
                        for (short valueIndex = 0; valueIndex < valueCount; valueIndex++) {
                            float expressionValue;
                            FUN_1404e4170(expressionValue, data, &offset, apFunctionOwner, runner->m_currentContainer,
                                          apScript, runner->m_currentVars, true);
                        }
                    }
                }
            } else {
                ExecuteFunction_t* blockExecute = function->executeFunction;
                if (function->invalidatesCellList)
                    runner->m_bStopObjectScriptExecution = true;
                float result;
                if (!blockExecute || !blockExecute(blockParams, data, apFunctionOwner, runner->m_currentContainer,
                                                   apScript, runner->m_currentVars, result, offset))
                    return false;
            }
        }
        }
    }
    return true;
}
}   // namespace f4m_140556a50
