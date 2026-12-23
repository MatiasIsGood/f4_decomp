// src/f4staging/f4blk_140880000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14088e060
namespace f4m_14088e060 {
struct HashMap_14088e060
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14088a880(HashMap_14088e060* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14088dca0(HashMap_14088e060* map);

void FUN_14088e060(HashMap_14088e060* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14088a880(map, map->entries, keyHash, key, value, &result))
        FUN_14088dca0(map);
}
}   // namespace f4m_14088e060

// @f4 0x14088e190
namespace f4m_14088e190 {
extern float DAT_145ac7a08;  // the current game time, in seconds

// src: reasoned name. A timed object: it acts (vtable slot 13) once its duration has passed, unless finished.
class TimedActor {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void Act();  // 68

    bool IsRunning() const { return !((flags >> 1) & 1); }

    char unk08[0x2c];
    uint32_t flags;   // 34
    float start;      // 38
    float duration;   // 3C
};

// src: reasoned name. Acts once the duration has passed since the start, unless finished.
void FUN_14088e190(TimedActor* actor)
{
    if (DAT_145ac7a08 - actor->start >= actor->duration && actor->IsRunning()) {
        actor->Act();
    }
}
}   // namespace f4m_14088e190

// @f4 0x14088e1c0
namespace f4m_14088e1c0 {
// Does nothing (an empty override or callback).
void FUN_14088e1c0()
{
}
}   // namespace f4m_14088e1c0

