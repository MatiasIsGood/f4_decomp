// src/f4staging/f4blk_1404d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1404d3030
namespace f4m_1404d3030 {
class Actor;
class BGSEquipSlot;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

int16_t FUN_14013f770(TESForm* item);              // the item type a condition reports for a form

// stand-in: TBO_InstanceData (reference counted)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BSTSmartPointer<TBO_InstanceData>
struct InstanceDataPointer {
    ~InstanceDataPointer()
    {
        TBO_InstanceData* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->m_refCount) == 0)
            delete ptr;
    }

    TBO_InstanceData* m_ptr;
};

// stand-in: BGSObjectInstance (an object and its instance data)
struct BGSObjectInstance {
    TESForm* m_object;                  // 00
    InstanceDataPointer m_instanceData; // 08
};

// stand-in: AIProcess (only the equipped item query is used here)
class AIProcess {
public:
    BGSObjectInstance FUN_140e2bf70(BGSEquipSlot* slot);  // the item equipped in a slot
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    BGSEquipSlot* FUN_140e11710(uint32_t hand);     // the equip slot of a hand

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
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

// src: string in the executable (console command table: GetEquippedItemType, condition function)
bool Cmd_GetEquippedItemType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const uint32_t hand = (uint32_t)(uintptr_t)param1;
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    if (!actor || !actor->m_currentProcess)
        return true;
    TESForm* item = actor->m_currentProcess->FUN_140e2bf70(actor->FUN_140e11710(hand)).m_object;
    result = FUN_14013f770(item);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("%s hand item type >> %d", hand == 0 ? "Left" : "Right", (int)result);
    return true;
}
}   // namespace f4m_1404d3030

// @f4 0x1404d3130
namespace f4m_1404d3130 {
// Condition function: the relationship rank between the subject actor and another reference, read from the rank
// table by the index of their relationship. With console output on, it logs the rank and its name.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class TESNPC;

class TESObjectREFR : public TESForm
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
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
extern int DAT_143714428[];                            // the rank of each relationship index
extern const char* DAT_1437144a0[];                    // and its name
TESNPC* FUN_140d702a0(TESObjectREFR* reference);
int FUN_140588c20(TESNPC* npc, TESNPC* other);

// The reference as an actor, or null when it is none or not an actor (form type 0x41, ACHR).
static inline Actor* AsActor(TESObjectREFR* reference)
{
    if (!reference)
        return 0;
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

bool FUN_1404d3130(ConditionCheckParams& data, TESObjectREFR* other, void* otherParameter, float& result)
{
    Actor* actor = AsActor(data.actionRef);
    if (actor)
    {
        TESNPC* npc = FUN_140d702a0(actor);
        if (other)
        {
            int index = FUN_140588c20(npc, FUN_140d702a0(other));
            result = static_cast<float>(DAT_143714428[index]);
            if (DAT_146a8c830)
                ConsoleLog::GetSingleton()->FUN_141262e90("Relations Rank Is >> (%.0f) %s", result, DAT_1437144a0[index]);
        }
    }
    return true;
}
}   // namespace f4m_1404d3130

// @f4 0x1404d33c0
namespace f4m_1404d33c0 {
class Actor;
class BGSScene;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSScene
class BGSScene : public TESForm {
};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    virtual void vf1D8(); virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0();
    virtual void vf1F8(); virtual void vf200(); virtual void vf208(); virtual void vf210();
    virtual void vf218(); virtual void vf220(); virtual void vf228(); virtual void vf230();
    virtual void vf238(); virtual void vf240(); virtual void vf248(); virtual void vf250();
    virtual void vf258(); virtual void vf260(); virtual void vf268(); virtual void vf270();
    virtual void vf278(); virtual void vf280(); virtual void vf288(); virtual void vf290();
    virtual void vf298(); virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0();
    virtual void vf2B8(); virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0();
    virtual void vf2D8();
    virtual BGSScene* vf2E0();          // the scene the reference plays in

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
};

// stand-in: Actor
class Actor : public TESObjectREFR {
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

// src: string in the executable (console command table: IsInScene, condition function)
bool Cmd_IsInScene_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef->AsActor();
    if (actor && actor->vf2E0()) {
        result = 1.0f;
        if (DAT_146a8c830) {
            BGSScene* scene = actor->vf2E0();
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("Actor %s is in scene %s.", actor->GetFormEditorID(), scene->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404d33c0

// @f4 0x1404d3480
namespace f4m_1404d3480 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

class BGSLocationRefType;

// stand-in: BGSLocation
class BGSLocation {
public:
    uint32_t FUN_14037ff60(BGSLocationRefType* refType, uint32_t flags, bool dead, void* filter, bool checkChildren);  // how many references of a type in the location are dead or alive
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetRefTypeDeadCount, condition function)
bool Cmd_GetRefTypeDeadCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1 && param2) {
        result = (float)((BGSLocation*)param1)->FUN_14037ff60((BGSLocationRefType*)param2, 0, true, 0, true);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Loc Dead Count >> %.0f", result);
    }
    return true;
}
}   // namespace f4m_1404d3480

// @f4 0x1404d3510
namespace f4m_1404d3510 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

class BGSLocationRefType;

// stand-in: BGSLocation
class BGSLocation {
public:
    uint32_t FUN_14037ff60(BGSLocationRefType* refType, uint32_t flags, bool dead, void* filter, bool checkChildren);  // how many references of a type in the location are dead or alive
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetRefTypeAliveCount, condition function)
bool Cmd_GetRefTypeAliveCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1 && param2) {
        result = (float)((BGSLocation*)param1)->FUN_14037ff60((BGSLocationRefType*)param2, 0, false, 0, true);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Loc Alive Count >> %.0f", result);
    }
    return true;
}
}   // namespace f4m_1404d3510

