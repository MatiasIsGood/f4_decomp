// src/f4staging/f4blk_1404c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "Actor.h"

// @f4 0x1404cc030
namespace f4m_1404cc030 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetKnockState() const { return (m_flags130 >> 21) & 0xf; }

    uint8_t pad20[0x130 - 0x20];
    uint32_t m_flags130;                // 130 (bits 21-24: knock state)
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

// src: string in the executable (console command table: GetKnockStateEnum, condition function)
bool Cmd_GetKnockStateEnum_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = -1.0f;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = (float)actor->GetKnockState();
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Get Knock State (Enum) >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cc030

// @f4 0x1404cc0c0
namespace f4m_1404cc0c0 {
class TESForm;

// stand-in: TBO_InstanceData (refcounted instance data of an object)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    void FUN_1402f7b50(TESForm* object, TBO_InstanceData* data);    // the constructor

    TESForm* m_object;                  // 00
    TBO_InstanceData* m_instanceData;   // 08
};

// stand-in: the attack data key returned by FUN_140dffdd0
struct AttackStateKey {
    AttackStateKey(const AttackStateKey& other);

    uint32_t m_value;                   // 00
};

// stand-in: TESObjectREFR (only the form type is used here)
class Actor;
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    AttackStateKey FUN_140dffdd0(const BGSObjectInstance& weapon);  // the attack key for a weapon
    int32_t FUN_140e007c0(uint32_t key);                            // the attack state for a key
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

// src: string in the executable (console command table: GetAttackState, condition function)
bool Cmd_GetAttackState_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            BGSObjectInstance weapon;
            weapon.FUN_1402f7b50(0, 0);
            result = (float)actor->FUN_140e007c0(actor->FUN_140dffdd0(weapon).m_value);
            TBO_InstanceData* data = weapon.m_instanceData;
            if (data && _InterlockedDecrement(&data->m_refCount) == 0)
                delete data;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Get Attack State >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cc0c0

// @f4 0x1404cc2c0
namespace f4m_1404cc2c0 {
class ActorValueInfo;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;

// True while condition results are echoed to the console on this thread.
extern __declspec(thread) bool DAT_146a8c830;

// The part of a form every form type starts with.
class TESForm
{
public:
    enum
    {
        kWeaponFormType = 0x2B
    };

    uint8_t GetFormType() const { return cFormType; }

