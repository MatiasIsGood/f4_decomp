// src/f4staging/f4blk_140520000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"

// @f4 0x14052e0f0
namespace f4m_14052e0f0 {
struct SceneNode;
struct SceneReference;
struct SceneObject;

struct SceneReferenceDispatch {
    void (*otherMethods[140])();
    SceneObject* (*getObject)(SceneReference*);
};

struct SceneReference {
    const SceneReferenceDispatch* dispatch;
};

struct SceneObjectDispatch {
    void (*otherMethods[6])();
    SceneNode* (*getNode)(SceneObject*);
};

struct SceneObject {
    const SceneObjectDispatch* dispatch;
    uint8_t objectState[0x100];
    uint64_t flags : 32;

    bool IsPreviewable() const
    {
        return (static_cast<uint8_t>(flags >> 14) & 1) ? true : false;
    }
};

extern SceneNode* DAT_146721880;

bool FUN_14052e0f0(void*, void*, SceneReference* reference)
{
    if (reference) {
        SceneObject* object = reference->dispatch->getObject(reference);
        if (object && object->IsPreviewable()) {
            DAT_146721880 = object->dispatch->getNode(object);
            if (DAT_146721880) {
                return true;
            }
        }
    }
    DAT_146721880 = nullptr;
    return true;
}
}   // namespace f4m_14052e0f0

// @f4 0x14052e150
namespace f4m_14052e150 {
// Always true (a trivial override).
bool FUN_14052e150()
{
    return true;
}
}   // namespace f4m_14052e150

// @f4 0x14052e160
namespace f4m_14052e160 {
// Always true (a trivial override).
bool FUN_14052e160()
{
    return true;
}
}   // namespace f4m_14052e160

// @f4 0x14052e260
namespace f4m_14052e260 {
void* FUN_142936d38(void* dest, int value, unsigned __int64 count) throw();

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* data;
};

namespace GameScript
{
class Profiler
{
public:
    void UnregisterScriptForProfile(const BSFixedString& arScriptName) throw();
};
}

class GameVM
{
public:
    GameScript::Profiler* GetProfiler();
};

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...) throw();
};

extern GameVM* DAT_1458d3308;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9fa88[];

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...) throw();

    // src: PC_PDB_2019 0x14052e260
    static bool StopPapyrusScriptProfile(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                         ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::StopPapyrusScriptProfile(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char pscriptName[512];
    FUN_142936d38(pscriptName, 0, sizeof(pscriptName));
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, pscriptName))
        return false;
    GameScript::Profiler* profiler = DAT_1458d3308->GetProfiler();
    if (profiler)
    {
        profiler->UnregisterScriptForProfile(BSFixedString(pscriptName));
    }
    else
    {
        DAT_1458e0ae0->PrintLine(DAT_142c9fa88);
    }
    return true;
}
}   // namespace f4m_14052e260

// @f4 0x14052e350
namespace f4m_14052e350 {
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

class TESForm;
class PapyrusProfiler;

extern void* DAT_1458d3308;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class ObjectHandlePolicyVirtuals7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class VirtualMachineVirtuals51 {
public:
    virtual ~VirtualMachineVirtuals51();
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
    virtual ObjectHandlePolicyVirtuals7* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

PapyrusProfiler* FUN_141374820(void* gameVM);                    // the profiler, or NULL when profiling is off
void FUN_141343300(PapyrusProfiler* profiler, uint64_t handle);    // starts profiling an object

// src: STRING "StartPapyrusFormProfile" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Starts Papyrus profiling for the given form, holding a reference on the virtual machine while it gets the handle.
bool Cmd_StartPapyrusFormProfile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        PapyrusProfiler* profiler = FUN_141374820(DAT_1458d3308);
        if (profiler) {
            VirtualMachineVirtuals51* vm = NULL;
            VirtualMachineVirtuals51* shared = *reinterpret_cast<VirtualMachineVirtuals51**>(static_cast<char*>(DAT_1458d3308) + 0xB0);
            if (shared) {
                vm = shared;
                _InterlockedIncrement(&vm->refCount);
            }
            FUN_141343300(profiler, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(form)[0x1A], form));
            if (_InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
                delete vm;
            }
            return true;
        }
        DAT_1458e0ae0->FUN_141262e90("Papyrus profiling is disabled - profile request ignored");
    } else {
        DAT_1458e0ae0->FUN_141262e90("Can't profile a nullptr object");
    }
    return true;
}
}   // namespace f4m_14052e350

