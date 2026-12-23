// src/f4staging/f4blk_140e00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140e01000
namespace f4m_140e01000 {
// True when the 3-bit state at bits 25-27 of +0x130 is clear, FUN_140e03f90 agrees and bit 20 of +0x43c is clear.
// Real names unknown.

struct Object140e01000
{
    bool FUN_140e01000();
    bool FUN_140e03f90();
    bool IsBlocked() const { return blocked; }

    char unk000[0x130];
    uint32_t unk130Low : 25;     // 130
    uint32_t state : 3;
    uint32_t unk130High : 4;
    char unk134[0x43c - 0x134];
    uint32_t unk43cLow : 20;     // 43c
    uint32_t blocked : 1;
    uint32_t unk43cHigh : 11;
};

bool Object140e01000::FUN_140e01000()
{
    bool result = false;
    if (state == 0 && FUN_140e03f90() && !IsBlocked())
        result = true;
    return result;
}
}   // namespace f4m_140e01000

// @f4 0x140e01060
namespace f4m_140e01060 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class Actor
{
public:
    bool IsStaggered() const { return ((FieldAt<uint32_t>(this, 0x134) >> 9) & 1) != 0; }
    unsigned MeleeState() const { return (FieldAt<uint32_t>(this, 0x130) >> 25) & 7; }
    bool IsMeleeAttacking() const { return MeleeState() != 0; }
    bool CanParry() const;
};

// src: PC_PDB_2019 0x140e01060
bool Actor::CanParry() const
{
    bool canParry = false;
    const unsigned state = MeleeState();
    if (!IsMeleeAttacking() || (state != 1 && state != 2)) {
        if (!IsStaggered())
            canParry = true;
    }
    return canParry;
}
}   // namespace f4m_140e01060

// @f4 0x140e010a0
namespace f4m_140e010a0 {
struct Sub_140e010a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void GetBool(const void* key, bool* out);
};

struct Owner_140e010a0 {
    char pad00[0x48];
    Sub_140e010a0 sub;                  // 0x48
    char pad_[0x43c - 0x48 - sizeof(Sub_140e010a0)];
    uint32_t flags;                     // 0x43c
    bool Bit21() const { return (flags >> 21) & 1; }
};

extern char DAT_1458d5098;
extern char DAT_1458d50a0;

bool FUN_140e010a0(Owner_140e010a0* self, uint32_t which)
{
    if (!self->Bit21()) {
        switch (which) {
        case 0: {
            bool value = false;
            self->sub.GetBool(&DAT_1458d5098, &value);
            return value;
        }
        case 1: {
            bool value = false;
            self->sub.GetBool(&DAT_1458d50a0, &value);
            return value;
        }
        case 3:
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e010a0

// @f4 0x140e01130
namespace f4m_140e01130 {
// src: reasoned layout from this function: the object at +0x48 (slot 17 answers a query into a flag)
class FlagQueryTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(uint32_t query, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct FlagQueryOwner {
    uint8_t unk00[0x48];
    FlagQueryTarget target;   // 48
};

// src: the function's name is not known. Asks the +0x48 object's slot 17 for query 0x14, starting from true.
bool FUN_140e01130(FlagQueryOwner* owner)
{
    bool result = true;
    owner->target.v17(0x14, &result);
    return result;
}
}   // namespace f4m_140e01130

// @f4 0x140e01170
namespace f4m_140e01170 {
class Actor;
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t
{
    ATTACK_STATE_NONE = 0
};

class Actor_140e0a9f0
{
public:
    int ForEachAttackState(void** callback);
};

class Actor : public Actor_140e0a9f0
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    // src: PC_PDB_2019 0x140e01170
    void StopAttack(BGSEquipIndex aEquipIndex);
};

void FUN_140e08900(Actor* actor, BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM attackState);

void Actor::StopAttack(BGSEquipIndex aEquipIndex)
{
    if (aEquipIndex.uiIndex != 0xFFFFFFFF)
    {
        ATTACK_STATE_ENUM attackState = GetAttackState(aEquipIndex);
        FUN_140e08900(this, aEquipIndex, attackState);
    }
    else
    {
        Actor* actor = this;
        ForEachAttackState((void**)&actor);
    }
}
}   // namespace f4m_140e01170

// @f4 0x140e012e0
namespace f4m_140e012e0 {
struct BGSEquipIndex {
    uint32_t uiIndex;
};

struct BGSAttackData {
    uint8_t pad00[0x28];
    uint32_t flags;
};

template <class T>
struct NiPointer {
    T* m_pObject;
};

struct TESObjectWEAP;

struct BGSObjectInstanceT_TESObjectWEAP {
    uint8_t data[0x10];
};

struct RefCounted_140e012e0 {
    void** vtable;
    long count;
};

struct Actor {
    void FUN_140e00870(BGSEquipIndex aEquipIndex, int state, uint32_t info);
    BGSObjectInstanceT_TESObjectWEAP FUN_140e0c880(BGSEquipIndex aEquipIndex) const;
    void StartMeleeAttack(BGSEquipIndex aEquipIndex, NiPointer<BGSAttackData> const& arspAttackData);
};

struct CombatThreatMap {
    void FUN_1410a84d0(Actor* actor, BGSObjectInstanceT_TESObjectWEAP const& weapon, NiPointer<BGSAttackData> const& attackData);
};

extern CombatThreatMap* DAT_1458d3478;

// src: PC_PDB_2019 0x140e012e0
void Actor::StartMeleeAttack(BGSEquipIndex aEquipIndex, NiPointer<BGSAttackData> const& arspAttackData)
{
    uint32_t info = arspAttackData.m_pObject->flags >> 1;
    int state = (info & 1) != 0 ? 6 : 1;

    FUN_140e00870(aEquipIndex, state, info);

    BGSObjectInstanceT_TESObjectWEAP weapon = FUN_140e0c880(aEquipIndex);
    DAT_1458d3478->FUN_1410a84d0(this, weapon, arspAttackData);

    RefCounted_140e012e0* ref = *(RefCounted_140e012e0**)((uint8_t*)&weapon + 8);
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted_140e012e0*, int))ref->vtable[0])(ref, 1);
    }
}
}   // namespace f4m_140e012e0

