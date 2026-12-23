// src/f4staging/f4blk_140500000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x14050c0d0
namespace f4m_14050c0d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESFaction;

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
    TESFaction* FUN_140d7ed10();        // the actor's crime faction
};

// stand-in: PlayerCharacter
class PlayerCharacter {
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
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8();
    virtual void PayFine(TESFaction* faction, bool goToJail, bool removeStolenItems);
};

extern PlayerCharacter* DAT_145aa4388;  // the player

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PayCrimeGold)
bool Cmd_PayCrimeGold_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            TESFaction* faction = 0;
            uint32_t removeStolenItems = 0;
            uint32_t goToJail = 1;
            FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
                &removeStolenItems, &goToJail, &faction);
            if (!faction) {
                faction = actor->FUN_140d7ed10();
                if (!faction)
                    return true;
            }
            DAT_145aa4388->PayFine(faction, goToJail > 0, removeStolenItems > 0);
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050c0d0

// @f4 0x14050c1b0
namespace f4m_14050c1b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESFaction;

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
    TESFaction* FUN_140d7ed10();        // the actor's crime faction
};

// stand-in: PlayerCharacter
class PlayerCharacter {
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
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8();
    virtual void GoToJail(TESFaction* faction, bool removeInventory, bool realJail);
};

extern PlayerCharacter* DAT_145aa4388;  // the player

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GoToJail)
bool Cmd_GoToJail_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            TESFaction* faction = 0;
            uint32_t keepInventory = 0;
            uint32_t skipPrison = 0;
            FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
                &faction, &keepInventory, &skipPrison);
            if (!faction)
                faction = actor->FUN_140d7ed10();
            DAT_145aa4388->GoToJail(faction, keepInventory <= 0, skipPrison <= 0);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050c1b0

// @f4 0x14050c290
namespace f4m_14050c290 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFile;
struct ConditionCheckParams;

// src: modding community (form header layout)
enum class FormType : uint8_t {
    ActorReference = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESObjectREFR : public TESForm {};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* scriptData, uint32_t& opcodeOffset,
                   TESObjectREFR* thisObject, TESObjectREFR* containingObject, Script* script,
                   ScriptLocals* scriptLocals, ...);
void FUN_14072a7d0(ConditionCheckParams* context, TESObjectREFR* subject);
bool FUN_1404d4860(ConditionCheckParams* context, TESForm* argument, TESForm* unused, float& result);

// src: reasoned name (reads a form argument and evaluates a condition for an actor)
bool ExecuteActorFormCondition(const SCRIPT_PARAMETER* parameters, const char* scriptData, TESObjectREFR* thisObject,
                               TESObjectREFR* containingObject, Script* script, ScriptLocals* scriptLocals,
                               float& result, uint32_t& opcodeOffset)
{
    if (thisObject != nullptr) {
        TESObjectREFR* actor = thisObject->formType == FormType::ActorReference ? thisObject : nullptr;
        if (actor != nullptr) {
            TESForm* argument = nullptr;
            if (FUN_1404e37d0(parameters, scriptData, opcodeOffset, thisObject, containingObject, script, scriptLocals,
                             &argument)) {
                // The condition routines initialize and consume the context.
                std::aligned_storage<0x70, 8>::type contextStorage;
                ConditionCheckParams* context = reinterpret_cast<ConditionCheckParams*>(&contextStorage);
                FUN_14072a7d0(context, thisObject);
                return FUN_1404d4860(context, argument, nullptr, result);
            }
        }
    }

    return true;
}
}   // namespace f4m_14050c290

// @f4 0x14050c340
namespace f4m_14050c340 {
struct Object;

// The virtual table of the global object; only the slot that is called matters.
// src: reasoned name
struct ObjectVtbl
{
    void* m_pad000[0x6d8 / 8];      // +0x000
    void (*m_pfn6d8)(Object*);      // +0x6d8
};

// The engine's global object.  src: reasoned name
struct Object
{
    ObjectVtbl* m_pVtbl;            // +0x00
};

extern "C" Object* DAT_145aa4388;

// Asks the global object to do its per-frame deferred work.  src: reasoned name
bool FUN_14050c340()
{
    Object* object = DAT_145aa4388;
    object->m_pVtbl->m_pfn6d8(object);
    return true;
}
}   // namespace f4m_14050c340

// @f4 0x14050c370
namespace f4m_14050c370 {
struct TESForm;
struct ConditionTarget1404d4940 {
    uint8_t data[0x70];
};

void FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, void*);
void FUN_14072a7d0(ConditionTarget1404d4940*, void*);
bool GetCrimeGoldViolent(ConditionTarget1404d4940*, TESForm*, void*, float*);

