// src/f4staging/f4blk_140520000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14052a020
namespace f4m_14052a020 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern char DAT_146594830;

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void ForceFail();
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void v08();
    virtual void v10();
    virtual IMovementInterface* QueryInterface(const void* id);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer
{
public:
    T* operator->() const { return pObj; }
    T* pObj;
};

class Actor;

class TESObjectREFR
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v00a(); virtual void v00b();
    virtual void v00c(); virtual void v00d(); virtual void v00e(); virtual void v00f();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013();
    virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v01a(); virtual void v01b();
    virtual void v01c(); virtual void v01d(); virtual void v01e(); virtual void v01f();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v02a(); virtual void v02b();
    virtual void v02c(); virtual void v02d(); virtual void v02e(); virtual void v02f();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033();
    virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039();
    virtual const char* GetDisplayFullName();

    unsigned char pad08[0xc];
    unsigned int formID;
    unsigned char pad18[2];
    unsigned char formType;

    Actor* IsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool FUN_140daf800();
};

class Script
{
public:
    static bool ForcePathFailureFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14052a020
bool Script::ForcePathFailureFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = apRefObject->IsActor();
    if (pActor)
    {
        IMovementInterface* pPath = pActor->QMovementControllerNPC()->QueryInterface(&DAT_146594830);
        if (pActor->FUN_140daf800() && pPath)
        {
            pPath->ForceFail();
            if (DAT_146a8c830)
                { unsigned int id = pActor->formID; ConsoleLog* pLog = DAT_1458e0ae0; pLog->PrintLine("Forcing %s (%08X)'s current path to fail", pActor->GetDisplayFullName(), id); }
            return true;
        }
    }
    if (DAT_146a8c830)
        { unsigned int id = apRefObject->formID; ConsoleLog* pLog = DAT_1458e0ae0; pLog->PrintLine("%s (%08X) is not pathing", apRefObject->GetDisplayFullName(), id); }
    return true;
}
}   // namespace f4m_14052a020

// @f4 0x14052a130
namespace f4m_14052a130 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x20];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct StackObj48
{
    Object* m0; // +0x0
};

extern void* DAT_1458e0ae0;
int FUN_1404b09c0(void*);
unsigned char FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, void*);
void* FUN_14053f8e0(void*, void*);
void* FUN_141262e90(void*, const char*, void*, int, int, int);

bool FUN_14052a130(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    StackObj48 tmp;
    unsigned char tmp2[4];
    tmp.m0 = 0;
    unsigned char result = FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &tmp);
    if (result == 0)
    {
        return 0;
    }
    int value9 = 0;
    if (tmp.m0 != 0)
    {
        int value2 = 0;
        if (tmp.m0->m38 != 0)
        {
            value2 = tmp.m0->m38->m10;
        }
        int value3 = tmp.m0->m14;
        void* value4 = DAT_1458e0ae0;
        int result2 = FUN_1404b09c0(tmp.m0);
        void* result3 = tmp.m0->vf58();
        FUN_141262e90(value4, "FormList '%s' (%08X) contains %u forms and %u temp forms:", result3, value3, result2, value2);
        FUN_14053f8e0(tmp.m0, tmp2);
        value9 = value2;
    }
    return true;
}
}   // namespace f4m_14052a130

// @f4 0x14052a210
namespace f4m_14052a210 {
// src: PC_PDB_2019 TESForm (the members this function reads)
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

class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: f4decomp_symbols.json (ActorMediator::SetEventTraceActorID)
class ActorMediator {
public:
    static void SetEventTraceActorID(uint32_t auiFormID);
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

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool DAT_146a8c830;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool TraceAnimationEventsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14052a210
bool Script::TraceAnimationEventsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pActor = apRefObject->AsActor();
    if (pActor) {
        ActorMediator::SetEventTraceActorID(pActor->iFormID);
        if (DAT_146a8c830) {
            ConsoleLog::GetSingleton()->PrintLine("Tracing animation events for %s (%08X)", pActor->Unk1d0(), pActor->GetFormID());
        }
    }
    return true;
}
}   // namespace f4m_14052a210