// @f4 0x14052e460
namespace f4m_14052e460 {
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

class TESForm;
class PapyrusProfiler;

extern void* DAT_1458d3308;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class ObjectHandlePolicyVirtuals7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class VirtualMachineVirtuals51 {
public:
    virtual ~VirtualMachineVirtuals51();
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
    virtual ObjectHandlePolicyVirtuals7* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

PapyrusProfiler* FUN_141374820(void* gameVM);                    // the profiler, or NULL when profiling is off
void FUN_141343680(PapyrusProfiler* profiler, uint64_t handle);    // stops profiling an object

// src: STRING "StopPapyrusFormProfile" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Stops Papyrus profiling for the given form, holding a reference on the virtual machine while it gets the handle.
bool Cmd_StopPapyrusFormProfile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        PapyrusProfiler* profiler = FUN_141374820(DAT_1458d3308);
        if (profiler) {
            VirtualMachineVirtuals51* vm = NULL;
            VirtualMachineVirtuals51* shared = *reinterpret_cast<VirtualMachineVirtuals51**>(static_cast<char*>(DAT_1458d3308) + 0xB0);
            if (shared) {
                vm = shared;
                _InterlockedIncrement(&vm->refCount);
            }
            FUN_141343680(profiler, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(form)[0x1A], form));
            if (_InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
                delete vm;
            }
            return true;
        }
        DAT_1458e0ae0->FUN_141262e90("Papyrus profiling is disabled - profile request ignored");
    } else {
        DAT_1458e0ae0->FUN_141262e90("Can't profile a nullptr object");
    }
    return true;
}
}   // namespace f4m_14052e460

// @f4 0x14052e8b0
namespace f4m_14052e8b0 {
struct ScriptProfiler;
struct ConsoleLog;

struct ScriptInterface
{
    virtual void Destroy(unsigned flags) throw();
    long referenceCount;
};

struct ScriptRuntime
{
    uint8_t state[0xb0];
    ScriptInterface* interface;
};

extern ScriptRuntime* DAT_1458d3308;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9fa88[];

ScriptProfiler* FUN_141374820(ScriptRuntime* runtime);
bool FUN_141342760(ScriptProfiler* profiler) throw();
void FUN_141342630(ScriptProfiler* profiler, bool enabled) throw();
void FUN_141262e90(ConsoleLog* log, const char* format, ...) throw();

struct ScriptInterfaceReference
{
    ScriptInterface* retained;

    explicit ScriptInterfaceReference(ScriptInterface* target) throw() : retained(0)
    {
        if (target)
        {
            retained = target;
            _InterlockedIncrement(&target->referenceCount);
        }
    }
    void Release() throw()
    {
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
            retained->Destroy(1);
    }
};

bool FUN_14052e8b0()
{
    ScriptProfiler* profiler = FUN_141374820(DAT_1458d3308);
    if (profiler)
    {
        ScriptInterfaceReference reference(DAT_1458d3308->interface);

        const bool enabled = !FUN_141342760(profiler);
        FUN_141342630(profiler, enabled);
        FUN_141262e90(DAT_1458e0ae0, "Papyrus global profiling >> %s",
            enabled ? "Started" : "Stopped");
        reference.Release();

    }
    else
    {
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9fa88);
    }
    return true;
}
}   // namespace f4m_14052e8b0