    void* pVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

// Per-instance object data; for a weapon this is its instance data block.
class TBO_InstanceData
{
public:
    uint64_t qwInstanceHeader[36]; // not read here
    ActorValueInfo* pSkill;
};

class TESObjectWEAP : public TESForm
{
public:
    uint64_t qwBoundObjectData[47]; // not read here
    TBO_InstanceData weaponData;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESObjectREFR
{
public:
    TESForm* GetObjectReference() const { return pObjectReference; }

    uint64_t qwReferenceHeader[28]; // not read here
    TESForm* pObjectReference;
    uint64_t qwLocation[3]; // not read here
    ExtraDataList* pExtraList;
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

// ConsoleLog::pinstanceS
extern ConsoleLog* DAT_1458e0ae0;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
};

class Script : public TESForm
{
public:
    static bool IsWeaponSkillTypeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
                                                   float& afReturnValue);
};

// src: PC_PDB_2019 0x1404cc2c0
// Condition: 1 when the subject is a weapon whose skill is the given actor value.
bool Script::IsWeaponSkillTypeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
                                                float& afReturnValue)
{
    TESObjectREFR* pRef = arData.pActionRef;
    afReturnValue = 0.0f;
    bool bResult = false;
    if (pRef->GetObjectReference()->GetFormType() == TESForm::kWeaponFormType)
    {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(pRef->GetObjectReference());
        TBO_InstanceData* pInstanceData = pRef->pExtraList->GetInstanceData();
        if (pWeapon)
        {
            if (apParam1)
            {
                ActorValueInfo* pSkill = pInstanceData ? pInstanceData->pSkill : pWeapon->weaponData.pSkill;
                if (apParam1 == pSkill)
                {
                    afReturnValue = 1.0f;
                }
            }
            if (DAT_146a8c830)
            {
                DAT_1458e0ae0->PrintLine("Is Weapon Skill Type >> %0.2f", afReturnValue);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1404cc2c0

// @f4 0x1404cc390
namespace f4m_1404cc390 {
enum PackageType : signed char {
  Explore,
  Follow,
  Escort,
  Eat,
  Sleep,
  Wander,
  Travel,
  Accompany,
  UseItemAt,
  Ambush,
  FleeNonCombat,
  CastMagic,
  Sandbox,
  Patrol,
  Guard,
  Dialogue,
  UseWeapon,
  Find,
  Custom,
  Template,
  Activate,
  Alarm,
  Flee,
  Trespass,
  Spectator,
  Greet,
  GetUp,
  DoNothing,
  InGameDialogue,
  Surface,
  SearchForAttacker,
  AvoidReference
};
struct TESPackage {
  char formAndPackageFlags[0x24];
  PackageType type;
};
struct AIProcess;
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *currentProcess;
  TESPackage *FUN_140da8e60() const;
};
inline Actor *asActor(TESObjectREFR *ref) {
  return ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
}
struct ConditionContext {
  TESObjectREFR *subject;
};
struct ConsoleManager {
  void FUN_141262e90(const char *, ...);
};
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleManager *DAT_1458e0ae0;
// src: STRING "GetCurrentAIPackage"
bool GetCurrentAIPackage(const ConditionContext &context, void *, void *,
                         float &result) {
  result = 0.0f;
  if (context.subject) {
    Actor *actor = asActor(context.subject);
    if (actor && actor->currentProcess && actor->FUN_140da8e60()) {
      switch (actor->FUN_140da8e60()->type) {
      case Explore:
        result = 0.0f;
        break;
      case Follow:
        result = 1.0f;
        break;
      case Escort:
        result = 2.0f;
        break;
      case Eat:
        result = 3.0f;
        break;
      case Sleep:
        result = 4.0f;
        break;
      case InGameDialogue:
        result = 6.0f;
        break;
      case Activate:
        result = 7.0f;
        break;
      case Alarm:
        result = 8.0f;
        break;
      case Spectator:
        result = 9.0f;
        break;
      case Flee:
        result = 10.0f;
        break;
      case Trespass:
        result = 11.0f;
        break;
      case Greet:
        result = 12.0f;
        break;
      case Wander:
        result = 13.0f;
        break;
      case Travel:
        result = 14.0f;
        break;
      case Accompany:
        result = 15.0f;
        break;
      case UseItemAt:
        result = 16.0f;
        break;
      case Ambush:
        result = 17.0f;
        break;
      case FleeNonCombat:
        result = 18.0f;
        break;
      case CastMagic:
        result = 19.0f;
        break;
      case GetUp:
        result = 21.0f;
        break;
      case DoNothing:
        result = 24.0f;
        break;
      case Surface:
        result = 28.0f;
        break;
      case SearchForAttacker:
        result = 29.0f;
        break;
      case AvoidReference:
        result = 32.0f;
        break;
      case UseWeapon:
        result = 33.0f;
        break;
      case Dialogue:
        result = 34.0f;
        break;
      case Guard:
        result = 35.0f;
        break;
      case Sandbox:
        result = 36.0f;
        break;
      case Patrol:
        result = 37.0f;
        break;
      default:
        result = -1.0f;
        break;
      }
    }
  }
  if (DAT_146a8c830)
    DAT_1458e0ae0->FUN_141262e90("Current Process >> %0.2f", result);
  return true;
}
}   // namespace f4m_1404cc390

// @f4 0x1404cc600
namespace f4m_1404cc600 {
// Condition-style query: 1.0 when the referenced actor is waiting, logged when debug output is on.

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

struct TESForm_1404cc600 {
    uint64_t vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
};

bool FUN_140d72820(TESForm_1404cc600* actor);
void FUN_141262e90(void* log, const char* format, ...);

bool FUN_1404cc600(TESForm_1404cc600** subject, void* param2, void* param3, float* result)
{
    *(uint32_t*)result = 0;
    TESForm_1404cc600* form = *subject;
    if (form) {
        TESForm_1404cc600* actor = form->formType == 0x41 ? form : 0;
        if (actor && FUN_140d72820(actor)) {
            *result = 1.0f;
        }
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "Is Waiting >> %0.2f", (double)*result);
    }
    return true;
}
}   // namespace f4m_1404cc600

// @f4 0x1404cc680
namespace f4m_1404cc680 {
struct ConditionCheckParams;  // src: PDB 1.10.155

extern const char DAT_142c94508[];             // "Is Idle Playing >> %0.2f"
extern void* DAT_1458e0ae0;                     // ConsoleLog instance  // src: PDB 1.10.155
extern __declspec(thread) char DAT_146a8c830;   // per-thread idle-playing flag  // src: PDB 1.10.155

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern void FUN_141262e90(void* apLog, const char* fmt, ...);

// Script::IsIdlePlayingConditionFunction  // src: PDB 1.10.155
char FUN_1404cc680(ConditionCheckParams* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c94508, (double)*afReturnValue);

    return 1;
}
}   // namespace f4m_1404cc680

// @f4 0x1404cc6e0
namespace f4m_1404cc6e0 {
extern __declspec(thread) bool DAT_146a8c830;  // condition logging enabled for this thread

class TESForm
{
public:
	enum FormType { kNone };
	FormType GetFormType() const { return (FormType)formType; }
	bool IsReferenceType() const
	{
		switch (GetFormType())
		{
		case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
		case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
			return true;
		default:
			return false;
		}
	}

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint32_t unk10;     // 10
	uint32_t formID;    // 14
	uint16_t unk18;     // 18
	uint8_t  formType;  // 1A
};

class Actor : public TESForm {};

namespace PackageNS { enum CRIME_TYPE {}; }

class ProcessLists
{
public:
	bool IsCrimeinGlobalCrimeList(Actor* apCriminal, Actor* apVictim, Actor* apWitness, PackageNS::CRIME_TYPE aeType, TESForm* apItem, uint32_t auiValue);
};

extern ProcessLists* DAT_1458cee98;

class ConsoleLog
{
public:
	void PrintLine(const char* a_format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

struct ConditionCheckParams
{
	TESForm* pActionRef;   // 00: the subject of the condition
};

class Script
{
public:
	static bool GetCrimeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// Condition: 1 when the subject actor has a recorded crime of the given type (0-6, else any) against the reference in
// parameter 1, 0 otherwise.
// src: PC_PDB_2019 0x1404cc6e0
bool Script::GetCrimeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
	afReturnValue = 0.0f;
	TESForm* pParam1 = static_cast<TESForm*>(apParam1);
	Actor* criminal = 0;
	if (pParam1)
		switch (pParam1->GetFormType())
		{
		case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
		case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
			criminal = static_cast<Actor*>(pParam1);
			break;
		}
	TESForm* ref = arData.pActionRef;
	if (ref)
	{
		Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
		if (actor && criminal)
		{
			bool bFound;
			if ((uint32_t)(uintptr_t)apParam2 <= 6)
				bFound = DAT_1458cee98->IsCrimeinGlobalCrimeList(actor, criminal, actor, (PackageNS::CRIME_TYPE)(uint32_t)(uintptr_t)apParam2, 0, 0);
			else
				bFound = DAT_1458cee98->IsCrimeinGlobalCrimeList(actor, criminal, actor, (PackageNS::CRIME_TYPE)-1, 0, 0);
			if (bFound)
				afReturnValue = 1.0f;
		}
	}
	if (DAT_146a8c830)
		DAT_1458e0ae0->PrintLine("GetCrime >> %0.2f", afReturnValue);
	return true;
}
}   // namespace f4m_1404cc6e0

// @f4 0x1404cc7b0
namespace f4m_1404cc7b0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsGuard() const { return (m_flags2D0 >> 30) & 1; }

    uint8_t pad20[0x2d0 - 0x20];
    uint32_t m_flags2D0;                // 2d0 (bit 30: guard)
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

// src: string in the executable (console command table: IsGuard, condition function)
bool Cmd_IsGuard_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->IsGuard())
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is Guard >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cc7b0

// @f4 0x1404cc830
namespace f4m_1404cc830 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float FUN_140d7a1c0();              // the actor's stamina as a fraction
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

// src: string in the executable (console command table: GetStaminaPercentage, condition function)
bool Cmd_GetStaminaPercentage_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            const float stamina = actor->FUN_140d7a1c0();
            result = stamina;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetStaminaPercentage >> %0.2f", stamina);
        }
    }
    return true;
}
}   // namespace f4m_1404cc830