bool FUN_14050c370(void* a, void* b, void* c, void* d, void* e, void* f, float* g, void* h)
{
    void* target = c;
    if (target != nullptr)
    {
        c = nullptr;
        FUN_1404e37d0(a, b, h, target, d, e, f, &c);
        ConditionTarget1404d4940 t;
        FUN_14072a7d0(&t, target);
        return GetCrimeGoldViolent(&t, (TESForm*)c, nullptr, g);
    }
    return true;
}
}   // namespace f4m_14050c370

// @f4 0x14050c410
namespace f4m_14050c410 {
bool FUN_1404e37d0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);
void FUN_14072a7d0(void* buf, void* a);
bool FUN_1404d4a00(void* buf, void* a, void* b, void* c);

bool FUN_14050c410(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    void* obj = c;
    if (obj != nullptr)
    {
        uint8_t buf[0x70];
        c = nullptr;
        FUN_1404e37d0(a, b, h, obj, d, e, f, &c);
        FUN_14072a7d0(buf, obj);
        return FUN_1404d4a00(buf, c, nullptr, g);
    }
    return true;
}
}   // namespace f4m_14050c410

// @f4 0x14050c4b0
namespace f4m_14050c4b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetMovementSpeed condition: the subject's movement speed.
bool FUN_1404d4f20(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetMovementSpeed", opcode 0x126f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool Cmd_GetMovementSpeed_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d4f20(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c4b0

// @f4 0x14050c530
namespace f4m_14050c530 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetOffset condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d4fc0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetOffset" (reference function), opcode 0x126b; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetOffset on the calling reference with them.
bool Cmd_GetPathingTargetOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d4fc0(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c530

// @f4 0x14050c5c0
namespace f4m_14050c5c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetAngleOffset condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d5120(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetAngleOffset" (reference function), opcode 0x126c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetAngleOffset on the calling reference with them.
bool Cmd_GetPathingTargetAngleOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d5120(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c5c0

// @f4 0x14050c650
namespace f4m_14050c650 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetSpeed condition: the subject's pathing target speed.
bool FUN_1404d52d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetSpeed", opcode 0x126d; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool Cmd_GetPathingTargetSpeed_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d52d0(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c650

// @f4 0x14050c6d0
namespace f4m_14050c6d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetSpeedAngle condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d53e0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetSpeedAngle" (reference function), opcode 0x126e; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetSpeedAngle on the calling reference with them.
bool Cmd_GetPathingTargetSpeedAngle_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d53e0(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c6d0

// @f4 0x14050c760
namespace f4m_14050c760 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingCurrentSpeed condition: the subject's current pathing speed.
bool FUN_1404d5600(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingCurrentSpeed", opcode 0x12ab; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool Cmd_GetPathingCurrentSpeed_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d5600(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c760

// @f4 0x14050c7e0
namespace f4m_14050c7e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingCurrentSpeedAngle condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d5700(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingCurrentSpeedAngle" (reference function), opcode 0x12ac; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingCurrentSpeedAngle on the calling reference with them.
bool Cmd_GetPathingCurrentSpeedAngle_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d5700(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c7e0

// @f4 0x14050c870
namespace f4m_14050c870 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d5950(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050c870(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d5950(&state, 0, 0, value);
}
}   // namespace f4m_14050c870

// @f4 0x14050c8b0
namespace f4m_14050c8b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class MagicItem;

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
    void FUN_140e13670(int32_t arg);    // clears the casting state
    void FUN_140e13c90(int32_t source, MagicItem* spell);  // selects the spell for a hand
    void FUN_140e138d0(TESObjectREFR* target);  // starts the dual cast at the target
};

extern Actor* DAT_1459d6fd0;            // the player actor

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: DualCast)
bool Cmd_DualCast_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = thisObj->AsActor();
    if (actor && actor != DAT_1459d6fd0) {
        MagicItem* spell = 0;
        TESObjectREFR* target = 0;
        int32_t unused = 0;
        if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &spell,
                &unused, &target)) {
            actor->FUN_140e13670(0);
            actor->FUN_140e13c90(0, spell);
            actor->FUN_140e13c90(1, spell);
            actor->FUN_140e138d0(target);
            return true;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_14050c8b0

// @f4 0x14050c980
namespace f4m_14050c980 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The IsDualCasting condition, evaluated into result.
bool FUN_1404d59d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsDualCasting", opcode 0x1273; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsDualCasting on the calling reference (with the script locals as its parameter), says on the console
// whether the actor is dual casting when echo is on, and returns the answer.
bool Cmd_IsDualCasting_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool dualCasting = FUN_1404d59d0(params, scriptLocals, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Actor %s dual casting.", dualCasting ? "is" : "is not");
    }
    return dualCasting;
}
}   // namespace f4m_14050c980

// @f4 0x14050ca10
namespace f4m_14050ca10 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d5a60(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ca10(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d5a60(&state, 0, 0, value);
}
}   // namespace f4m_14050ca10

// @f4 0x14050ca50
namespace f4m_14050ca50 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d5d90(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ca50(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d5d90(&state, 0, 0, value);
}
}   // namespace f4m_14050ca50

// @f4 0x14050ca90
namespace f4m_14050ca90 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

// stand-in: OBJ_REFR (angle, then location, 16-byte slots)
struct OBJ_REFR {
    NiPoint3 angle;      // +0x0
    float unk0c;         // +0xc
    NiPoint3 location;   // +0x10
    float unk1c;         // +0x1c
    void* pObjectReference;  // +0x20
};

// stand-in: TESObjectREFR (only data is used here)
class TESObjectREFR {
public:
    uint8_t unk00;       // +0x0
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    OBJ_REFR data;       // +0xc0
};

extern TESObjectREFR* DAT_145aa4388;  // the player
extern float DAT_142c4b1a0;  // default shake strength
extern float DAT_142c48d60;  // 1.0f

void ShakeCamera(float afStrength, const NiPoint3& arPos, float afDuration, float afFrequency);

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CameraShakeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14050ca90
bool Script::CameraShakeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fstrength = DAT_142c4b1a0;
    float fduration = 0.0f;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
            &fstrength, &fduration)) {
        if (!(fstrength >= 0.0f))
            fstrength = 0.0f;
        else if (fstrength > DAT_142c48d60)
            fstrength = DAT_142c48d60;

        NiPoint3 shakepos;
        if (apRefObject) {
            shakepos.x = apRefObject->data.location.x;
            shakepos.y = apRefObject->data.location.y;
            shakepos.z = apRefObject->data.location.z;
        } else {
            shakepos.x = DAT_145aa4388->data.location.x;
            shakepos.y = DAT_145aa4388->data.location.y;
            shakepos.z = DAT_145aa4388->data.location.z;
        }
        ShakeCamera(fstrength, shakepos, fduration, DAT_142c48d60);
        return true;
    }
    return false;
}
}   // namespace f4m_14050ca90

