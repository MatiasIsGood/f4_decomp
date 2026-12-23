// src/f4staging/f4blk_1404c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1404c9020
namespace f4m_1404c9020 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    float FUN_14047e5f0();              // the health of the item as a fraction
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetItemHealthPercent, condition function)
bool Cmd_GetItemHealthPercent_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        const float health = params.m_actionRef->FUN_14047e5f0();
        result = health;
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("GetItemHealthPercent >> %0.2f", health);
    }
    return true;
}
}   // namespace f4m_1404c9020

// @f4 0x1404c9090
namespace f4m_1404c9090 {
struct ObjectReference;
struct ItemForm;
struct Inventory;
struct ScriptLog;

struct ScriptTarget
{
    ObjectReference* reference;
};

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLog* DAT_1458e0ae0;

ItemForm* FUN_140152c90(uint32_t formId);
Inventory* FUN_1404011f0(ObjectReference* reference);
uint32_t FUN_1403fb480(ObjectReference* reference, ItemForm* item);
void FUN_141262e90(ScriptLog* log, const char* format, ...);

bool FUN_1404c9090(const ScriptTarget* target, const void* arguments, const void* scriptContext, float* result)
{
    *result = 0.0f;
    ItemForm* gold = FUN_140152c90(0x0f);
    if (target->reference && gold && FUN_1404011f0(target->reference))
    {
        const uint32_t goldCount = FUN_1403fb480(target->reference, gold);
        *result = static_cast<float>(goldCount);
    }

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetGold >> %0.2f", static_cast<double>(*result));
    return true;
}
}   // namespace f4m_1404c9090