// @f4 0x1404cc8b0
namespace f4m_1404cc8b0 {
// The debug-logging flag in the thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8c830;

// The logger used by the debug print.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// The debug-print format string.  src: a string in the executable
extern "C" char DAT_142c93a80[];

// Returns the health value of the form.  src: traced callee
extern "C" float FUN_140d7a290(void* form);

// Writes a formatted debug line.  src: traced callee
extern "C" void FUN_141262e90(void* logger, const char* format, ...);

// The form reached through the slot.  src: reasoned name
struct HealthForm {
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

// Writes the form's health percentage to the out value.
// src: reasoned name
bool HealthForm_GetPercentage(void** self, void* unused2, void* unused3, float* out)
{
    HealthForm* form = (HealthForm*)*self;
    if (form != NULL) {
        HealthForm* found = form->formType == 0x41 ? form : NULL;
        if (found != NULL) {
            float value = FUN_140d7a290(found);
            *out = value;

            if (DAT_146a8c830 != 0)
                FUN_141262e90(DAT_1458e0ae0, DAT_142c93a80, (double)value);
        }
    }
    return true;
}
}   // namespace f4m_1404cc8b0

// @f4 0x1404cc930
namespace f4m_1404cc930 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual bool vf270();               // 270: whether the actor is talking

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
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

// src: string in the executable (console command table: IsTalking, condition function)
bool Cmd_IsTalking_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->vf270())
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Talking >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cc930