// @f4 0x14052a2a0
namespace f4m_14052a2a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowMods" (short name "mods", help "Show all property mods on an object"), opcode 0x286; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional name argument; this build does nothing further with it.
bool Cmd_ShowMods_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char name[512];
    name[0] = '\0';
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name)) {
        return false;
    }
    return true;
}
}   // namespace f4m_14052a2a0

// @f4 0x14052a520
namespace f4m_14052a520 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;
struct InputLayerManager;
struct Console;
struct MemoryManager;

struct InputLayer
{
    int32_t id;
};

extern InputLayerManager* DAT_1458d0780;
extern Console* DAT_1458e0ae0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
bool FUN_141b20b70(InputLayerManager* manager, int32_t id, InputLayer** layer);
void FUN_141b22040(InputLayerManager* manager, int32_t id);
uint32_t FUN_141b22460(InputLayer* layer);
void FUN_141262e90(Console* console, const char* format, ...);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

bool FUN_14052a520(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, float* result, uint32_t* offset)
{
    int32_t layerId = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, owner, script, events, &layerId))
    {
        return false;
    }

    InputLayer* layer = 0;
    if (layerId >= 0 && FUN_141b20b70(DAT_1458d0780, layerId, &layer) && layer)
    {
        FUN_141b22040(DAT_1458d0780, layer->id);
        FUN_141262e90(DAT_1458e0ae0, "Layer ID %d has been successfully reset", layerId);
    }
    else
    {
        FUN_141262e90(DAT_1458e0ae0, "Layer ID %d is invalid or not in use", layerId);
    }

    InputLayer* acquiredLayer = layer;
    if (acquiredLayer && FUN_141b22460(acquiredLayer) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, acquiredLayer, false);
    }
    return true;
}
}   // namespace f4m_14052a520

// @f4 0x14052a630
namespace f4m_14052a630 {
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
class PlayerCharacter;
class ExtraDataList;
class BSExtraData;

extern PlayerCharacter* DAT_145aa4388;  // the player

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);                // finds extra data of a type
void FUN_140046150(ExtraDataList* list, BSExtraData* extra, bool unk);        // removes extra data
void FUN_14003ca50(TESObjectREFR* ref, TESForm* mod, uint32_t attachIndex, uint32_t level);  // attaches an object mod

// src: STRING "AttachMod" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Attaches an object mod (form type 0x90) to the calling reference, or to the player when there is none. An attach
// index above 255 is reset to 1; -1 first removes the reference's object instance data (extra data type 0x35).
bool Cmd_AttachMod_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t level = 1;
    TESForm* mod = NULL;
    uint32_t attachIndex = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mod,
                       &attachIndex, &level)) {
        return false;
    }
    TESObjectREFR* ref = refObject;
    if (!ref) {
        ref = reinterpret_cast<TESObjectREFR*>(DAT_145aa4388);
    }
    if (ref && *reinterpret_cast<void**>(reinterpret_cast<char*>(ref) + 0xE0) && mod) {
        ExtraDataList* extraList = *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100);
        BSExtraData* instanceData = FUN_1400436a0(extraList, 0x35);
        TESForm* objectMod = mod;
        if (reinterpret_cast<const uint8_t*>(objectMod)[0x1A] == 0x90) {
            if (attachIndex > 0xFF) {
                if (attachIndex == 0xFFFFFFFF) {
                    if (instanceData) {
                        FUN_140046150(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100), instanceData, true);
                    }
                } else {
                    DAT_1458e0ae0->FUN_141262e90("Invalid attach index, defaulting to 1");
                }
                attachIndex = 1;
            }
            FUN_14003ca50(ref, objectMod, attachIndex, level);
        } else {
            DAT_1458e0ae0->FUN_141262e90("Parameter must be object mod type");
        }
    }
    return true;
}
}   // namespace f4m_14052a630

