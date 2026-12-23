// src/f4staging/f4blk_140520000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x14052c020
namespace f4m_14052c020 {
extern "C" void* FUN_141ac9a70();
extern "C" void* FUN_141ac9a80();
extern "C" void FUN_141262e90(void* a, const char* b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_1458e0ae0;
extern "C" char DAT_142c4bb83;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Str_14052c020 {
    void* data;
    uint32_t size;
};

extern "C" bool FUN_14052c020()
{
    Str_14052c020 str;
    str.data = nullptr;
    str.size = 0;
    FUN_141ac9a70();
    void* rax = FUN_141ac9a80();
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, Str_14052c020*)>(vtbl[0xc])(rax, &str);
    void* p = str.data;
    void* rcx = DAT_1458e0ae0;
    const char* rdx = &DAT_142c4bb83;
    if (p != nullptr) {
        rdx = static_cast<const char*>(p);
    }
    FUN_141262e90(rcx, rdx);
    void* rbx = str.data;
    if (rbx != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
    }
    return true;
}
}   // namespace f4m_14052c020

// @f4 0x14052c0b0
namespace f4m_14052c0b0 {
// src: PC_PDB_2019 TESForm (the members this function uses)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 TESProduceForm, f4decomp_symbols.json
class TESProduceForm {
public:
    static bool SetHarvested(TESObjectREFR* apRef, bool abHarvested);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetHarvestedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14052c0b0
bool Script::SetHarvestedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iargument = 0;
    bool bResult = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iargument)) {
        bResult = TESProduceForm::SetHarvested(apRefObject, iargument != 0);
        if (!bResult) {
            ConsoleLog::GetSingleton()->PrintLine("SetHarvested: %s (%08X) is not a Produce form", apRefObject->Unk1d0(), apRefObject->GetFormID());
        }
    }
    return bResult;
}
}   // namespace f4m_14052c0b0

// @f4 0x14052c190
namespace f4m_14052c190 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog singleton
class BGSScene {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39();
    virtual const char* GetFormEditorID() const;   // 1d0
    enum { kPaused = 4 };
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t uiFlags;   // 28
};
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool PauseSceneFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14052c190
bool Script::PauseSceneFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset) {
    BGSScene* pscene = 0;
    int iflag = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pscene, &iflag)) {
        if (pscene) {
            if (iflag)
                pscene->uiFlags |= BGSScene::kPaused;
            else
                pscene->uiFlags &= ~BGSScene::kPaused;
            ConsoleLog* pLog = DAT_1458e0ae0;
            pLog->PrintLine("Scene '%s' is now %s.", pscene->GetFormEditorID(), iflag ? "paused" : "unpaused");
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14052c190

// @f4 0x14052c580
namespace f4m_14052c580 {
// Always true (a trivial override).
bool FUN_14052c580()
{
    return true;
}
}   // namespace f4m_14052c580

// @f4 0x14052c590
namespace f4m_14052c590 {
// Always true (a trivial override).
bool FUN_14052c590()
{
    return true;
}
}   // namespace f4m_14052c590

// @f4 0x14052c5a0
namespace f4m_14052c5a0 {
// Always true (a trivial override).
bool FUN_14052c5a0()
{
    return true;
}
}   // namespace f4m_14052c5a0

// @f4 0x14052c5b0
namespace f4m_14052c5b0 {
// Script::ForceKillSound — stop one sound or all sounds after parsing script parameters. // src: PDB 1.10.155
bool FUN_1404e37d0(void* apParameters, void* apCompiledParams, void* auiOffset, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* auSoundID);
void* FUN_141ac9a70();
void FUN_141aca9c0(void* apInstance, bool abImmediate, unsigned int auiWaitMs);
void FUN_141acc560(void* apInstance, unsigned int auiSoundID, bool abForce);

bool ForceKillSound(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    unsigned int soundID[4];
    soundID[0] = 0;

    if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, soundID))
        return false;

    if (soundID[0] == 0)
    {
        void* manager = FUN_141ac9a70();
        FUN_141aca9c0(manager, false, 1000u);
        return true;
    }
    void* manager = FUN_141ac9a70();
    FUN_141acc560(manager, soundID[0], true);
    return true;
}
}   // namespace f4m_14052c5b0

