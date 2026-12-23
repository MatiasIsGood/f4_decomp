// src/f4staging/f4blk_141180000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14118b000
namespace f4m_14118b000 {
// FUN_14118b000: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14118b000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14118b000 {
    uint64_t unk00;  // 00

    bool FUN_14118b000(const Other_14118b000* a_other);
};

bool Object_14118b000::FUN_14118b000(const Other_14118b000* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14118b000

// @f4 0x14118b010
namespace f4m_14118b010 {
class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14118b010(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14118b010

// @f4 0x14118b020
namespace f4m_14118b020 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14118b020(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14118b020

// @f4 0x14118b040
namespace f4m_14118b040 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14118b040(void **item);
};

bool HolderStub::FUN_14118b040(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14118b040

// @f4 0x14118b080
namespace f4m_14118b080 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14118b080(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14118b080

// @f4 0x14118b090
namespace f4m_14118b090 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14118b090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14118b090

// @f4 0x14118b0e0
namespace f4m_14118b0e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14118b0e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14118b0e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14118b0e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14118b0e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14118b0e0(void* context, Entry14118b0e0** item)
{
    EntryManager14118b0e0* manager = DAT_1458cd0a0;
    Entry14118b0e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14118b0e0

// @f4 0x14118b130
namespace f4m_14118b130 {
struct Object
{
	unsigned __int64 u0;
};
void FUN_141192a40(Object* apThis);

Object* FUN_14118b130(Object* apThis)
{
	FUN_141192a40(apThis);
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_14118b130

// @f4 0x14118b160
namespace f4m_14118b160 {
class Counted {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray_141195790 {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray_141195790* GetSingletonArray_141195790();

class CombatBehaviorContextRangedMovement {
public:
    Counted* owner;
    ~CombatBehaviorContextRangedMovement();
};

// src: PC_PDB_2019 0x14118b160
CombatBehaviorContextRangedMovement::~CombatBehaviorContextRangedMovement()
{
    CombatBehaviorContextRangedMovement* self = this;
    Counted* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray_141195790* array = GetSingletonArray_141195790();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace f4m_14118b160

// @f4 0x14118b510
namespace f4m_14118b510 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_141195ae0();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_14118b510(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141195ae0();
	FUN_14108bbf0(auiArg1, apThis->u0);
}
}   // namespace f4m_14118b510

// @f4 0x14118b540
namespace f4m_14118b540 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObject_14118b540;

void FUN_141195650(LoadedObject_14118b540* a_object, LoadSource* a_source);

// Loads the first part through FUN_141195650, then the object pointer at +0 from the source.
class LoadedObject_14118b540
{
public:
	void FUN_14118b540(LoadSource* a_source);

	NiPointer<NiRefObject> m_object;  // 00
};

void LoadedObject_14118b540::FUN_14118b540(LoadSource* a_source)
{
	FUN_141195650(this, a_source);
	m_object = FUN_14108b190(a_source);
}
}   // namespace f4m_14118b540

// @f4 0x14118be10
namespace f4m_14118be10 {
// Updates the node (virtual slot 5), then, unless its state (+0x14) is one of 1..4 and FUN_1410bf000 disagrees,
// signals the thread's current context (thread-local at +0x8f0, FUN_1410c7be0). Real names unknown.

struct ThreadContext14118be10;
void FUN_1410c7be0(ThreadContext14118be10* context);

// The thread's current context object (a field of the thread-local block).
extern __declspec(thread) ThreadContext14118be10* DAT_146a8c8f0;

class Node14118be10
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();   // slot 5

    char unk08[0x14 - 0x08];
    uint32_t state;   // 14
};

struct Runner14118be10
{
    void Step();
    bool FUN_1410bf000();

    Node14118be10* node;   // 00
};

void Runner14118be10::Step()
{
    node->Update();
    if (node->state - 1 > 3 || FUN_1410bf000())
        FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14118be10

// @f4 0x14118be70
namespace f4m_14118be70 {
extern "C" unsigned DAT_1467347b4;  // _tls_index

struct Actor;
struct CombatPath;

// A pointer handle: its 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char DAT_1438cce04[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void FUN_140023870(ActorHandle* handle, CombatHandlePtr* result);
extern "C" void FUN_14089ed60(void* controller);
extern "C" float FUN_141241430(Actor* actor);
extern "C" float DAT_145ac7a08;
extern "C" unsigned DAT_145ad9e28;

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;
};

// src: PDB 1.10.155
struct CombatContact
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct CombatBehaviorController
{
    char pad0[0x68];
    CombatContact* pContact;
};

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x14];
    unsigned stateFlag;
    char pad14C[0xC];
    CombatBehaviorController* pController;
};

extern "C" __declspec(thread) ThreadCombatState* DAT_146a8c8f0;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

// CombatBehaviorStrafe::Exit  // src: PC_PDB_2019 0x14118be70
struct CombatBehaviorStrafe
{
    void Exit();
};

void CombatBehaviorStrafe::Exit()
{
    FUN_14089ed60(DAT_146a8c8f0->pController->pContact);

    CombatContact* contact = DAT_146a8c8f0->pController->pContact;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)DAT_1438cce04;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        FUN_140023870(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && DAT_146a8c8f0->stateFlag != 1)
    {
        float delay = FUN_141241430(current);
        ThreadCombatState* state = DAT_146a8c8f0;
        CombatTimerArray* timers = state->timerArray;

        CombatTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[state->timerIndex].offset;

        TimerValue value;
        value.fTimer = DAT_145ac7a08;
        value.fTargetTime = delay;
        unsigned char* destination = (unsigned char*)timers->base + DAT_145ad9e28 + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14118be70

// @f4 0x14118bfe0
namespace f4m_14118bfe0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* FUN_14108b190(void* source);

void FUN_14118bfe0(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = FUN_14108b190(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace f4m_14118bfe0