// @f4 0x14052a780
namespace f4m_14052a780 {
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
class PlayerCharacter;
class ExtraDataList;
class BSExtraData;
class Actor;
class TES;
class TESObjectCELL;
class NiAVObject;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern TES* DAT_145aa4288;              // the world/cell manager
extern void* DAT_1458cee90;             // the manager that resets references

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

// The reference class's virtual functions up to slot 119 (vtable offset 0x3B8); the earlier slots are not used here.
class TESObjectREFRVirtuals119 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void HandleChange(uint32_t change);  // 119
};

// The reference class's virtual functions up to slot 136 (vtable offset 0x440); the earlier slots are not used here.
class TESObjectREFRVirtuals136 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Reset3D(void* unk1, bool unk2);  // 136
};

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);                // finds extra data of a type
void FUN_14003c3f0(BSExtraData* instanceData, TESForm* mod, uint8_t unk);      // removes an object mod from instance data
void FUN_140043ea0(ExtraDataList* list, uint8_t type);                         // removes extra data of a type
void FUN_14008a260(ExtraDataList* list, void* baseObject, bool unk);           // rebuilds the instance data
bool FUN_1400f73a0(TES* tes, TESObjectCELL* cell, bool unk);                   // whether the cell is loaded
bool FUN_1400e4680(void* manager, TESObjectREFR* ref);                         // whether the reference is queued already
uint32_t FUN_1400f8b00(TES* tes, TESObjectCELL* cell, bool unk);               // the cell's load priority
void FUN_1400e3d80(void* manager, TESObjectREFR* ref, uint32_t unk1, uint32_t unk2);  // queues the reference for a reset

// The extra data list of a reference (+0x100).
inline ExtraDataList* ExtraListOf(TESObjectREFR* ref)
{
    return *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100);
}

// src: STRING "RemoveMod" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Removes an object mod (form type 0x90) from the calling reference (or the player) and refreshes it: actors are
// told about the change, other references get their 3D reset and, when loaded without 3D, are queued for a reset.
bool Cmd_RemoveMod_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* mod = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mod)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(DAT_145aa4388);
        if (!refObject) {
            return true;
        }
    }
    {
        void* baseObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(refObject) + 0xE0);
        if (baseObject && mod) {
            BSExtraData* instanceData = FUN_1400436a0(ExtraListOf(refObject), 0x35);
            if (instanceData && reinterpret_cast<const uint8_t*>(mod)[0x1A] == 0x90) {
                FUN_14003c3f0(instanceData, mod, 0xFF);
                FUN_140043ea0(ExtraListOf(refObject), 0xBA);
                FUN_14008a260(ExtraListOf(refObject), baseObject, true);
                if (AsActor(refObject)) {
                    reinterpret_cast<TESObjectREFRVirtuals119*>(refObject)->HandleChange(0x37);
                    return true;
                }
                reinterpret_cast<TESObjectREFRVirtuals136*>(refObject)->Reset3D(NULL, true);
                *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(refObject) + 0x10) |= 0x8000000;
                TESObjectCELL* cell = *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8);
                if (cell && FUN_1400f73a0(DAT_145aa4288, cell, false) &&
                    !reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D() && !FUN_1400e4680(DAT_1458cee90, refObject)) {
                    void* resetManager = DAT_1458cee90;
                    FUN_1400e3d80(resetManager, refObject,
                                  FUN_1400f8b00(DAT_145aa4288, *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8), false), 0);
                    return true;
                }
            } else {
                DAT_1458e0ae0->FUN_141262e90("Parameter must be object mod type");
            }
        }
    }
    return true;
}
}   // namespace f4m_14052a780

// @f4 0x14052a960
namespace f4m_14052a960 {
// Always true (a trivial override).
bool FUN_14052a960()
{
    return true;
}
}   // namespace f4m_14052a960