// @f4 0x14050cbd0
namespace f4m_14050cbd0 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void FUN_140d7eda0(TESFaction* faction);         // sets the actor's crime faction
    void FUN_140d8a3b0(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCrimeFaction" (reference function), opcode 0x1097; this is the command's execute function, named
// the way the modding community names command handlers (Cmd_<command>_Execute).
// Gives the calling actor the given crime faction; other references are ignored.
bool Cmd_SetCrimeFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                                 TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                                 uint32_t& offset)
{
    Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    if (actor) {
        TESFaction* faction = NULL;
        if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction)) {
            if (faction) {
                actor->FUN_140d7eda0(faction);
            }
        } else {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14050cbd0

// @f4 0x14050cc50
namespace f4m_14050cc50 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_14072a7d0(void*, unsigned __int64);
unsigned char FUN_1404d5ab0(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_14050cc50(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404d5ab0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace f4m_14050cc50

// @f4 0x14050ccf0
namespace f4m_14050ccf0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d5b40(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ccf0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d5b40(&state, 0, 0, value);
}
}   // namespace f4m_14050ccf0

// @f4 0x14050cd30
namespace f4m_14050cd30 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class Actor : public TESObjectREFR {
public:
    void FUN_140d8a3b0(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCommandState", opcode 0x127a; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets whether the calling actor accepts commands (nonzero) or not; other references are ignored.
bool Cmd_SetCommandState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    if (actor) {
        uint32_t state = 0;
        if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &state)) {
            actor->FUN_140d8a3b0(state > 0, false);
        }
    }
    return true;
}
}   // namespace f4m_14050cd30

// @f4 0x14050cdb0
namespace f4m_14050cdb0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d5c60(LocalState* state, uint64_t value, int mode, uint64_t extra);

void FUN_14050cdb0(void* owner, void* parent, void* source, uint64_t context, uint64_t reserved, uint64_t value, uint64_t extra)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d5c60(&state, value, 0, extra);
}
}   // namespace f4m_14050cdb0