// @f4 0x14052c650
namespace f4m_14052c650 {
struct TESObjectREFR;
struct TESObjectCELL;
struct GridCellArray;
struct TES;
struct DisableContext;

struct TESObjectCELL
{
    uint8_t pad0[0x44];
    uint8_t flags;
};

struct GridCellArray
{
    uint8_t pad0[0x10];
    uint32_t count;
};

struct TES
{
    uint8_t pad0[0x18];
    GridCellArray* grid;
    uint8_t pad20[0x38];
    TESObjectCELL* currentCell;
};

struct DisableContext
{
    TESObjectREFR** ref;
    float* distance;
    ~DisableContext() throw() {}
};

extern void* DAT_145aa4288;
bool FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, void*);
int FUN_140540230(void*, void*);
void** FUN_1401d2d00(void*, uint32_t, uint32_t);
void* FUN_1400f5350(void*);

bool FUN_14052c650(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    float fdistance = 1024.0f;
    if (apRefObject && FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fdistance))
    {
        DisableContext ctx;
        TES* tes = (TES*)DAT_145aa4288;
        TESObjectCELL* currentCell = tes->currentCell;
        ctx.ref = (&apRefObject);
        (&ctx.distance)[0] = &fdistance;
        if (currentCell != 0)
        {
            FUN_140540230(currentCell, &ctx);
            return (true);
        }
        GridCellArray* grid = tes->grid;
        int keep = 1;
        for (uint32_t y = 0; y < grid->count; ++y)
        {
            if (keep != 1)
                break;
            for (uint32_t x = 0; x < grid->count; ++x)
            {
                if (keep != 1)
                    break;
                TESObjectCELL* cell = *(TESObjectCELL**)FUN_1401d2d00(grid, y, x);
                if (cell != 0 && cell->flags == 8)
                    keep = FUN_140540230(cell, &ctx);
            }
        }
        if (keep == 1)
        {
            TESObjectCELL* skyCell = (TESObjectCELL*)FUN_1400f5350(tes);
            if (skyCell != 0 && skyCell->flags == 8)
                FUN_140540230(skyCell, &ctx);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14052c650

// @f4 0x14052c7d0
namespace f4m_14052c7d0 {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

// ParseParameters: src: PDB 1.10.155
char __fastcall FUN_1404e37d0(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    unsigned int* auiOffset,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    char* assertText,
    int* ialsoCrash);

// FUN_142936d38 (memset)
void* __fastcall FUN_142936d38(void* dest, int c, size_t count);

// Script::FireAssertFunction // src: PDB 1.10.155
char __fastcall FUN_14052c7d0(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float* afReturnValue,
    unsigned int* auiOffset)
{
    int ialsoCrash[1]; // [rsp+50h] [rbp-218h]
    char assertText[512]; // [rsp+60h] [rbp-208h]

    assertText[0] = 0;
    FUN_142936d38(&assertText[1], 0, 0x1FF);
    ialsoCrash[0] = 0;
    if (FUN_1404e37d0(
            apParameters,
            apCompiledParams,
            auiOffset,
            apRefObject,
            apContainer,
            apScript,
            apScriptLocals,
            assertText,
            ialsoCrash)) {
        if (ialsoCrash[0] != 0) {
            int* pCrash = 0;
            *pCrash = 0;
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_14052c7d0

// @f4 0x14052c8a0
namespace f4m_14052c8a0 {
struct Console;
struct PersistenceManager;
struct ScriptParameter;
struct ExtraDataList;
struct ObjectReference;
struct Cell;
struct BaseObject;
struct LoadedReferenceData;
struct InventoryList;

struct EventSinkArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

struct ActorValueEvents
{
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    uint64_t lock;
    bool notifying;
};

struct __declspec(align(16)) AlignedPoint
{
    float x;
    float y;
    float z;
};

struct ReferencePlacement
{
    AlignedPoint rotation;
    AlignedPoint position;
    BaseObject* baseObject;
};

struct ObjectReference
{
    typedef void (*VirtualFunction)();
    typedef const char* (*GetEditorIdFunction)(const ObjectReference*);
    enum { kGetEditorId = 0x3a };

    VirtualFunction* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    void* handleVtable;
    uint32_t handleRefCount;
    void* graphInactiveSinkVtable;
    void* graphEventSinkVtable;
    void* inventorySinkVtable;
    void* animationGraphVtable;
    void* keywordVtable;
    void* actorValueOwnerVtable;
    ActorValueEvents actorValueEvents;
    Cell* parentCell;
    ReferencePlacement placement;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraData;

    const char* GetEditorId() const
    {
        return reinterpret_cast<GetEditorIdFunction>(formVtable[kGetEditorId])(this);
    }
};

extern Console* DAT_1458e0ae0;
extern PersistenceManager* DAT_1458d0888;

bool FUN_140098e80(ExtraDataList* extraData, ObjectReference* reference);
void FUN_14018bf80(PersistenceManager* manager, ObjectReference* reference, ObjectReference* owner);
void FUN_14018c160(PersistenceManager* manager, ObjectReference* reference, ObjectReference* owner, bool forced);
void FUN_141262e90(Console* console, const char* format, ...);

inline void PrintPersistenceChange(ObjectReference* reference, const char* format)
{
    uint32_t formId = reference->formId;
    Console* console = DAT_1458e0ae0;
    FUN_141262e90(console, format, reference->GetEditorId(), formId);
}

bool FUN_14052c8a0(const ScriptParameter* parameters, const uint8_t* bytecode, ObjectReference* reference)
{
    if (reference)
    {
        if (FUN_140098e80(reference->extraData, reference))
        {
            FUN_14018c160(DAT_1458d0888, reference, reference, false);
            PrintPersistenceChange(reference, "%s(%08X) is no longer forced to be persistent");
        }
        else
        {
            FUN_14018bf80(DAT_1458d0888, reference, reference);
            PrintPersistenceChange(reference, "%s(%08X) is now forced to be persistent");
        }
    }
    return false;
}
}   // namespace f4m_14052c8a0

// @f4 0x14052c950
namespace f4m_14052c950 {
// Always false (a trivial override).
bool FUN_14052c950()
{
    return false;
}
}   // namespace f4m_14052c950

// @f4 0x14052c960
namespace f4m_14052c960 {
// Always true (a trivial override).
bool FUN_14052c960()
{
    return true;
}
}   // namespace f4m_14052c960

// @f4 0x14052c970
namespace f4m_14052c970 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

class BGSSoundCategorySnapshot : public TESForm {
};

void FUN_140c8dbc0(BGSSoundCategorySnapshot* snapshot, float seconds);  // pushes a sound category snapshot
void FUN_140c8dcc0(BGSSoundCategorySnapshot* snapshot);                 // removes a sound category snapshot

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PushSoundCategorySnapshot" (short name "PSCS", help "Push the given Sound Category Snapshot to the
// stack."), opcode 0x2ba; this is the command's execute function, named the way the modding community names command
// handlers (Cmd_<command>_Execute).
// Pushes the given sound category snapshot over the given time (default 1 second); any other form is reported on the
// console and refused.
bool Cmd_PushSoundCategorySnapshot_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 1.0f;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds)) {
        if (form && form->cFormType == 0x98) {
            FUN_140c8dbc0(static_cast<BGSSoundCategorySnapshot*>(form), seconds);
            return true;
        }
        DAT_1458e0ae0->FUN_141262e90("Parameter must be a Sound Category Snapshot form.");
    }
    return false;
}
}   // namespace f4m_14052c970

// @f4 0x14052ca10
namespace f4m_14052ca10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

class BGSSoundCategorySnapshot : public TESForm {
};

void FUN_140c8dbc0(BGSSoundCategorySnapshot* snapshot, float seconds);  // pushes a sound category snapshot
void FUN_140c8dcc0(BGSSoundCategorySnapshot* snapshot);                 // removes a sound category snapshot

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "RemoveSoundCategorySnapshot" (short name "RSCS", help "Remove the given Sound Category Snapshot from the
// stack."), opcode 0x2bb; this is the command's execute function, named the way the modding community names command
// handlers (Cmd_<command>_Execute).
// Removes the given sound category snapshot; any other form is reported on the console and refused.
bool Cmd_RemoveSoundCategorySnapshot_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        if (form && form->cFormType == 0x98) {
            FUN_140c8dcc0(static_cast<BGSSoundCategorySnapshot*>(form));
            return true;
        }
        DAT_1458e0ae0->FUN_141262e90("Parameter must be a Sound Category Snapshot form.");
    }
    return false;
}
}   // namespace f4m_14052ca10