// @f4 0x1404d35a0
namespace f4m_1404d35a0 {
// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
};

// stand-in: ExtraDataList
class ExtraDataList {
public:
    ObjectRefHandle FUN_14008b660();    // the handle of the container the reference is in
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle FUN_140411410();    // the handle of this reference

    uint8_t pad000[0x100];
    ExtraDataList* m_extraList;         // 100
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

// src: string in the executable (console command table: GetInContainer, condition function)
bool Cmd_GetInContainer_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESObjectREFR* container = (TESObjectREFR*)param1;
    if (params.m_actionRef && container) {
        ExtraDataList* extraList = params.m_actionRef->m_extraList;
        if (extraList->FUN_14008b660() == container->FUN_140411410())
            result = 1.0f;
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("In Container >> %.0f", result);
    }
    return true;
}
}   // namespace f4m_1404d35a0

// @f4 0x1404d3650
namespace f4m_1404d3650 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: BGSLocation (only the fields used here)
struct BGSLocation {
    uint8_t pad00[0x108];
    volatile int32_t m_loadedCount;    // 108 (changed with interlocked ops)
    uint8_t pad10C[0x134 - 0x10c];
    bool m_cleared;                     // 134
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLocationLoaded, condition function)
bool Cmd_IsLocationLoaded_Eval(ConditionCheckParams& params, BGSLocation* location, void* param2, float& result)
{
    result = 0;
    if (location) {
        if (location->m_loadedCount > 0)
            result = 1.0f;
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Location Loaded >> %.0f", result);
    }
    return true;
}
}   // namespace f4m_1404d3650

// @f4 0x1404d36c0
namespace f4m_1404d36c0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x108];
    volatile int32_t m_loadedCount;     // 108
};

class BGSBaseAlias;

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* FUN_1405dd0a0(BGSBaseAlias* alias);   // the location a location alias of the quest is filled with
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest the running condition belongs to

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLocationAliasLoaded, condition function)
bool Cmd_IsLocationAliasLoaded_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_146a8c850) {
        BGSLocation* location = DAT_146a8c850->FUN_1405dd0a0((BGSBaseAlias*)param1);
        if (location) {
            if (location->m_loadedCount > 0)
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("Location Loaded >> %.0f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d36c0

// @f4 0x1404d3750
namespace f4m_1404d3750 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: BGSLocation (only the fields used here)
struct BGSLocation {
    uint8_t pad00[0x108];
    int32_t m_loadedCount;              // 108
    uint8_t pad10C[0x134 - 0x10c];
    bool m_cleared;                     // 134
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLocationCleared, condition function)
bool Cmd_GetLocationCleared_Eval(ConditionCheckParams& params, BGSLocation* location, void* param2, float& result)
{
    result = 0;
    if (location) {
        if (location->m_cleared)
            result = 1.0f;
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Location Cleared >> %.0f", result);
    }
    return true;
}
}   // namespace f4m_1404d3750

// @f4 0x1404d37c0
namespace f4m_1404d37c0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x134];
    bool m_cleared;                     // 134
};