// @f4 0x14052e990
namespace f4m_14052e990 {
struct ScriptReloadEntry {
    void* owner;
    void* value;
};

struct ScriptReloadState {
    uint32_t flags;
    uint32_t entryCount;
    uint32_t previousCount;
    uint32_t currentCount;
    void* descriptor;
    void* owner;
    ScriptReloadEntry* entries;
};

struct ScriptReloadContext {
    void* result;
    ScriptReloadState state;
};

extern void* DAT_1458e0ae0;
extern void* DAT_1458d3308;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern unsigned char DAT_1436f1284;
extern const char DAT_142c9fb60[];

bool FUN_1404e37d0(void* manager, const char* name, void* setting, void* listener, void* context, void* options,
                   void* output, char* path);
void FUN_141262e90(void* console, const char* format, ...);
void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool useAlignedAlloc);
void* FUN_141b41d40(void* value, char* path);
void FUN_140551010(ScriptReloadState* state, void* begin, void* end);
void FUN_141b41e60(void* value);
void FUN_141374840(void* manager, void* result, bool reload, uint32_t* succeeded, uint32_t* failed);
void FUN_14054a210(ScriptReloadState* state);

// Console command: reloads the named script and the scripts related to it, then prints how many reloaded.
bool FUN_14052e990(void* manager, const char* name, void* listener, void* context, void* options, void* output,
                   void* reserved, void* setting)
{
    char path[512];
    memset(path, 0, sizeof(path));
    if (!FUN_1404e37d0(manager, name, setting, listener, context, options, output, path))
        return false;

    FUN_141262e90(DAT_1458e0ae0, "Reloading %s and related scripts...", path);

    uint32_t succeeded = 0;
    uint32_t failed = 0;
    ScriptReloadContext reload;
    reload.state.entryCount = 1;
    reload.state.previousCount = 1;
    reload.state.currentCount = 1;
    reload.state.descriptor = &DAT_1436f1284;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    reload.state.entries = static_cast<ScriptReloadEntry*>(FUN_141b0efd0(&DAT_1438cc980, 16, 0, false));
    if (reload.state.entries) {
        uint32_t remaining = reload.state.entryCount;
        if (remaining != 0) {
            void** value = &reload.state.entries->value;
            do {
                *value = 0;
                value += 2;
                --remaining;
            } while (remaining != 0);
        }
    }

    void* pathValue;
    void* value = FUN_141b41d40(&pathValue, path);
    FUN_140551010(&reload.state, value, value);
    FUN_141b41e60(&pathValue);

    FUN_141374840(DAT_1458d3308, &reload.result, true, &succeeded, &failed);
    if (failed != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9fb60, succeeded, failed);
    else
        FUN_141262e90(DAT_1458e0ae0, "%u scripts successfully reloaded", succeeded);

    FUN_14054a210(&reload.state);
    return true;
}
}   // namespace f4m_14052e990

// @f4 0x14052eb60
namespace f4m_14052eb60 {
// Always true (a trivial override).
bool FUN_14052eb60()
{
    return true;
}
}   // namespace f4m_14052eb60

// @f4 0x14052eb70
namespace f4m_14052eb70 {
// Always true (a trivial override).
bool FUN_14052eb70()
{
    return true;
}
}   // namespace f4m_14052eb70

// @f4 0x14052eb80
namespace f4m_14052eb80 {
// Always true (a trivial override).
bool FUN_14052eb80()
{
    return true;
}
}   // namespace f4m_14052eb80

// @f4 0x14052eb90
namespace f4m_14052eb90 {
struct FUN_14052eb90_State
{
    uint8_t unk00[0x25];
    bool    first;  // 0x25
    bool    second; // 0x26
};

extern FUN_14052eb90_State* DAT_145aa4278;

// Reasoned: a console/script command that sets two flags of the global state.
bool FUN_14052eb90()
{
    FUN_14052eb90_State* state = DAT_145aa4278;
    state->first = true;
    state->second = true;
    return true;
}
}   // namespace f4m_14052eb90

// @f4 0x14052ebb0
namespace f4m_14052ebb0 {
extern void* DAT_1458cf080;

void FUN_1401186f0(void*, bool);

bool FUN_14052ebb0()
{
    FUN_1401186f0(DAT_1458cf080, true);
    return true;
}
}   // namespace f4m_14052ebb0

// @f4 0x14052ebd0
namespace f4m_14052ebd0 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct ReferenceList;
struct TESDataHandler;

extern TESDataHandler* DAT_1458cf080;

bool FUN_1404e37d0(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ReferenceList* references, char* pluginName);
void FUN_14011b8c0(TESDataHandler* handler, const char* pluginName);
void FUN_1401186f0(TESDataHandler* handler, bool refresh);

