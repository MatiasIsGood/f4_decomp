// src/f4staging/f4blk_140520000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405211e0
namespace f4m_1405211e0 {
// Always true (a trivial override).
bool FUN_1405211e0()
{
    return true;
}
}   // namespace f4m_1405211e0

// @f4 0x140521410
namespace f4m_140521410 {
// GetValueInfo console command: prints how an actor value of the selected reference is made up (current and base
// value, base value components, modifiers and, for the player, the level-up value).

class TESForm
{
public:
    virtual void Unk_00();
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
    virtual void Unk_0D();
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
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual const char* GetFullName(); // 1D0

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
};

class ActorValueInfo : public TESForm
{
};

// The interface through which a form's actor values are read.
class ActorValueOwner
{
public:
    enum Modifier
    {
        kModifier_Permanent = 0,
        kModifier_Temporary = 1,
        kModifier_Damage = 2,
    };

    virtual void Unk_00();
    virtual float GetActorValue(ActorValueInfo* info);          // 08
    virtual float GetPermanentActorValue(ActorValueInfo* info); // 10
    virtual float GetBaseActorValue(ActorValueInfo* info);      // 18
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual float GetModifier(int modifier, ActorValueInfo* info); // 38
};

class BSHandleRefObject
{
public:
    virtual void Unk_00();

    volatile long refCount; // 08
};

class BSTEventSinkActiveGraph { public: virtual void Unk_00(); };
class BSTEventSinkAnimationGraph { public: virtual void Unk_00(); };
class BSTEventSinkInventoryList { public: virtual void Unk_00(); };
class IAnimationGraphManagerHolder { public: virtual void Unk_00(); };
class IKeywordFormBase { public: virtual void Unk_00(); };

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,            // 20
                      public BSTEventSinkActiveGraph,      // 30
                      public BSTEventSinkAnimationGraph,   // 38
                      public BSTEventSinkInventoryList,    // 40
                      public IAnimationGraphManagerHolder, // 48
                      public IKeywordFormBase,             // 50
                      public ActorValueOwner               // 58
{
};

class Actor : public TESObjectREFR
{
};

// The fields of an actor base form ahead of its actor values.
class TESActorBaseFields
{
public:
    virtual void Unk_00();

    void* unk28[0x21]; // 028
};

// An actor's base form (its actor values start at +0x130).
class BaseValueSource : public TESForm,
                        public TESActorBaseFields, // 020
                        public ActorValueOwner     // 130
{
};

class ConsoleLog;

enum
{
    kFormType_ACHR = 0x41,
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern Actor* DAT_1459d6fd0;            // the player
extern TESObjectREFR* DAT_145aa4388;    // holds the level-up values
extern const char DAT_142c4bb83[];      // ""
extern const char DAT_142c9dfd0[];      // "...Modifiers: Temp: %.2f Perm: %.2f Damage: %.2f"

bool FUN_1404e37d0(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, TESObjectREFR* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ...);
const char* FUN_14040bc60(Actor* actor);
BaseValueSource* FUN_140d702a0(Actor* actor);
bool FUN_14069f790(ActorValueInfo* info, ActorValueOwner* owner, float* value);
bool FUN_140d746a0(Actor* actor);
void FUN_141262e90(ConsoleLog* log, const char* format, ...);

bool FUN_140521410(void* paramInfo, void* scriptData, TESObjectREFR* thisObj, void* containingObj, void* scriptObj,
                   void* locals, double* result, uint32_t* opcodeOffset)
{
    ActorValueInfo* info = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info))
        return false;

    Actor* actor = 0;
    if (thisObj && thisObj->formType == kFormType_ACHR)
        actor = static_cast<Actor*>(thisObj);