// @f4 0x1404cc9c0
namespace f4m_1404cc9c0 {
struct TESPackage {
  char packageState[0xc0];
  int procedureTable;
};
struct AIProcess {
  int FUN_140e2a740() const;
};
extern const int *DAT_143797790[];
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *currentProcess;
  TESPackage *FUN_140da8e60() const;
};
inline Actor *asActor(TESObjectREFR *ref) {
  return ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
}
struct ConditionContext {
  TESObjectREFR *subject;
};
struct ConsoleManager {
  void FUN_141262e90(const char *, ...);
};
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleManager *DAT_1458e0ae0;
// src: STRING "GetCurrentAIProcedure"
bool GetCurrentAIProcedure(const ConditionContext &context, void *, void *,
                           float &result) {
  result = 0.0f;
  if (context.subject) {
    Actor *actor = asActor(context.subject);
    if (actor && actor->currentProcess && actor->FUN_140da8e60()) {
      int table = actor->FUN_140da8e60()->procedureTable;
      int index = actor->currentProcess->FUN_140e2a740();
      switch (DAT_143797790[table][index]) {
      case 0:
        result = 0.0f;
        break;
      case 2:
        result = 1.0f;
        break;
      case 3:
        result = 2.0f;
        break;
      case 12:
        result = 3.0f;
        break;
      case 11:
        result = 4.0f;
        break;
      case 15:
        result = 5.0f;
        break;
      case 19:
        result = 6.0f;
        break;
      case 1:
        result = 7.0f;
        break;
      case 4:
        result = 8.0f;
        break;
      case 17:
        result = 9.0f;
        break;
      case 5:
        result = 10.0f;
        break;
      case 6:
        result = 11.0f;
        break;
      case 7:
        result = 12.0f;
        break;
      case 8:
        result = 14.0f;
        break;
      case 14:
        result = 15.0f;
        break;
      case 9:
        result = 16.0f;
        break;
      case 55:
        result = 17.0f;
        break;
      case 10:
        result = 18.0f;
        break;
      case 13:
        result = 19.0f;
        break;
      case 16:
        result = 20.0f;
        break;
      case 21:
        result = 21.0f;
        break;
      case 22:
        result = 22.0f;
        break;
      case 23:
        result = 23.0f;
        break;
      case 24:
        result = 24.0f;
        break;
      case 26:
        result = 27.0f;
        break;
      case 27:
        result = 28.0f;
        break;
      case 28:
        result = 29.0f;
        break;
      case 29:
        result = 30.0f;
        break;
      case 30:
        result = 31.0f;
        break;
      case 31:
        result = 32.0f;
        break;
      case 32:
        result = 33.0f;
        break;
      case 33:
        result = 34.0f;
        break;
      case 34:
        result = 35.0f;
        break;
      case 35:
        result = 36.0f;
        break;
      case 36:
        result = 37.0f;
        break;
      case 38:
        result = 39.0f;
        break;
      case 39:
        result = 40.0f;
        break;
      case 43:
        result = 41.0f;
        break;
      case 49:
        result = 42.0f;
        break;
      case 48:
        result = 43.0f;
        break;
      case 46:
        result = 44.0f;
        break;
      case 42:
        result = 46.0f;
        break;
      case 40:
        result = 47.0f;
        break;
      case 50:
        result = 49.0f;
        break;
      case 51:
        result = 50.0f;
        break;
      case 54:
        result = 51.0f;
        break;
      default:
        result = -1.0f;
        break;
      }
    }
  }
  if (DAT_146a8c830)
    DAT_1458e0ae0->FUN_141262e90("Procedure >> %0.2f", result);
  return true;
}
}   // namespace f4m_1404cc9c0

