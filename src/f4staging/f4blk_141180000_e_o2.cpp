// src/f4staging/f4blk_141180000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14118e3f0
namespace f4m_14118e3f0 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_14118e3f0(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_14118e3f0

// @f4 0x14118e430
namespace f4m_14118e430 {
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

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_140e8f110(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by FUN_14118e430.
struct PointerAndMember_14118e430
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_14118e430(void* a_source);
};

void PointerAndMember_14118e430::FUN_14118e430(void* a_source)
{
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	FUN_140e8f110(&m_member, a_source);
}
}   // namespace f4m_14118e430

// @f4 0x14118ecd0
namespace f4m_14118ecd0 {
// Notifies the object, then, unless its state (1-4) is rejected by the per-state check, has the thread's current context handle
// the update.

class StatefulObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Notify();  // slot 5

	uint64_t unk08;   // 08
	uint32_t unk10;   // 10
	uint32_t state;   // 14
};

struct ThreadContext
{
	void FUN_1410c7be0();
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;  // the thread's context

struct StateUpdater
{
	bool FUN_1410bf000(uint32_t a_index);  // checks state index 0-3
	void FUN_14118ecd0();

	StatefulObject* object;  // 00
};

void StateUpdater::FUN_14118ecd0()
{
	object->Notify();
	uint32_t index = object->state - 1;
	if (index > 3 || FUN_1410bf000(index))
		DAT_146a8c8f0->FUN_1410c7be0();
}
}   // namespace f4m_14118ecd0

// @f4 0x14118ed30
namespace f4m_14118ed30 {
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
extern "C" float FUN_141241490(Actor* actor);
extern "C" float DAT_145ac7a08;
extern "C" unsigned DAT_145ad9e60;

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

// CombatBehaviorAdjustRange::Exit  // src: PC_PDB_2019 0x14118ed30
struct CombatBehaviorAdjustRange
{
    void Exit();
};

void CombatBehaviorAdjustRange::Exit()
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
        float delay = FUN_141241490(current);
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
        unsigned char* destination = (unsigned char*)timers->base + DAT_145ad9e60 + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14118ed30

// @f4 0x14118eea0
namespace f4m_14118eea0 {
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

void FUN_14118eea0(ObjectHolder* holder, void* source)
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
}   // namespace f4m_14118eea0

// @f4 0x14118ef30
namespace f4m_14118ef30 {
struct Node_14118ef30
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14118ef30* a_node, Node_14118ef30* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14118ef30
{
    Node_14118ef30* node;
};

uint32_t FUN_14118ef30(NodeRef_14118ef30* a_this, Node_14118ef30* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14118ef30

// @f4 0x14118efa0
namespace f4m_14118efa0 {
struct Node_14118efa0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14118efa0* a_node, Node_14118efa0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14118efa0
{
    Node_14118efa0* node;
};

uint32_t FUN_14118efa0(NodeRef_14118efa0* a_this, Node_14118efa0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14118efa0