// @f4 0x14052caa0
namespace f4m_14052caa0 {
// Always false (a trivial override).
bool FUN_14052caa0()
{
    return false;
}
}   // namespace f4m_14052caa0

// @f4 0x14052cab0
namespace f4m_14052cab0 {
// Always true (a trivial override).
bool FUN_14052cab0()
{
    return true;
}
}   // namespace f4m_14052cab0

// @f4 0x14052cac0
namespace f4m_14052cac0 {
extern "C" bool FUN_142809e60();
extern "C" void FUN_142809e70(bool value);
extern "C" bool FUN_142809ea0();
extern "C" bool FUN_142809e30();
extern "C" void FUN_141262e90(void* self, const char* fmt, ...);
extern "C" void* DAT_1458e0ae0;
extern "C" const char DAT_142c9e5d8[];

extern "C" bool FUN_14052cac0()
{
    bool v = FUN_142809e60();
    FUN_142809e70(!v);
    if (FUN_142809e60() && FUN_142809ea0()) {
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9e5d8);
        return true;
    }
    void* logger = DAT_1458e0ae0;
    const char* state = FUN_142809e30() ? "enabled" : "disabled";
    FUN_141262e90(logger, "Pre-culling now %s.", state);
    return true;
}
}   // namespace f4m_14052cac0