// @f4 0x1404ccd70
namespace f4m_1404ccd70 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESPackage
struct TESPackage {
    uint8_t pad00[0x24];
    int8_t m_packageType;               // 24
    uint8_t pad25[0xcc - 0x25];
    int32_t m_warningLevel;             // cc (trespass packages)
};

// stand-in: the trespass data of an actor's process
struct TrespassData {
    uint8_t pad00[0x10];
    int32_t m_warningLevel;             // 10
};

// stand-in: AIProcess
struct AIProcess {
    TrespassData* FUN_140e2a6b0();      // the trespass data of the running procedure
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESPackage* FUN_140da8e60();        // the package the actor runs

    uint8_t pad1b[0x300 - 0x1b];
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

// src: string in the executable (console command table: GetTrespassWarningLevel, condition function)
bool Cmd_GetTrespassWarningLevel_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = -1.0f;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            TESPackage* package = actor->FUN_140da8e60();
            if (package) {
                const int type = package->m_packageType;
                if (type != 0xe) {
                    if (type == 0x17)
                        result = (float)package->m_warningLevel;
                } else {
                    AIProcess* process = actor->m_currentProcess;
                    if (process) {
                        TrespassData* data = process->FUN_140e2a6b0();
                        if (data)
                            result = (float)data->m_warningLevel;
                    }
                }
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Procedure >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ccd70

// @f4 0x1404cce40
namespace f4m_1404cce40 {
struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t revision;
    uint8_t formType;
};

struct Actor : Form
{
    unsigned char actorState[0x41c];
    uint32_t stateFlags;

    bool IsTrespassing() const
    {
        return (stateFlags >> 12) & 1;
    }
};

struct ConditionSubject
{
    Form* form;
};

struct ConditionLog;
extern __declspec(thread) bool DAT_146a8c830;
extern ConditionLog* DAT_1458e0ae0;
void FUN_141262e90(ConditionLog* log, const char* format, ...);

bool FUN_1404cce40(const ConditionSubject* subject, const void* firstArgument,
                   const void* secondArgument, void* result)
{
    const float defaultValue = 0.0f;
    memcpy(result, &defaultValue, sizeof(defaultValue));

    Actor* actor = 0;
    Form* form = subject->form;
    if (form)
        actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
    if (actor && actor->IsTrespassing())
    {
        const float trespassing = 1.0f;
        memcpy(result, &trespassing, sizeof(trespassing));
    }

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Is Trespassing Value %0.2f",
                      *static_cast<const float*>(result));
    return true;
}
}   // namespace f4m_1404cce40