// @f4 0x14088e1d0
namespace f4m_14088e1d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140887e30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1d0 {
    void FUN_14088e1d0(BehaviorThread14088e1d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1d0::FUN_14088e1d0(BehaviorThread14088e1d0* thread)
{
    FUN_140887e30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1d0

// @f4 0x14088e1e0
namespace f4m_14088e1e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140887e30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1e0 {
    void FUN_14088e1e0(BehaviorThread14088e1e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1e0::FUN_14088e1e0(BehaviorThread14088e1e0* thread)
{
    FUN_140887e30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1e0

// @f4 0x14088e1f0
namespace f4m_14088e1f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140887e30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1f0 {
    void FUN_14088e1f0(BehaviorThread14088e1f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1f0::FUN_14088e1f0(BehaviorThread14088e1f0* thread)
{
    FUN_140887e30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1f0

// @f4 0x14088e200
namespace f4m_14088e200 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Grenade_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_14088e200

// @f4 0x14088e230
namespace f4m_14088e230 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_14088e230(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_14088e230(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e230

// @f4 0x14088e240
namespace f4m_14088e240 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_14088e240(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_14088e240(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e240

// @f4 0x14088e250
namespace f4m_14088e250 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_14088e250(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_14088e250(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e250

// @f4 0x14088e260
namespace f4m_14088e260 {
extern void FUN_1410bf220(void* value);

void FUN_14088e260(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_14088e260

// @f4 0x14088e270
namespace f4m_14088e270 {
extern void FUN_1410bf220(void* value);

void FUN_14088e270(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_14088e270

// @f4 0x14088e280
namespace f4m_14088e280 {
extern void FUN_1410bf220(void* value);

void FUN_14088e280(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_14088e280

// @f4 0x14088e290
namespace f4m_14088e290 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_14088e290(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_14088e290

// @f4 0x14088e2b0
namespace f4m_14088e2b0 {
// src: reasoned name. A 0x18-byte item.
struct ScrapItem18 {
    char bytes[0x18];
};

// src: reasoned name. The iterator handed back (one item pointer).
struct ScrapItem18Iterator {
    ScrapItem18* item;
};

// src: reasoned name (the class exists only to make the target a member). A scrap-heap array of 0x18-byte
// items (block at +8, count at +0x18).
class ScrapItem18Array_14088e2b0 {
public:
    ScrapItem18Iterator FUN_14088e2b0();

    void* heap;          // 00
    ScrapItem18* data;   // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

// src: reasoned name (BSTArray<T>::end, one instance of the template). The iterator past the last item, or a
// null one when the array is empty.
ScrapItem18Iterator ScrapItem18Array_14088e2b0::FUN_14088e2b0()
{
    ScrapItem18Iterator result;
    result.item = size == 0 ? 0 : data + size;
    return result;
}
}   // namespace f4m_14088e2b0

// @f4 0x14088e2e0
namespace f4m_14088e2e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14088e2e0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14088e2e0

// @f4 0x14088e300
namespace f4m_14088e300 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14088e300(void **item);
};

bool HolderStub::FUN_14088e300(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14088e300

// @f4 0x14088e340
namespace f4m_14088e340 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_14088e340(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_14088e340(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14088e340

// @f4 0x14088e350
namespace f4m_14088e350 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14088e350(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14088e350

// @f4 0x14088e3a0
namespace f4m_14088e3a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14088e3a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14088e3a0

// @f4 0x14088e3f0
namespace f4m_14088e3f0 {
void FUN_1408957e0();
void FUN_1402f7b50(uint64_t, uint64_t, uint64_t);

uint32_t * FUN_14088e3f0(uint32_t *argument1)



{

  FUN_1408957e0();

  *argument1 = 0xff7fffff;

  argument1[1] = 0xff7fffff;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  argument1[2] = 0xff7fffff;

  argument1[3] = 0xff7fffff;

  *(uint64_t *)(argument1 + 8) = 0;

  FUN_1402f7b50((uint64_t)(argument1 + 10),(uint64_t)(0),(uint64_t)(0));

  argument1[0xe] = 0xffffffff;

  return argument1;

}
}   // namespace f4m_14088e3f0

// @f4 0x14088eee0
namespace f4m_14088eee0 {
struct Actor;
struct CombatHolder;
struct CombatContext;
struct CombatBehaviorContextGun;

// A 32-bit pointer handle.  // src: PDB 1.10.155
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer, saved actor and raw bits.
// src: PDB 1.10.155
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* volatile pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char DAT_1438cce04[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void __declspec(noalias) FUN_140023870(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
extern "C" void FUN_140e05100(Actor* actor, int state);                       // ChangeGunState

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void firstVirtual() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

// Actor state words.  // src: PDB 1.10.155
struct ActorState
{
    void* vtable;
    unsigned moveFlags;
    volatile unsigned actionFlags;  // nStance at bits 11-13, nGunState at bits 14-17
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
    char pad30[0xF8];
    ActorState actorState;  // src: PDB 1.10.155
};

struct CombatHolder
{
    char pad0[0x68];
    CombatContext* context;
};

struct CombatContext
{
    char pad0[0x68];
    unsigned handleBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct CombatState
{
    char pad0[0x158];
    CombatHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* DAT_146a8c8f0;

struct CombatBehaviorContextGun
{
    void Exit();  // src: PC_PDB_2019 0x14088eee0
};

// CombatBehaviorContextGun::Exit  // src: PC_PDB_2019 0x14088eee0
void CombatBehaviorContextGun::Exit()
{
    CombatState* state = DAT_146a8c8f0;
    CombatContext* context = state->holder->context;

    unsigned rawBits = context->handleBits;
    Actor* attacker = context->attacker;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;

    ActorHandle* selected = (ActorHandle*)DAT_1438cce04;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        FUN_140023870(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && (unsigned)(((current->actorState.actionFlags >> 11) & 7) - 2) > 3 &&
        ((((current->actorState.actionFlags >> 14) & 0xF) - 6) & 0xFFFFFFFDu) == 0)
        FUN_140e05100(current, 0);

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14088eee0

// @f4 0x14088efe0
namespace f4m_14088efe0 {
struct WeaponFlags
{
	uint32_t pad00_10 : 11;
	uint32_t flag11 : 1;
	uint32_t pad12_14 : 3;
	uint32_t flag15 : 1;
	uint32_t pad16_31 : 16;
};

struct TESObjectWEAP
{
	struct InstanceData
	{
		bool IsFlag15() const { return flags.flag15 != 0; }
		bool IsFlag11() const { return flags.flag11 != 0; }

		uint64_t unk00[0x110 / 8];
		WeaponFlags flags;
	};

	bool IsFlag15() const { return flags.flag15 != 0; }
	bool IsFlag11() const { return flags.flag11 != 0; }

	uint64_t unk00[0x2a8 / 8];
	WeaponFlags flags;
};

template <class T>
struct BGSObjectInstanceT
{
	T* object;
	typename T::InstanceData* instanceData;

	bool IsFlag15() const
	{
		return instanceData ? instanceData->IsFlag15() : object->IsFlag15();
	}

	bool IsFlag11() const
	{
		return instanceData ? instanceData->IsFlag11() : object->IsFlag11();
	}
};

template <class T>
class CombatBehaviorContext
{
};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	enum ATTACK_TYPE
	{
		ATTACK_TYPE_0 = 0,
		ATTACK_TYPE_1 = 1,
		ATTACK_TYPE_2 = 2
	};

	ATTACK_TYPE GetAttackType() const;

	uint64_t TargetUpdateTimer;
	uint64_t GunStateUpdateTimer;
	void* spAimController;
	void* spSuppressionAimController;
	void* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	uint32_t EquipIndex;
};

// src: PC_PDB_2019 0x14088efe0
CombatBehaviorContextGun::ATTACK_TYPE CombatBehaviorContextGun::GetAttackType() const
{
	if (Weapon.IsFlag15())
	{
		return ATTACK_TYPE_1;
	}
	if (Weapon.IsFlag11())
	{
		return ATTACK_TYPE_2;
	}
	return ATTACK_TYPE_0;
}
}   // namespace f4m_14088efe0