bool FUN_14052ebd0(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ReferenceList* references, float*, uint32_t* cursor)
{
    char pluginName[512];
    if (FUN_1404e37d0(parameters, script, cursor, subject, source, state, references, pluginName))
    {
        FUN_14011b8c0(DAT_1458cf080, pluginName);
        FUN_1401186f0(DAT_1458cf080, true);
        return true;
    }
    return false;
}
}   // namespace f4m_14052ebd0

// @f4 0x14052ec50
namespace f4m_14052ec50 {
// NiPoint3::ZERO, the engine's shared origin  // src: PDB 1.10.155
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class BSTextureSet;
class TESObjectREFR;
class Script;

struct NiColor
{
    float r;
    float g;
    float b;
};

class NiNode : public NiRefObject
{
public:
    unsigned char m_pad[0x130];
};

NiNode* FUN_141b98920(NiNode* apObject, unsigned int auiFlags);   // NiNode::NiNode

namespace BSProceduralGeometry
{
    namespace BendableSpline
    {
        struct GenerationParams
        {
            NiPoint3 StartPos;               // 0x00
            NiPoint3 EndPos;                 // 0x0c
            float fThickness;                // 0x18
            float fSegmentLength;            // 0x1c
            float fSegmentLengthMult;        // 0x20
            float fSlack;                    // 0x24
            float fFlexibility;              // 0x28
            float fWindSensibility;          // 0x2c
            bool bEndDetached;               // 0x30
            float fNumTiles;                 // 0x34
            NiColor Color;                   // 0x38
            unsigned __int16 usNumSlices;    // 0x44
            unsigned __int8 ucBendAxis;      // 0x46
            bool bScaleTextureCoords;        // 0x47
        };

        void CreateInstance(NiNode* apNode, GenerationParams const& aParams, BSTextureSet* apTextureSet, bool abUnused1, bool abUnused2);   // 0x141cd9200
    }
}

class Script
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);   // 0x1404e37d0
    static bool GenerateBendableSpline(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);   // src: PC_PDB_2019 0x14052ec50
};

bool Script::GenerateBendableSpline(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fthickness = 0.0f;
    float fslack = 0.0f;
    NiPoint3 startPos;
    startPos.x = DAT_145c08da0;
    startPos.y = DAT_145c08da4;
    startPos.z = DAT_145c08da8;
    NiPoint3 endPos;
    endPos.x = DAT_145c08da0;
    endPos.y = DAT_145c08da4;
    endPos.z = DAT_145c08da8;

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                 apScriptLocals, &startPos.x, &startPos.y, &startPos.z, &endPos.x, &endPos.y, &endPos.z,
                                 &fthickness, &fslack))
        return false;

    BSProceduralGeometry::BendableSpline::GenerationParams Params;
    Params.fSegmentLength = 0.0f;
    Params.fSegmentLengthMult = 1.0f;
    Params.fFlexibility = 0.0f;
    Params.fWindSensibility = 0.0f;
    Params.bEndDetached = false;
    Params.fNumTiles = 1.0f;
    Params.Color.r = 0.1f;
    Params.Color.g = 0.1f;
    Params.Color.b = 0.1f;
    Params.StartPos.x = startPos.x;
    Params.StartPos.y = startPos.y;
    Params.StartPos.z = startPos.z;
    Params.EndPos.x = endPos.x;
    Params.EndPos.y = endPos.y;
    Params.EndPos.z = endPos.z;
    Params.usNumSlices = 4;
    Params.ucBendAxis = 0xFF;
    Params.bScaleTextureCoords = true;
    Params.fThickness = fthickness;
    Params.fSlack = fslack;

    NiNode* pNode;
    NiNode* pMemory = (NiNode*)MemoryManager::Instance().Allocate(sizeof(NiNode), 0x10, true);
    if (pMemory)
    {
        pNode = FUN_141b98920(pMemory, 0);
        if (pNode)
            pNode->IncRefCount();
    }
    else
        pNode = nullptr;

    BSProceduralGeometry::BendableSpline::CreateInstance(pNode, Params, nullptr, false, false);

    if (pNode)
        pNode->DecRefCount();

    return true;
}
}   // namespace f4m_14052ec50