// @f4 0x14052a970
namespace f4m_14052a970 {
struct ScriptOutfitForm {
    char pad00[0x1a];
    uint8_t formType;
};

struct ScriptOutfitNPC {
    char pad000[0x2b0];
    ScriptOutfitForm* defaultOutfit;
};

struct ScriptOutfitActor {
    char pad000[0x10];
    uint32_t formFlags;
    char pad014[0x6];
    uint8_t formType;
    char pad01b[0xe0 - 0x1b];
    ScriptOutfitNPC* baseNPC;
    char pad0e8[0x300 - 0xe8];
    void* inventoryList;

    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
};

bool FUN_1404e37d0(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, ScriptOutfitActor* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ScriptOutfitForm** outfit);
void FUN_1403faaa0(ScriptOutfitActor* actor, ScriptOutfitForm* outfit);
void FUN_1405b4ec0(ScriptOutfitNPC* npc, ScriptOutfitForm* outfit);
void FUN_1403fd7c0(ScriptOutfitActor* actor, int arg);
void FUN_1403faf50(ScriptOutfitActor* actor, ScriptOutfitForm* outfit, bool equip);
void FUN_140e74920(void* inventory, int flags);
void FUN_140d8a1f0(ScriptOutfitActor* actor, int arg0, int arg1, bool arg2, int arg3);

// src: STRING "SetOutfit" (console command table entry, "Change the default outfit for the actor")
bool SetOutfit_Execute(void* paramInfo, void* scriptData, ScriptOutfitActor* thisObj, void* containingObj, void* scriptObj,
                       void* locals, float* result, uint32_t* opcodeOffset)
{
    ScriptOutfitForm* outfit = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &outfit))
        return false;
    ScriptOutfitForm* newOutfit = outfit;
    ScriptOutfitActor* actor = thisObj->formType == 0x41 ? thisObj : 0;
    if (newOutfit && newOutfit->formType == 0x80 && actor) {
        ScriptOutfitNPC* npc = actor->baseNPC;
        FUN_1403faaa0(actor, npc->defaultOutfit);
        FUN_1405b4ec0(npc, newOutfit);
        FUN_1403fd7c0(actor, 0);
        if (!actor->IsDisabled()) {
            FUN_1403faf50(actor, newOutfit, true);
            FUN_140e74920(actor->inventoryList, 0x20);
            FUN_140d8a1f0(actor, 0, 0, true, 0);
        }
    }
    return true;
}
}   // namespace f4m_14052a970

// @f4 0x14052aa80
namespace f4m_14052aa80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class PlayerCharacter {
public:
    void FUN_140e99870(int32_t hours, bool unk);  // passes game time for the player
};

extern PlayerCharacter* DAT_145aa4388;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PassTime", opcode 0x295; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Passes the given number of hours; zero or negative values do nothing.
bool Cmd_PassTime_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    int32_t hours = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &hours)) {
        return false;
    }
    if (hours > 0) {
        DAT_145aa4388->FUN_140e99870(hours, false);
    }
    return true;
}
}   // namespace f4m_14052aa80

// @f4 0x14052ab00
namespace f4m_14052ab00 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class BGSLocation {
public:
    void FUN_1403810b0(BGSLocation* other, BGSKeyword* keyword);  // links two locations under a keyword
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LinkLocations", opcode 0x296; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Links the two given locations under the given keyword.
bool Cmd_LinkLocations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    BGSLocation* second = NULL;
    BGSKeyword* keyword = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second, &keyword)) {
        return false;
    }
    if (first && second && keyword) {
        first->FUN_1403810b0(second, keyword);
    }
    return true;
}
}   // namespace f4m_14052ab00