// @f4 0x14052cb50
namespace f4m_14052cb50 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TES;
class PlayerCharacter;
class NiAVObject;

extern TES* DAT_145aa4288;              // the world/cell manager
extern PlayerCharacter* DAT_145aa4388;  // the player

// An RGBA color.
struct HideNonOccludersColor {
    float r;  // 00
    float g;  // 04
    float b;  // 08
    float a;  // 0C
};

// What the inner callback works with: the mode and the two colors.
struct HideNonOccludersInner {
    uint32_t* mode;                 // 00
    HideNonOccludersColor* normal;  // 08
    HideNonOccludersColor* faded;   // 10
};

// What the outer callback works with: the occluder name and the inner capture.
struct HideNonOccludersOuter {
    void* name;                     // 00
    HideNonOccludersInner* inner;   // 08
};

// The scene array the cell keeps (+0x58: data, +0x68: count).
struct HideNonOccludersArray {
    NiAVObject** data;  // 00
    uint64_t unk08;     // 08
    uint32_t size;      // 10
};

void* FUN_141b41d40(void* string, const char* text);  // makes a string from text; returns it
void FUN_141b41e60(void* string);                     // destroys the string
void FUN_140545fb0(NiAVObject* root, HideNonOccludersOuter* capture);  // walks a scene tree with the callback
char* FUN_1403c2980(void* cell);                      // the cell's loaded data

// A reference's parent cell (+0xB8).
inline void* ParentCellOf(const void* ref)
{
    return *reinterpret_cast<void* const*>(static_cast<const char*>(ref) + 0xB8);
}

// The first object of the array, or NULL when it is empty.
inline NiAVObject** BeginOf(HideNonOccludersArray* array)
{
    return array->size == 0 ? 0 : array->data;
}

// One past the last object of the array, or NULL when it is empty.
inline NiAVObject** EndOf(HideNonOccludersArray* array)
{
    return array->size == 0 ? 0 : array->data + array->size;
}

// src: STRING "HideNonOccluders" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Runs the non-occluder fade (objects not named "UTNT") over the world scene root and over every object of the
// player's cell, with the given mode.
bool Cmd_HideNonOccluders_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t mode = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mode)) {
        return false;
    }
    HideNonOccludersColor faded = { 1.0f, 1.0f, 1.0f, 0.5f };
    HideNonOccludersColor normal = { 1.0f, 1.0f, 1.0f, 1.0f };
    void* name;
    FUN_141b41d40(&name, "UTNT");
    HideNonOccludersInner inner = { &mode, &normal, &faded };
    HideNonOccludersOuter outer = { &name, &inner };
    FUN_140545fb0(*reinterpret_cast<NiAVObject**>(reinterpret_cast<char*>(DAT_145aa4288) + 0x20), &outer);
    HideNonOccludersArray* objects = reinterpret_cast<HideNonOccludersArray*>(FUN_1403c2980(ParentCellOf(DAT_145aa4388)) + 0x58);
    for (NiAVObject** it = BeginOf(objects), **end = EndOf(objects); it != end; ++it) {
        FUN_140545fb0(*it, &outer);
    }
    FUN_141b41e60(&name);
    return true;
}
}   // namespace f4m_14052cb50

// @f4 0x14052ccb0
namespace f4m_14052ccb0 {
extern bool DAT_14609c8bc;
extern const char DAT_142ca0990[];
extern const char DAT_142ca09b8[];
extern void *DAT_1458e0ae0;
extern void FUN_141262e90(void *console, const char *text);
// src: STRING Context roll optim; reasoned toggle and console confirmation.
bool ToggleContextRollOptimization() {
  DAT_14609c8bc = !DAT_14609c8bc;
  if (DAT_14609c8bc)
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca0990);
  else
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca09b8);
  return true;
}
}   // namespace f4m_14052ccb0