    if (DAT_146a8c830 && thisObj && info) {
        if (actor) {
            float computedBase = actor->GetBaseActorValue(info);
            ConsoleLog* log = DAT_1458e0ae0;
            FUN_141262e90(log, "GetValueInfo: %s on %s", info->GetFullName(), FUN_14040bc60(actor));
            log = DAT_1458e0ae0;
            FUN_141262e90(log, "...Current Value: %.2f Computed Base: %.2f ", actor->GetActorValue(info),
                          computedBase);

            float referenceBase = FUN_140d702a0(actor)->GetActorValue(info);
            float derived = 0.0f;
            bool hasDerived = FUN_14069f790(info, actor, &derived);
            FUN_141262e90(DAT_1458e0ae0, "...Base Value components:");
            log = DAT_1458e0ae0;
            FUN_141262e90(log, "......Reference Base Value: %.2f %s", referenceBase,
                          FUN_140d746a0(actor) ? "(auto-calculated)" : DAT_142c4bb83);
            if (hasDerived)
                FUN_141262e90(DAT_1458e0ae0, "......Derived Value: %.2f %s", derived,
                              actor == DAT_1459d6fd0 || FUN_140d746a0(actor) ? DAT_142c4bb83 : "(Ignored)");

            log = DAT_1458e0ae0;
            FUN_141262e90(log, DAT_142c9dfd0, actor->GetModifier(ActorValueOwner::kModifier_Temporary, info),
                          actor->GetModifier(ActorValueOwner::kModifier_Permanent, info),
                          actor->GetModifier(ActorValueOwner::kModifier_Damage, info));
            if (actor == DAT_1459d6fd0) {
                log = DAT_1458e0ae0;
                FUN_141262e90(log, "...Level-up Value: %.2f", DAT_145aa4388->GetPermanentActorValue(info));
            }
        } else {
            ActorValueOwner* owner = thisObj;
            float computedBase = owner->GetBaseActorValue(info);
            uint32_t formID = thisObj->formID;
            ConsoleLog* log = DAT_1458e0ae0;
            FUN_141262e90(log, "GetValueInfo: %s on %s (%08x)", info->GetFullName(), thisObj->GetFullName(),
                          formID);
            log = DAT_1458e0ae0;
            FUN_141262e90(log, "...Current Value: %.2f Computed Base: %.2f ", owner->GetActorValue(info),
                          computedBase);
            log = DAT_1458e0ae0;
            FUN_141262e90(log, DAT_142c9dfd0, owner->GetModifier(ActorValueOwner::kModifier_Temporary, info),
                          owner->GetModifier(ActorValueOwner::kModifier_Permanent, info),
                          owner->GetModifier(ActorValueOwner::kModifier_Damage, info));
        }
    }
    return true;
}
}   // namespace f4m_140521410

// @f4 0x140521ad0
namespace f4m_140521ad0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void FUN_141262e90(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x170];  // src: reasoned (the globals start at 0x170)
    PointerArray<TESForm> forms;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// A console script.  src: RTTI
class Script {
public:
    // Script::ShowGlobalVarsFunction  // src: modding community (Buffout 4 PDB)
    static bool ShowGlobalVarsFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// Prints one global variable (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4
// PDB)
int32_t FUN_140534610(TESForm* global);

// The title line of the list.  src: reasoned
extern const char DAT_142c9c4e8[];

// The console command that lists the global variables.
bool Script::ShowGlobalVarsFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*,
                                    ScriptLocals*, float&, uint32_t&)
{
    DAT_1458e0ae0->FUN_141262e90(DAT_142c9c4e8);
    for (TESForm* global : DAT_1458cf080->forms) {
        if (global && !FUN_140534610(global)) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_140521ad0

// @f4 0x140521dd0
namespace f4m_140521dd0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// Prints one quest (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4 PDB)
int32_t FUN_1405346c0(TESForm* quest);

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x7e8];  // src: reasoned (the quests start at +0x7e8)
    PointerArray<TESForm> quests;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// A console script.  src: RTTI
class Script {
public:
    // Script::ShowQuestsFunction  // src: modding community (Buffout 4 PDB)
    static bool ShowQuestsFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                                   TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                                   uint32_t& offset);
};

// The console command that lists the quests.
bool Script::ShowQuestsFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*,
                                float&, uint32_t&)
{
    for (TESForm* quest : DAT_1458cf080->quests) {
        if (quest && !FUN_1405346c0(quest)) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_140521dd0

// @f4 0x140521e30
namespace f4m_140521e30 {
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

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "Show" (short name "TST", help "Show global scripts and variables."), opcode 0x100; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Prints its float argument on the console.
bool Cmd_Show_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                      TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                      uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1458e0ae0->FUN_141262e90("Value = %0.4f", value);
    return true;
}
}   // namespace f4m_140521e30