// @f4 0x14052aba0
namespace f4m_14052aba0 {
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

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// A scrap-heap array of forms, filled in below (laid out as the engine's scrap arrays are).
struct ScrapFormArray {
    void* heap;          // 00
    TESForm** data;      // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

void FUN_141b10d00(uint32_t* size);         // constructs the array base (its size)
void FUN_141b114b0(ScrapFormArray* array);  // frees the array storage
void FUN_141b10fc0(uint32_t* size);         // destroys the array base
void FUN_140381630(TESForm* location, TESForm* keyword, ScrapFormArray* linked);  // collects the linked locations

// src: STRING "ShowLinkedLocations" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Lists the locations linked to a location under a keyword.
bool Cmd_ShowLinkedLocations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* location = NULL;
    TESForm* keyword = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &location,
                       &keyword)) {
        return false;
    }
    if (location && keyword) {
        ScrapFormArray linked;
        linked.heap = NULL;
        linked.data = NULL;
        linked.capacity = 0;
        FUN_141b10d00(&linked.size);
        FUN_140381630(location, keyword, &linked);
        const uint32_t locationID = FormIDOf(location);
        ConsoleLog* console = DAT_1458e0ae0;
        console->FUN_141262e90("%s (%08X) under %s:", reinterpret_cast<TESFormVirtuals58*>(location)->GetFormEditorID(),
                               locationID, reinterpret_cast<TESFormVirtuals58*>(keyword)->GetFormEditorID());
        if (linked.size) {
            for (TESForm** it = linked.data, **end = linked.data + linked.size; it != end; ++it) {
                ConsoleLog* console = DAT_1458e0ae0;
                console->FUN_141262e90("-%s (%08X)", reinterpret_cast<TESFormVirtuals58*>(*it)->GetFormEditorID(), FormIDOf(*it));
            }
        } else {
            DAT_1458e0ae0->FUN_141262e90("NONE");
        }
        if (linked.data) {
            FUN_141b114b0(&linked);
            linked.size = 0;
        }
        FUN_141b10fc0(&linked.size);
    }
    return true;
}
}   // namespace f4m_14052aba0

// @f4 0x14052ad70
namespace f4m_14052ad70 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class TESObjectREFR {
public:
    void FUN_140481020(TESObjectREFR* target, BGSKeyword* keyword);  // sets the linked reference for a keyword
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetLinkedRef" (reference function), opcode 0x298; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Links the calling reference to the target reference under the optional keyword.
bool Cmd_SetLinkedRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    BGSKeyword* keyword = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target, &keyword)) {
        return false;
    }
    if (refObject) {
        refObject->FUN_140481020(target, keyword);
    }
    return true;
}
}   // namespace f4m_14052ad70

// @f4 0x14052adf0
#pragma push_macro("VF1")
#pragma push_macro("VF10")
namespace f4m_14052adf0 {
class ScriptLocals;
struct SCRIPT_PARAMETER;

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 2 };

class TESObjectCELL;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};

#define VF1(n) virtual void vf##n();
#define VF10(n) VF1(n##0) VF1(n##1) VF1(n##2) VF1(n##3) VF1(n##4) VF1(n##5) VF1(n##6) VF1(n##7) VF1(n##8) VF1(n##9)

class TESObjectREFR : public TESForm {
public:
  VF1(1) VF1(2) VF1(3) VF1(4) VF1(5) VF1(6) VF1(7) VF1(8) VF1(9)
  VF10(1) VF10(2) VF10(3) VF10(4) VF10(5) VF10(6) VF10(7) VF10(8) VF10(9) VF10(10)
  VF10(11) VF10(12) VF10(13) VF10(14) VF10(15) VF10(16)
  VF1(170) VF1(171) VF1(172) VF1(173) VF1(174) VF1(175) VF1(176)
  virtual void ResetInventory(bool abLeveledOnly);
  char refrData[0xb8 - 0x20];
  TESObjectCELL *pParentCell;
};

class Actor : public TESObjectREFR {};

struct ResetContainerFunctor {};

class TESObjectCELL {
public:
  char cellData[0x44];
  unsigned char cCellState;
  bool IsAttached() const { return cCellState == 8; }
  int FUN_1405402d0(ResetContainerFunctor &arFunctor);
};

struct GridCell {
  TESObjectCELL *pCell;
};

class GridCellArray {
public:
  char gridData[0x10];
  unsigned uiDimension;
  GridCell *Get(unsigned aiX, unsigned aiY) const;
};