// @f4 0x14050cdf0
namespace f4m_14050cdf0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d5cf0(LocalState* state, uint64_t value, int mode, uint64_t extra);

void FUN_14050cdf0(void* owner, void* parent, void* source, uint64_t context, uint64_t reserved, uint64_t value, uint64_t extra)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d5cf0(&state, value, 0, extra);
}
}   // namespace f4m_14050cdf0

// @f4 0x14050ce30
namespace f4m_14050ce30 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

void FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_14072a7d0(void*, unsigned __int64);
void FUN_1404d5ea0(void*, unsigned __int64, unsigned int, unsigned __int64);

void FUN_14050ce30(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	FUN_1404d5ea0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
}
}   // namespace f4m_14050ce30

// @f4 0x14050cec0
namespace f4m_14050cec0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESFaction;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInfamyViolent condition, evaluated into result with the parsed argument as its first parameter.
bool FUN_1404d5f40(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInfamyViolent", opcode 0x1216; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional Faction argument and evaluates GetInfamyViolent on the calling reference with it.
bool Cmd_GetInfamyViolent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* faction = NULL;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction);
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d5f40(params, faction, NULL, result);
}
}   // namespace f4m_14050cec0

// @f4 0x14050cf50
namespace f4m_14050cf50 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESFaction;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInfamyNonViolent condition, evaluated into result with the parsed argument as its first parameter.
bool FUN_1404d5fe0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInfamyNonViolent", opcode 0x1217; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional Faction argument and evaluates GetInfamyNonViolent on the calling reference with it.
bool Cmd_GetInfamyNonViolent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* faction = NULL;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction);
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d5fe0(params, faction, NULL, result);
}
}   // namespace f4m_14050cf50

// @f4 0x14050cfe0
namespace f4m_14050cfe0 {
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
class PlayerCharacter;
class TESObjectCELL;
class TESObjectREFR;

extern PlayerCharacter* DAT_145aa4388;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A 32-bit member of an object.
inline uint32_t& U32At(void* object, uint32_t offset)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + offset);
}

// Whether bit 11 (0x800) of a form's flags at +0x10 is set.
inline bool HasFormFlag800(void* form)
{
    return (U32At(form, 0x10) >> 11) & 1;
}

bool FUN_140dff2b0(Actor* actor);                       // whether the actor is dead
TESObjectCELL* FUN_14040f290(void* ref);                // the reference's parent cell
// Finds a landing marker for the actor near a position.
void* FUN_140d7f140(Actor* actor, void* position, bool unk1, bool unk2);
// Starts the actor's landing at a marker (or by a procedural search when the marker is NULL).
void FUN_140d812f0(Actor* actor, void* marker, bool proceduralSearch, uint32_t unk1, bool unk2, bool unk3);

// src: STRING "SetAllowFlying" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Allows (nonzero) or forbids the calling actor to fly (bit 0x100 of the flags at +0x134). When flying is forbidden
// while a live, loaded actor shares the player's cell, it first starts a landing at a marker near the player, or by a
// procedural search when the second argument allows it.
bool Cmd_SetAllowFlying_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t allow = 0;
    uint32_t allowProceduralSearch = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &allow,
                      &allowProceduralSearch) && refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (allow > 0) {
                U32At(actor, 0x134) |= 0x100;
                if (DAT_146a8c830) {
                    DAT_1458e0ae0->FUN_141262e90("Actor is allowed to fly ");
                }
            } else {
                const uint32_t lifeState = (U32At(actor, 0x130) >> 14) & 7;
                if (lifeState != 0 && lifeState != 5 && !HasFormFlag800(actor) && !FUN_140dff2b0(actor)) {
                    TESObjectCELL* cell = FUN_14040f290(actor);
                    if (cell && cell == FUN_14040f290(DAT_145aa4388)) {
                        void* marker = FUN_140d7f140(actor, reinterpret_cast<char*>(DAT_145aa4388) + 0xD0, true, true);
                        const bool proceduralSearch = allowProceduralSearch > 0;
                        if (marker || proceduralSearch) {
                            FUN_140d812f0(actor, marker, proceduralSearch, 0, false, false);
                        } else {
                            DAT_1458e0ae0->FUN_141262e90("SetAllowFlying failed to initiate a landing request because no landing markers were found and a procedural search was not specified.");
                        }
                    }
                }
                U32At(actor, 0x134) &= ~0x100u;
                if (DAT_146a8c830) {
                    DAT_1458e0ae0->FUN_141262e90("Actor is not allowed to fly ");
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_14050cfe0