// @f4 0x1404ccec0
namespace f4m_1404ccec0 {
struct TESObjectCELL;  // src: PDB 1.10.155

// src: PDB 1.10.155
struct TESObjectREFR
{
    char pad[0x1a];
    char cFormType;
    char pad2[0x9d];
    TESObjectCELL* pParentCell;
};

// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

extern "C" const char DAT_142c945c0[];             // "Is in owned cell value %0.2f"
extern "C" void* DAT_1458e0ae0;                    // ConsoleLog instance  // src: PDB 1.10.155
extern "C" __declspec(thread) char DAT_146a8c830;  // console output enabled  // src: PDB 1.10.155

// TESObjectCELL::IsActorCellOwner  // src: PDB 1.10.155
extern "C" bool FUN_1403af7b0(TESObjectCELL* pCell, TESObjectREFR* pActionRef);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern "C" void FUN_141262e90(void* apLog, const char* fmt, ...);

// Script::IsInMyOwnedCellConditionFunction  // src: PDB 1.10.155
char FUN_1404ccec0(ConditionCheckParams* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    TESObjectREFR* pActionRef = nullptr;
    *afReturnValue = 0.0f;

    if (arData->pActionRef != nullptr)
    {
        TESObjectREFR* pCandidate = arData->pActionRef;
        pActionRef = (pCandidate->cFormType == 65) ? pCandidate : nullptr;
        if (pActionRef != nullptr)
        {
            TESObjectCELL* pParentCell = pActionRef->pParentCell;
            if (pParentCell != nullptr && FUN_1403af7b0(pParentCell, pActionRef))
                *afReturnValue = 1.0f;
        }
    }

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c945c0, (double)*afReturnValue);

    return 1;
}
}   // namespace f4m_1404ccec0

// @f4 0x1404ccf50
namespace f4m_1404ccf50 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d9a110();               // whether the actor continues its package while the player is near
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

// src: string in the executable (console command table: IsContinuingPackagePCNear, condition function)
bool Cmd_IsContinuingPackagePCNear_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = (float)actor->FUN_140d9a110();
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("is continuing package near PC value %0.2f", result);
    return true;
}
}   // namespace f4m_1404ccf50

// @f4 0x1404ccfe0
namespace f4m_1404ccfe0 {
class NiAVObject;

// stand-in: the flame data a 3D model can have
struct FlameNodeData {
    bool CanHaveFlames() const { return (m_flags >> 4) & 1; }

    uint8_t pad00[0x18];
    uint32_t m_flags;                   // 18
};

FlameNodeData* FUN_141cadef0(NiAVObject* object);   // the flame data of a 3D model


// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual NiAVObject* vf460();        // 460: the reference's 3D

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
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

// src: string in the executable (console command table: CanHaveFlames, condition function)
bool Cmd_CanHaveFlames_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        FlameNodeData* data = FUN_141cadef0(params.m_actionRef->vf460());
        if (data && data->CanHaveFlames())
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("CanHaveFlames >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ccfe0