class TES {
public:
  char tesData[0x18];
  GridCellArray *pGridCellArray;
  char moreData[0x58 - 0x20];
  TESObjectCELL *pInteriorCell;
  TESObjectCELL *GetSkyCell() const;
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
  template <class F> __forceinline void ForEachCell(F &arFunctor) {
    if (pInteriorCell) {
      pInteriorCell->FUN_1405402d0(arFunctor);
    } else {
      GridCellArray *pGrid = pGridCellArray;
      int eResult = 1;
      for (unsigned x = 0; x < pGrid->uiDimension && eResult == 1; ++x) {
        for (unsigned y = 0; y < pGrid->uiDimension && eResult == 1; ++y) {
          TESObjectCELL *pCell = pGrid->Get(x, y)->pCell;
          if (pCell && pCell->IsAttached())
            eResult = pCell->FUN_1405402d0(arFunctor);
        }
      }
      if (eResult == 1) {
        TESObjectCELL *pSkyCell = GetSkyCell();
        if (pSkyCell && pSkyCell->IsAttached())
          pSkyCell->FUN_1405402d0(arFunctor);
      }
    }
  }
};

class ModelLoader {
public:
  void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
};

extern TES *DAT_145aa4288;
extern ModelLoader *DAT_1458cee90;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...);
  static bool ResetContainer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x14052adf0
bool Script::ResetContainer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                            TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                            ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  ResetContainerFunctor resetfunc;
  int iall = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &iall))
    return false;
  if (iall == 1) {
    DAT_145aa4288->ForEachCell(resetfunc);
  } else if (apRefObject) {
    apRefObject->ResetInventory(false);
    Actor *pActor = apRefObject->formType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor && DAT_145aa4288->IsCellLoaded(apRefObject->pParentCell, false))
      DAT_1458cee90->QueueReference(apRefObject, IO_TASK_PRIORITY_DEFAULT, false);
  }
  return true;
}
}   // namespace f4m_14052adf0
#pragma pop_macro("VF1")
#pragma pop_macro("VF10")

// @f4 0x14052af90
namespace f4m_14052af90 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSScene;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSceneForDebug", opcode 0x29a; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its scene argument; this build does nothing further with it.
bool Cmd_SetSceneForDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSScene* scene = NULL;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &scene);
    return true;
}
}   // namespace f4m_14052af90

// @f4 0x14052aff0
namespace f4m_14052aff0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESWorldSpace;


class DoorTeleportData
{
public:
    const NiPoint3& GetTeleportPosition();
    TESWorldSpace* GetTeleportWorldSpace();
};

struct OBJ_REFR
{
    NiPoint3 angle;
    float fAnglePad;
    NiPoint3 location;
    float fLocationPad;
    void* pObjectReference;
};

class TESObjectREFR
{
public:
    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldspace();

    char pad0[0xc0];
    OBJ_REFR data;
};

class TES
{
public:
    void PreloadWorld(TESWorldSpace* pWorld, int iX, int iY, bool bImmediate);
};

extern TES* DAT_145aa4288;

class Script
{
public:
    static bool PreloadExterior(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

inline int GetCellCoord(float fValue)
{
    float fWhole = (float)(int)fValue;
    return (int)(fValue - fWhole >= 0.0f ? fWhole : fWhole - 1.0f) >> 12;
}

bool Script::PreloadExterior(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                             TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                             ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    if (apRefObject)
    {
        TESWorldSpace* pWorld;
        int iX;
        int iY;
        DoorTeleportData* pTeleport = apRefObject->GetTeleport();
        if (pTeleport && (pWorld = pTeleport->GetTeleportWorldSpace()) != 0)
        {
            iX = GetCellCoord(pTeleport->GetTeleportPosition().x);
            iY = GetCellCoord(pTeleport->GetTeleportPosition().y);
        }
        else
        {
            pWorld = apRefObject->GetWorldspace();
            iX = GetCellCoord(apRefObject->data.location.x);
            iY = GetCellCoord(apRefObject->data.location.y);
        }
        if (pWorld)
            DAT_145aa4288->PreloadWorld(pWorld, iX, iY, false);
    }
    return true;
}
}   // namespace f4m_14052aff0