class BGSBaseAlias;

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* FUN_1405dd0a0(BGSBaseAlias* alias);   // the location a location alias of the quest is filled with
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest the running condition belongs to

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLocationAliasCleared, condition function)
bool Cmd_GetLocationAliasCleared_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_146a8c850) {
        BGSLocation* location = DAT_146a8c850->FUN_1405dd0a0((BGSBaseAlias*)param1);
        if (location) {
            if (location->m_cleared)
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("Location Cleared >> %.0f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d37c0

// @f4 0x1404d3850
namespace f4m_1404d3850 {
class TESObjectREFR;
class TESForm;
class BGSKeyword;
class BGSLocationRefType;

// stand-in: BGSLocation
class BGSLocation {
public:
    uint32_t FUN_14037ff60(BGSLocationRefType* refType, BGSKeyword* keyword, bool dead, TESForm* filter, bool arg5);
                                        // counts the references of a type in the location
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* FUN_1405dd0a0(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest the condition runs for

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

// src: string in the executable (console command table: GetLocationAliasRefTypeDeadCount, condition function)
bool Cmd_GetLocationAliasRefTypeDeadCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESQuest* quest = DAT_146a8c850;
    if (quest) {
        BGSLocation* location = quest->FUN_1405dd0a0((uint32_t)(uintptr_t)param1);
        BGSLocationRefType* refType = (BGSLocationRefType*)param2;
        if (location && refType) {
            result = (float)location->FUN_14037ff60(refType, 0, true, 0, true);
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("Loc Dead Count >> %.0f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d3850

// @f4 0x1404d3910
namespace f4m_1404d3910 {
class TESObjectREFR;
class TESForm;
class BGSKeyword;
class BGSLocationRefType;

// stand-in: BGSLocation
class BGSLocation {
public:
    uint32_t FUN_14037ff60(BGSLocationRefType* refType, BGSKeyword* keyword, bool dead, TESForm* filter, bool arg5);
                                        // counts the references of a type in the location
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* FUN_1405dd0a0(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest the condition runs for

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

// src: string in the executable (console command table: GetLocationAliasRefTypeAliveCount, condition function)
bool Cmd_GetLocationAliasRefTypeAliveCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESQuest* quest = DAT_146a8c850;
    if (quest) {
        BGSLocation* location = quest->FUN_1405dd0a0((uint32_t)(uintptr_t)param1);
        BGSLocationRefType* refType = (BGSLocationRefType*)param2;
        if (location && refType) {
            result = (float)location->FUN_14037ff60(refType, 0, false, 0, true);
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("Loc Alive Count >> %.0f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d3910

// @f4 0x1404d39d0
namespace f4m_1404d39d0 {
// Condition function: 1 when the subject is in dialogue with the player. An actor answers from its own state; a
// talking activator is in dialogue when it is the current speaker. With console output on, it logs the answer.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    // GetFormEditorID (src: CommonLibF4 TESForms.h, slot 3A); the slots before it are named by offset.
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual const char* GetFormEditorID() const;

    unsigned char unknown008[0x12];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
    unsigned char unknown01B[0x5];
};

class Actor;

class TESObjectREFR : public TESForm
{
public:
    unsigned char unknown020[0xC0];
    Actor* AsActor();

    TESForm* objectReference;            // data.objectReference (src: CommonLibF4 TESObjectREFRs.h)
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
public:
    bool IsInDialogueWithPlayer() const { return ((flags >> 3) & 1) != 0; }

    unsigned char unknown0E8[0x358];
    uint32_t flags;
};

// The reference as an actor, or null when it is not one (form type 0x41, ACHR).
inline Actor* TESObjectREFR::AsActor() { return formType == 0x41 ? static_cast<Actor*>(this) : 0; }

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

// src: RTTI (MenuTopicManager); its singleton is DAT_1458ceb30 (KillSDM of MenuTopicManagerSDM clears it).
class MenuTopicManager
{
public:
    unsigned char unknown000[0x14];
    uint32_t speakerHandle;
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern MenuTopicManager* DAT_1458ceb30;
extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
uint32_t* FUN_140411410(TESObjectREFR* reference, uint32_t* handle);

bool FUN_1404d39d0(ConditionCheckParams& data, void* parameter2, void* parameter1, float& result)
{
    result = 0.0f;
    Actor* actor = data.actionRef->AsActor();
    if (actor)
    {
        if (actor->IsInDialogueWithPlayer())
        {
            result = 1.0f;
            if (DAT_146a8c830)
                ConsoleLog::GetSingleton()->FUN_141262e90("Actor %s is in dialogue state with player.", actor->GetFormEditorID());
        }
        else if (DAT_146a8c830)
        {
            ConsoleLog::GetSingleton()->FUN_141262e90("Actor %s is not in dialogue state with player.",
                          actor->GetFormEditorID());
        }
    }
    else if (data.actionRef->objectReference->formType == 0x1C)
    {
        uint32_t speaker = DAT_1458ceb30->speakerHandle;
        uint32_t handle;
        if (speaker == *FUN_140411410(data.actionRef, &handle))
        {
            result = 1.0f;
            if (DAT_146a8c830)
            {
                ConsoleLog::GetSingleton()->FUN_141262e90("Reference %s is in dialogue state with player.",
                              data.actionRef->GetFormEditorID());
            }
        }
        else if (DAT_146a8c830)
        {
            ConsoleLog::GetSingleton()->FUN_141262e90("Reference %s is not in dialogue state with player.",
                          data.actionRef->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404d39d0

// @f4 0x1404d3d20
namespace f4m_1404d3d20 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: PlayerCamera
class PlayerCamera {
public:
    bool FUN_14124e7f0(uint32_t state);     // whether the camera is in a state
};

extern PlayerCamera* DAT_1458ceb28;     // the player camera singleton

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInDialogueCamera, condition function)
bool Cmd_IsInDialogueCamera_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_1458ceb28->FUN_14124e7f0(0xc))
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsInDialogueCamera >> %.0f", result);
    return true;
}
}   // namespace f4m_1404d3d20

// @f4 0x1404d3da0
namespace f4m_1404d3da0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    bool FUN_140ea2a20();               // whether the player uses the left side camera
};

extern PlayerCharacter* DAT_145aa4388;  // the player
extern bool DAT_1436f0790;              // left side camera forced on

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: UseLeftSideCamera, condition function)
bool Cmd_UseLeftSideCamera_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_1436f0790 || DAT_145aa4388->FUN_140ea2a20())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("UseLeftSideCamera >> %.0f", result);
    return true;
}
}   // namespace f4m_1404d3da0

// @f4 0x1404d3e20
namespace f4m_1404d3e20 {
// The debug-log flag in the module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) unsigned char DAT_146a8c830;

// The log sink.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// The camera state object.  src: reasoned name
extern "C" void* DAT_1458ceb28;

// Reports whether an event camera is being sought.  src: reasoned name
extern "C" bool FUN_14124c070(void* aState);

// Logs a formatted message.  src: reasoned name
extern "C" void FUN_141262e90(void* aLog, const char* aFormat, ...);

// Reports whether an event camera is being found or played.
// src: reasoned name
bool FUN_1404d3e20(void* a1, void* a2, void* a3, float* aResult)
{
    *aResult = 0.0f;

    bool trying = FUN_14124c070(DAT_1458ceb28);
    if (trying)
    {
        *aResult = 1.0f;
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "Trying to find/play an event camera");
    }
    else
    {
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "NOT trying to find/play an event camera");
    }

    return true;
}
}   // namespace f4m_1404d3e20

// @f4 0x1404d3ea0
namespace f4m_1404d3ea0 {
class Actor;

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
    bool FUN_140db86e0();               // whether the actor is moving
    float FUN_140db8860();              // the movement direction relative to the heading, in radians
};

extern float DAT_1436f0708;                         // two pi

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

// src: string in the executable (console command table: GetMovementDirection, condition function)
bool Cmd_GetMovementDirection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (!actor->FUN_140db86e0()) {
                result = 0;
            } else {
                float angle = actor->FUN_140db8860();
                const float twoPi = DAT_1436f0708;
                if (twoPi >= 0) {
                    if (angle > twoPi)
                        angle = fmodf(angle, twoPi);
                    else if (!(angle >= 0))
                        angle = fmodf(angle, twoPi) + twoPi;
                }
                const float quadrant = fmodf((angle / twoPi + 0.125f) * 4.0f, 4.0f);
                float whole = (float)(int)quadrant;
                if (!(quadrant - whole >= 0))
                    whole -= 1.0f;
                result = whole + 1.0f;
            }
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("Movement Direction >> %.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d3ea0