// @f4 0x1404c9140
namespace f4m_1404c9140 {
class Actor;

// stand-in: ActorState (only the sit/sleep state query is used here)
class ActorState {
public:
    virtual ~ActorState();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual int32_t GetSitSleepState();             // 120
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the actor state is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x128 - 0x20];
    ActorState m_actorState;            // 128
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSleeping, condition function)
bool Cmd_GetSleeping_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            switch (actor->m_actorState.GetSitSleepState()) {
            case 5:
            case 6:
                result = 2.0f;
                break;
            case 7:
                result = 3.0f;
                break;
            case 8:
                result = 4.0f;
                break;
            default:
                result = 0;
                break;
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetSleeping >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9140

// @f4 0x1404c9200
namespace f4m_1404c9200 {
class Actor;

// stand-in: ActorState (only the sit/sleep state query is used here)
class ActorState {
public:
    virtual ~ActorState();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual int32_t GetSitSleepState();             // 120
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the actor state is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x128 - 0x20];
    ActorState m_actorState;            // 128
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSitting, condition function)
bool Cmd_GetSitting_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            switch (actor->m_actorState.GetSitSleepState()) {
            case 1:
            case 2:
                result = 2.0f;
                break;
            case 3:
                result = 3.0f;
                break;
            case 4:
                result = 4.0f;
                break;
            default:
                result = 0;
                break;
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetSitting >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9200

// @f4 0x1404c92c0
namespace f4m_1404c92c0 {
// addr: 0x1404c92c0
// src: PC_PDB_2019 0x1404c92c0
// src: public symbol name, PC_PDB_2019 0x1404c92c0
// Script::IsCurrentFurnitureRefConditionFunction(arData, apParam1, apParam2, afReturnValue)

struct HandleRefObject_1404c92c0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct Reference_1404c92c0
{
    char pad00[0x20];
    HandleRefObject_1404c92c0 handleRefObject;   // 0x20
};

struct SmartPtr_1404c92c0;
bool FUN_14000ac90(const uint32_t* handle, SmartPtr_1404c92c0& out) throw();
uint32_t* FUN_140e75370(void* process, uint32_t* out) throw();

struct SmartPtr_1404c92c0
{
    Reference_1404c92c0* ptr;
    SmartPtr_1404c92c0() {}
    SmartPtr_1404c92c0& Lookup(const uint32_t* handle)
    {
        ptr = 0;
        FUN_14000ac90(handle, *this);
        return *this;
    }
    ~SmartPtr_1404c92c0()
    {
        if (ptr) {
            HandleRefObject_1404c92c0* o = &ptr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

struct Form_1404c92c0
{
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

struct Actor_1404c92c0 : Form_1404c92c0
{
    char pad1b[0x300 - 0x1b];
    void* pCurrentProcess;  // 0x300
};

inline Actor_1404c92c0* AsActor_1404c92c0(Form_1404c92c0* form)
{
    return form->formType == 0x41 ? (Actor_1404c92c0*)form : 0;
}

struct ConditionCheckParams_1404c92c0
{
    Form_1404c92c0* pActionRef;
};

struct ConsoleLog_1404c92c0
{
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog_1404c92c0* DAT_1458e0ae0;

struct Script_1404c92c0
{
    static bool FUN_1404c92c0(ConditionCheckParams_1404c92c0& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool Script_1404c92c0::FUN_1404c92c0(ConditionCheckParams_1404c92c0& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    uint32_t handle;
    afReturnValue = 0.0f;
    Actor_1404c92c0* actor = (arData.pActionRef ? AsActor_1404c92c0(arData.pActionRef) : 0);
    if (actor && (void*)SmartPtr_1404c92c0().Lookup(FUN_140e75370(actor->pCurrentProcess, &handle)).ptr == apParam1)
        afReturnValue = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsCurrentFurnitureRef>> %0.2f", afReturnValue);
    return true;
}
}   // namespace f4m_1404c92c0

// @f4 0x1404c93c0
namespace f4m_1404c93c0 {
// src: reasoned name for portions of the object layout whose members are unmapped.
template <size_t Words>
struct UnmappedLayout {
    uint64_t word;
    UnmappedLayout<Words - 1> remaining;
};

template <>
struct UnmappedLayout<1> {
    uint64_t word;
};

// src: RTTI and modding community.
enum FormType : uint8_t {
    kFurniture = 0x2A,
    kTerminal = 0x37,
    kActorReference = 0x41,
    kFormList = 0x5E
};

// src: RTTI and modding community.
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI and modding community.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    static const long kRefCountMask = 0x3FF;

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI and modding community.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    UnmappedLayout<22> unmappedReferenceData;
    TESForm* baseObject;
};

// src: RTTI.
class AIProcess;

// src: RTTI and modding community.
class Actor : public TESObjectREFR {
public:
    UnmappedLayout<67> unmappedActorData;
    AIProcess* currentProcess;
};

// src: modding community, reference handle and its resolved object.
struct ObjectRefHandle {
    uint32_t handle;
};

extern "C" ObjectRefHandle* FUN_140e75370(AIProcess* process, ObjectRefHandle& handle);
extern "C" bool FUN_14000ac90(const ObjectRefHandle* handle, TESObjectREFR*& reference);
extern "C" int FUN_1404b07c0(const TESForm* list, const TESForm* form);
void FUN_141262e90(void* log, const char* format, ...);

extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

// src: reasoned name for the subject of a condition.
struct ConditionCheckParams {
    TESObjectREFR* actionRef;
};

// src: reasoned name for the owner of a resolved furniture reference.
class FurnitureReference {
public:
    explicit FurnitureReference(TESObjectREFR* reference) : object(reference) {}

    ~FurnitureReference()
    {
        if (object) {
            object->DecRef();
        }
    }

private:
    FurnitureReference(const FurnitureReference&);
    FurnitureReference& operator=(const FurnitureReference&);

    TESObjectREFR* object;
};

// src: STRING "IsCurrentFurnitureObj>> %0.2f"
bool IsCurrentFurnitureObj(const ConditionCheckParams& context, const void* argument, const void*, float* result)
{
    *result = 0.0f;
    const TESForm* furniture = static_cast<const TESForm*>(argument);
    if (context.actionRef) {
        TESObjectREFR* subjectRef = context.actionRef;
        Actor* actor = subjectRef->formType == kActorReference ? static_cast<Actor*>(subjectRef) : nullptr;
        if (actor && actor->currentProcess && furniture) {
            ObjectRefHandle handle;
            ObjectRefHandle* currentFurniture = FUN_140e75370(actor->currentProcess, handle);
            TESObjectREFR* resolvedFurniture = nullptr;
            FUN_14000ac90(currentFurniture, resolvedFurniture);
            TESObjectREFR* reference = resolvedFurniture;
            FurnitureReference owner(reference);
            if (reference) {
                switch (furniture->formType) {
                case kFurniture:
                case kTerminal:
                    if (reference->baseObject != furniture) {
                        break;
                    }
                    *result = 1.0f;
                    break;
                case kFormList:
                    if (FUN_1404b07c0(furniture, reference->baseObject) < 0) {
                        break;
                    }
                    *result = 1.0f;
                    break;
                }
            }
        }
    }

    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "IsCurrentFurnitureObj>> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404c93c0

// @f4 0x1404c9600
namespace f4m_1404c9600 {
class Actor;

// stand-in: TESObjectREFR (only the form fields are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool GetTalkedToPC() const { return (m_formFlags >> 6) & 1; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 6 on actors: talked to the player)
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;                 // 1a
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetTalkedToPC, condition function)
bool Cmd_GetTalkedToPC_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : (Actor*)param1;
    if (actor && actor->GetTalkedToPC())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetTalkedToPC >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9600

// @f4 0x1404c9810
namespace f4m_1404c9810 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the script virtual machine
class GameVM;

GameVM* FUN_140158810();                // the game's script virtual machine
bool FUN_1404da9a0(TESObjectREFR* ref, void* quest, void* scriptName, GameVM* vm, void** found);   // whether a reference has a script attached

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
    uint8_t pad08[0x10 - 0x08];
    void* m_quest;                      // 10
};


// src: string in the executable (console command table: HasVMScript, condition function)
bool Cmd_HasVMScript_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && param1) {
        void* found;
        result = FUN_1404da9a0(params.m_actionRef, params.m_quest, param1, FUN_140158810(), &found) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404c9810

// @f4 0x1404c9890
namespace f4m_1404c9890 {
uint64_t FUN_1404da9a0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t FUN_1404c9890(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value2 == 0) {
        return 1;
    }
    if (arg2 == 0) {
        return 1;
    }
    if (arg3 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_1404da9a0(value2, value3, arg2, arg3, arg4);
    return 1;
}
}   // namespace f4m_1404c9890

// @f4 0x1404c98e0
namespace f4m_1404c98e0 {
class TESObjectREFR;

// stand-in: TESQuest (only the fields used here)
class TESQuest {
public:
    bool IsRunning() const { return (m_questFlags & 1) != 0; }
    bool IsStopping() const { return (m_questFlags >> 7) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_questFlags;              // f4 (bit 0: running, bit 7: stopping)
    uint8_t padF6[0x2d0 - 0xf6];
    void* m_startingTask;               // 2d0 (set while the quest is still starting)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetQuestRunning, condition function)
bool Cmd_GetQuestRunning_Eval(ConditionCheckParams& params, TESQuest* quest, void* param2, float& result)
{
    result = 0;
    if (quest && quest->IsRunning() && !quest->IsStopping() && !quest->m_startingTask)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetQuestRunning >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c98e0

// @f4 0x1404c9970
namespace f4m_1404c9970 {
// Condition function: 1 when the quest is completed. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4, F4SE and the code.
class TESObjectREFR;

class TESQuest
{
public:
    bool IsCompleted() const { return ((flags >> 1) & 1) != 0; }   // src: F4SE GameForms.h

    unsigned char unknown000[0xF4];
    uint16_t flags;                      // src: F4SE GameForms.h
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag

bool FUN_1404c9970(ConditionCheckParams& data, TESQuest* quest, void* otherParameter, float& result)
{
    result = 0.0f;
    if (quest && quest->IsCompleted())
        result = 1.0f;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetQuestCompleted >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9970

// @f4 0x1404c99e0
namespace f4m_1404c99e0 {
struct Condition;
struct Quest;
struct ConditionArguments;
struct ScriptLogger;

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLogger* DAT_1458e0ae0;

uint32_t FUN_1405d76d0(const Quest* quest);
void FUN_141262e90(ScriptLogger* logger, const char* format, ...);

bool FUN_1404c99e0(const Condition* condition, const Quest* quest,
                   const ConditionArguments* arguments, void* result)
{
    const float zero = 0.0f;
    memcpy(result, &zero, sizeof(zero));
    if (quest)
    {
        const float stage = static_cast<float>(FUN_1405d76d0(quest));
        memcpy(result, &stage, sizeof(stage));
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetStage >> %0.2f", *static_cast<float*>(result));
    return true;
}
}   // namespace f4m_1404c99e0

// @f4 0x1404c9a60
namespace f4m_1404c9a60 {
// Condition function: 1 when the quest's stage given as the second parameter is done. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESObjectREFR;
class TESQuest;

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
bool FUN_1405d7370(TESQuest* quest, uint16_t stage);

bool FUN_1404c9a60(ConditionCheckParams& data, TESQuest* quest, uint16_t stage, float& result)
{
    result = 0.0f;
    if (quest && FUN_1405d7370(quest, stage))
        result = 1.0f;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetStageDone >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9a60

// @f4 0x1404c9ae0
namespace f4m_1404c9ae0 {
class Actor;
class TESFaction;

// stand-in: the engine's dynamic array (only iteration is used here)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() { return size ? (T*)data : 0; }
    T* end() { return size ? (T*)data + size : 0; }
};

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESFaction* AsFaction() { return m_formType == 0x0e ? (TESFaction*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

class TESFaction : public TESForm {};

// a faction an actor base belongs to, with its rank
struct FACTION_RANK {
    TESFaction* m_faction;              // 00
    int8_t m_rank;                      // 08
};

// stand-in: TESActorBaseData (only the faction list is used here)
class TESActorBaseData {
public:
    int8_t FUN_140149a80(TESFaction* faction, bool isPlayer);   // the rank in a faction, -1 when not a member

    uint8_t pad00[0x50];
    BSTArray<FACTION_RANK> m_factions;  // 50
};

// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor's base object
};

extern Actor* DAT_145aa4388;                        // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetFactionRankDifference, condition function)
bool Cmd_GetFactionRankDifference_Eval(ConditionCheckParams& params, TESForm* form, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    Actor* other = (Actor*)param2;
    if (!actor || !other)
        return true;
    TESNPC* actorBase = actor->FUN_140d702a0();
    TESNPC* otherBase = other->FUN_140d702a0();
    TESFaction* faction = form ? form->AsFaction() : 0;
    if (actorBase && otherBase && faction) {
        const int actorRank = actorBase->m_actorData.FUN_140149a80(faction, actor == DAT_145aa4388);
        const int otherRank = otherBase->m_actorData.FUN_140149a80(faction, other == DAT_145aa4388);
        if (actorRank != -1 && otherRank != -1)
            result = (float)(actorRank - otherRank);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetFactionRankDifference >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9ae0

// @f4 0x1404c9c20
namespace f4m_1404c9c20 {
// stand-in: TESPackage (only the package type is used here)
struct TESPackage {
    uint8_t pad00[0x24];
    uint8_t m_packageType;              // 24 (0x15: alarm)
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESPackage* FUN_140da8e60();        // the package the actor runs now
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetAlarmed, condition function)
bool Cmd_GetAlarmed_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->FUN_140da8e60() && actor->FUN_140da8e60()->m_packageType == 0x15)
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetAlarmed >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9c20

// @f4 0x1404c9cc0
namespace f4m_1404c9cc0 {
// Condition function GetIsPleasant: how pleasant the current sky is (blending the current and outgoing weathers
// by the transition).  src: string in the executable ("GetIsPleasant >> %0.2f")

extern __declspec(thread) bool DAT_146a8c830;

struct TESWeather
{
	bool IsPleasant() const { return (weatherFlags & 1) != 0; }

	uint8_t unk000[0xA77];
	uint8_t weatherFlags;  // A77
};

struct Sky
{
	uint64_t    unk000;          // 000
	uint64_t    unk008;          // 008
	uint64_t    unk010;          // 010
	uint64_t    unk018;          // 018
	uint64_t    unk020;          // 020
	uint64_t    unk028;          // 028
	uint64_t    unk030;          // 030
	uint64_t    unk038;          // 038
	uint64_t    unk040;          // 040
	TESWeather* currentWeather;  // 048
	TESWeather* lastWeather;     // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	float       transition;      // 360
};

Sky* FUN_140128cb0();  // Sky singleton

struct ConsoleLog
{
	void FUN_141262e90(const char* a_format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

bool FUN_1404c9cc0(void* a_subject, void* a_param1, void* a_param2, float* a_result)
{
	Sky* sky = FUN_140128cb0();
	*a_result = (sky->currentWeather && sky->currentWeather->IsPleasant()) ? sky->transition : 0.0f;
	*a_result += (sky->lastWeather && sky->lastWeather->IsPleasant()) ? 1.0f - sky->transition : 0.0f;
	if (DAT_146a8c830)
		DAT_1458e0ae0->FUN_141262e90("GetIsPleasant >> %0.2f", *a_result);
	return true;
}
}   // namespace f4m_1404c9cc0

// @f4 0x1404c9d70
namespace f4m_1404c9d70 {
class TESObjectREFR;

// stand-in: TESWeather (only the flags are used here)
class TESWeather {
public:
    bool IsCloudy() const { return (m_weatherFlags & 2) != 0; }

    uint8_t pad00[0xa77];
    uint8_t m_weatherFlags;             // a77 (bit 1: cloudy)
};

// stand-in: Sky (only the weathers are used here)
class Sky {
public:
    static Sky* FUN_140128cb0();        // the singleton

    uint8_t pad00[0x48];
    TESWeather* m_currentWeather;       // 48
    TESWeather* m_lastWeather;          // 50
    uint8_t pad58[0x360 - 0x58];
    float m_weatherTransition;          // 360 (0: last weather, 1: current weather)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCloudy, condition function)
bool Cmd_IsCloudy_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Sky* sky = Sky::FUN_140128cb0();
    result = sky->m_currentWeather && sky->m_currentWeather->IsCloudy() ? sky->m_weatherTransition : 0.0f;
    result = (sky->m_lastWeather && sky->m_lastWeather->IsCloudy() ? 1.0f - sky->m_weatherTransition : 0.0f) + result;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsCloudy >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9d70

// @f4 0x1404c9e20
namespace f4m_1404c9e20 {
// stand-in: Sky (the weather and sky of the current worldspace)
class Sky {
public:
    bool FUN_1404de550();               // whether it is raining
};

Sky* FUN_140128cb0();                   // the sky singleton

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsRaining, condition function)
bool Cmd_IsRaining_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140128cb0()->FUN_1404de550() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsRaining >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9e20

// @f4 0x1404c9ea0
namespace f4m_1404c9ea0 {
// stand-in: Sky (the weather and sky of the current worldspace)
class Sky {
public:
    bool FUN_1404de670();               // whether it is snowing
};

Sky* FUN_140128cb0();                   // the sky singleton

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSnowing, condition function)
bool Cmd_IsSnowing_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = FUN_140128cb0()->FUN_1404de670() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsSnowing >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c9ea0

// @f4 0x1404c9f20
namespace f4m_1404c9f20 {
struct ConsoleLog_1404c9f20;

extern ConsoleLog_1404c9f20* DAT_1458e0ae0;

void FUN_141262e90(ConsoleLog_1404c9f20* log, const char* format, ...);

extern __declspec(thread) bool DAT_146a8c830; // set while console functions should echo their results

struct Weather_1404c9f20
{
    uint8_t unk000[0x31C];
    float   windSpeed; // 0x31C
};

// src: modding community (Sky singleton)
struct Sky_1404c9f20
{
    uint8_t            unk00[0x98];
    Weather_1404c9f20* currentWeather; // 0x98
};

extern Sky_1404c9f20* DAT_145aa4288;

// Console function GetWindSpeed: the current weather's wind speed.  src: STRING "GetWindSpeed >> %0.2f"
bool FUN_1404c9f20(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    if (DAT_145aa4288 && DAT_145aa4288->currentWeather)
    {
        *result = DAT_145aa4288->currentWeather->windSpeed;
        if (DAT_146a8c830)
        {
            FUN_141262e90(DAT_1458e0ae0, "GetWindSpeed >> %0.2f", *result);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1404c9f20

// @f4 0x1404c9fa0
namespace f4m_1404c9fa0 {
// The debug-log flag in the module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) unsigned char DAT_146a8c830;

// The log sink.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// Returns the weather object for the arguments.  src: reasoned name
extern "C" void* FUN_140128cb0(void* a1, void* a2, void* a3);

// Logs a formatted message.  src: reasoned name
extern "C" void FUN_141262e90(void* aLog, const char* aFormat, ...);

// Reports the current weather percentage.
// src: reasoned name
bool FUN_1404c9fa0(void* a1, void* a2, void* a3, float* aResult)
{
    void* weather = FUN_140128cb0(a1, a2, a3);
    float value = *(float*)((char*)weather + 0x360);
    *aResult = value;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetCurrentWeatherPercent >> %0.2f", value);

    return true;
}
}   // namespace f4m_1404c9fa0