// @f4 0x140e01370
namespace f4m_140e01370 {
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct TESObjectWEAP;

template<class T>
struct BGSObjectInstanceT
{
    T* ptr;
    uint64_t handle;
};

struct AIProcess;
struct Actor;

struct RefCountedWeaponInstance
{
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Actor
{
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess;

    void AnticipateMeleeAttack(BGSEquipIndex aEquipIndex);
};

extern "C" NiPoint3* FUN_140dffad0(Actor* actor, NiPoint3* result, BGSEquipIndex aEquipIndex);
extern "C" void FUN_140e3c930(AIProcess* process, BGSEquipIndex aEquipIndex, NiPoint3* position);
extern "C" BGSObjectInstanceT<TESObjectWEAP>* FUN_140e0c880(Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* result, BGSEquipIndex aEquipIndex);
extern "C" Actor* FUN_140e014e0(Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon);
extern "C" void FUN_140e00590(Actor* target, Actor* source);

// src: PC_PDB_2019 0x140e01370
void Actor::AnticipateMeleeAttack(BGSEquipIndex aEquipIndex)
{
    if (pCurrentProcess != 0)
    {
        NiPoint3 weaponPosition;
        NiPoint3* pos = FUN_140dffad0(this, &weaponPosition, aEquipIndex);
        FUN_140e3c930(pCurrentProcess, aEquipIndex, pos);
    }
    BGSObjectInstanceT<TESObjectWEAP> weapon;
    FUN_140e0c880(this, &weapon, aEquipIndex);
    Actor* target = FUN_140e014e0(this, &weapon);
    RefCountedWeaponInstance* instance = (RefCountedWeaponInstance*)weapon.handle;
    if (instance != 0 && _InterlockedDecrement(&instance->refCount) == 0)
    {
        instance->Release(1);
    }
    if (target != 0)
    {
        FUN_140e00590(target, this);
    }
}
}   // namespace f4m_140e01370

// @f4 0x140e01410
namespace f4m_140e01410 {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class Actor;

// The queue of tasks run on the main thread.  src: modding community (Buffout 4 PDB)
class TaskQueueInterface {
public:
    // TaskQueueInterface::QueueActorMeleeAttack  // src: modding community (Buffout 4 PDB)
    void FUN_140d596c0(Actor* actor, BGSEquipIndex equipIndex, bool power);
};

// The task queue singleton.  src: reasoned (.data)
extern TaskQueueInterface* DAT_145ac64f0;

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    void MeleeAttack(BGSEquipIndex equipIndex, bool power);
};

// Queues a melee attack with the weapon in this slot.  src: modding community (Buffout 4 PDB)
void Actor::MeleeAttack(BGSEquipIndex equipIndex, bool power)
{
    DAT_145ac64f0->FUN_140d596c0(this, equipIndex, power);
}
}   // namespace f4m_140e01410

// @f4 0x140e01440
namespace f4m_140e01440 {
// Does nothing (an empty override or callback).
void FUN_140e01440()
{
}
}   // namespace f4m_140e01440

// @f4 0x140e01450
namespace f4m_140e01450 {
class Actor;

bool FUN_140e01450(const Actor*)
{
    return false;
}
}   // namespace f4m_140e01450

// @f4 0x140e01460
namespace f4m_140e01460 {
class ActorValueInfo;

struct ActorValueList
{
    uint8_t unk00[0xd8];
    ActorValueInfo* tracked;
};

ActorValueList* FUN_14006b1f0();

class ActorValueOwner
{
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& info);
};

class InventoryItemOwner;

class TrackedActor
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual bool V192(bool arg);

    uint8_t unk08[0x50];
    ActorValueOwner actorValues;

    void FUN_140d78330(InventoryItemOwner* item, float amount, bool arg4, bool arg5);
    void FUN_140e01460(InventoryItemOwner* item, float amount);
};

void TrackedActor::FUN_140e01460(InventoryItemOwner* item, float amount)
{
    if (V192(false))
        return;
    ActorValueList* list = FUN_14006b1f0();
    if (actorValues.GetActorValue(*list->tracked) > 0.0f)
        return;
    FUN_140d78330(item, amount, true, false);
}
}   // namespace f4m_140e01460

// @f4 0x140e015c0
namespace f4m_140e015c0 {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x10];
	float f10;
	char pad14[0x18];
	unsigned int u2c;
};

float FUN_140dfe6f0(Object*, unsigned int);

void FUN_140e015c0(Object* apThis)
{
	float r0 = FUN_140dfe6f0(apThis, 0);
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 8;
	v1->f10 = r0;
	}
}
}   // namespace f4m_140e015c0

// @f4 0x140e01600
namespace f4m_140e01600 {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void FUN_140e70850(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_140e70580(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* FUN_140e78370(BGSEquipIndex equipIndex);
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    BGSAimModel* GetAimModel(BGSEquipIndex equipIndex);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// The aim model for one equip slot (none without AI).  src: modding community (Buffout 4 PDB)
BGSAimModel* Actor::GetAimModel(BGSEquipIndex equipIndex)
{
    if (currentProcess) {
        return currentProcess->FUN_140e78370(equipIndex);
    }
    return 0;
}
}   // namespace f4m_140e01600