// @f4 0x14052ccf0
namespace f4m_14052ccf0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class BGSLocation;

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

extern uint32_t DAT_14374ab74;  // the dialogue event type sent here

BGSLocation* FUN_14040eff0(TESObjectREFR* ref);                                                 // the reference's current location
void FUN_1407e72e0(void* event, BGSLocation* location, TESObjectREFR* speaker, TESObjectREFR* target);  // builds a dialogue event
void* FUN_14038ad70();                                                                          // the story event manager
void FUN_1407ed840(void* manager, uint32_t eventType, void* event);                             // sends a story event

// src: STRING "SendDialogueEvent" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sends a dialogue story event from the calling actor to the given target at the actor's current location and, when
// console echo is on, reports it by editor IDs.
bool Cmd_SendDialogueEvent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target) &&
        refObject && AsActor(refObject)) {
        void* event[3];
        FUN_1407e72e0(event, FUN_14040eff0(refObject), refObject, target);
        FUN_1407ed840(FUN_14038ad70(), DAT_14374ab74, event);
        if (DAT_146a8c830 && target) {
            const char* where = FUN_14040eff0(refObject)
                                    ? reinterpret_cast<TESFormVirtuals58*>(FUN_14040eff0(refObject))->GetFormEditorID()
                                    : "NONE";
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("DialogueEvent in '%s' for '%s' and '%s'", where,
                                   reinterpret_cast<TESFormVirtuals58*>(refObject)->GetFormEditorID(),
                                   reinterpret_cast<TESFormVirtuals58*>(target)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_14052ccf0

// @f4 0x14052ce50
namespace f4m_14052ce50 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the owner of the speech challenge debug switches
struct SpeechChallengeSettings {
    uint8_t pad00[0x57];
    bool m_alwaysSucceed;               // 57
    bool m_alwaysFail;                  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern SpeechChallengeSettings* DAT_1458ceb30;
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSpeechChallengeAlwaysSucceed)
bool Cmd_SetForceSpeechChallengeAlwaysSucceed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    int32_t enable = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable)) {
        SpeechChallengeSettings* settings = DAT_1458ceb30;
        if (enable > 0) {
            settings->m_alwaysSucceed = true;
            settings->m_alwaysFail = false;
        } else {
            settings->m_alwaysSucceed = false;
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Speech Challange Always Succeed is %s", enable ? "On" : "Off");
    }
    return true;
}
}   // namespace f4m_14052ce50

// @f4 0x14052cf10
namespace f4m_14052cf10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the owner of the speech challenge debug switches
struct SpeechChallengeSettings {
    uint8_t pad00[0x57];
    bool m_alwaysSucceed;               // 57
    bool m_alwaysFail;                  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern SpeechChallengeSettings* DAT_1458ceb30;
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSpeechChallengeAlwaysFail)
bool Cmd_SetForceSpeechChallengeAlwaysFail_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    int32_t enable = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable)) {
        SpeechChallengeSettings* settings = DAT_1458ceb30;
        if (enable > 0) {
            settings->m_alwaysSucceed = false;
            settings->m_alwaysFail = true;
        } else {
            settings->m_alwaysFail = false;
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Speech Challange Always Fail is %s", enable ? "On" : "Off");
    }
    return true;
}
}   // namespace f4m_14052cf10

// @f4 0x14052cfd0
namespace f4m_14052cfd0 {
// Always true (a trivial override).
bool FUN_14052cfd0()
{
    return true;
}
}   // namespace f4m_14052cfd0

// @f4 0x14052cfe0
namespace f4m_14052cfe0 {
// Always true (a trivial override).
bool FUN_14052cfe0()
{
    return true;
}
}   // namespace f4m_14052cfe0

// @f4 0x14052cff0
namespace f4m_14052cff0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

bool FUN_14286e560();             // whether the dynamic object query manager is enabled
void FUN_14286e550(bool enable);  // turns it on or off

// src: STRING "ToggleDOQM" (short name "tDOQM", help "Toggles the dynamic object query manager on or off"), opcode 0x2f9; this is the command's execute function.
// Turns the dynamic object query manager on or off and reports the new state on the console.
bool FUN_14052cff0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bool enable = !FUN_14286e560();
    FUN_14286e550(enable);
    DAT_1458e0ae0->FUN_141262e90("The dynamic object query manager is %s", enable ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14052cff0
