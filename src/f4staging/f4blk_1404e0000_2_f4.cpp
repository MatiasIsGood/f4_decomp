// src/f4staging/f4blk_1404e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1404e29b0
namespace f4m_1404e29b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern __declspec(thread) uint8_t DAT_146a8c830;

struct ScopedMemoryContext_1404e29b0
{
    explicit ScopedMemoryContext_1404e29b0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1404e29b0() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

enum COMPILER_NAME { COMPILER_A = 0, COMPILER_B = 1 };
class ScriptCompiler;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    bool Run(TESObjectREFR* apThisObject, ScriptLocals* apLocals, TESObjectREFR* apEventObject, bool abAdd);
    bool CompilePartialScript(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
};

// src: PC_PDB_2019 0x1404e29b0
bool Script::CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
{
    ScopedMemoryContext_1404e29b0 scope(0x12);
    if (!CompilePartialScript(apCompiler, aeCompilerIndex, apOwnerObject))
        return false;
    if (aeCompilerIndex == COMPILER_B)
        DAT_146a8c830 = (uint8_t)aeCompilerIndex;
    Run(apOwnerObject, 0, 0, true);
    DAT_146a8c830 = 0;
    return true;
}
}   // namespace f4m_1404e29b0

// @f4 0x1404e2a60
namespace f4m_1404e2a60 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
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

class Script;
class TESObjectREFR;
enum COMPILER_NAME : int;
class ScriptCompiler {
public:
    bool CompilePartialScript(Script*, TESObjectREFR*, COMPILER_NAME, bool);
};

class Script : public TESForm {
public:
    bool CompilePartialScript(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* ref);

private:
    SCRIPT_HEADER header;
};

enum MEM_CONTEXT { kScriptContext = 18 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x1404e2a60
bool Script::CompilePartialScript(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* ref) {
    AutoMemContext context(kScriptContext, false, __FILE__, __LINE__);
    return compiler->CompilePartialScript(this, ref, name, false) && header.dataSize != 0;
}
}   // namespace f4m_1404e2a60
