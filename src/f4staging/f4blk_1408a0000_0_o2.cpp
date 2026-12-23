// src/f4staging/f4blk_1408a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1408a0170
namespace f4m_1408a0170 {
struct Entry;
struct EntryStore {
    void* unk00;
    void* unk08;
    void* unk10;
};
struct EntryState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock lock;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    EntryStore entries;
    Entry* current;
    Entry* previous;
};

void FUN_1400244d0(BSSpinLock*, unsigned int);
void FUN_1408a6450(EntryStore*, Entry* const*);
void FUN_1408a2910(EntryState*);

void FUN_1408a0170(EntryState* state, Entry* entry)
{
    BSSpinLock* lock = &state->lock;
    Entry* removed = entry;
    FUN_1400244d0(lock, 0);
    FUN_1408a6450(&state->entries, &entry);
    if (removed == state->current || removed == state->previous)
        FUN_1408a2910(state);
    if (lock) {
        const long count = lock->lockCount;
        const long remaining = count - 1;
        if (remaining == 0) {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1408a0170

// @f4 0x1408a0240
namespace f4m_1408a0240 {
extern float DAT_145ac7a08;

class CombatAimController
{
public:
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
    virtual void UpdateAimLocation();   // slot 13

    char pad08[0x10];
    NiPoint3 aimLocation;               // 0x18
    char pad24[0xc];
    uint32_t ownerID;                   // 0x30
    uint32_t flags;                     // 0x34
    float lastUpdateTime;               // 0x38

    bool Bit(uint32_t n) const { return ((flags >> n) & 1) != 0; }
};

// src: PC_PDB_2019 0x1408a0240
class CombatController
{
public:
    bool GetAimLocation(unsigned int auiOwnerID, NiPoint3& arAimLocation) const;

    char pad00[0x98];
    CombatAimController** aimControllers;   // 0x98
    uint32_t aimCapacity;                   // 0xa0
    uint32_t pad0a4;
    uint32_t aimCount;                      // 0xa8
};

bool CombatController::GetAimLocation(unsigned int auiOwnerID, NiPoint3& arAimLocation) const
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < aimCount; i++)
    {
        if (found != 0xffffffff)
            break;
        CombatAimController* controller = aimControllers[i];
        if (controller->ownerID == auiOwnerID && (uint8_t)(~(uint8_t)(controller->flags >> 1) & 1) && controller->Bit(0) && !controller->Bit(14))
        {
            if (!controller->Bit(4))
                found = i;
        }
    }
    if (found == 0xffffffff)
        return false;
    CombatAimController* controller = aimControllers[found];
    if (controller->lastUpdateTime < DAT_145ac7a08)
        controller->UpdateAimLocation();
    arAimLocation = controller->aimLocation;
    return true;
}
}   // namespace f4m_1408a0240

// @f4 0x1408a04e0
namespace f4m_1408a04e0 {
class ActorStance;
class CombatController;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class CombatBehaviorTree;
class TESCombatStyle;
class TESObjectREFR;
class TESForm;
class BSFixedString;
class HandleManager;

// src: modding community (packed reference count and handle index)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        const unsigned int count =
            _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (form header layout)
class TESForm
{
public:
    virtual ~TESForm();

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
    unsigned int : 32;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: RTTI (base types) and reasoned name (target position)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
    // Reference members before the transform are unresolved here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    NiPoint3 angle;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    bool HasValue() const { return this->bits != 0; }
};

template <class T>
class NiPointer
{
public:
    T* get() const { return pointer; }

    T* pointer;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
        NiPointer<T>& result);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern "C" const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 0x14088bb10
template <class T>
class CombatHandlePtrProxy
{
public:
    NiPointer<T> smartPointer;
    T* pointer;
    T* cachedObject;
    ActorHandle targetHandle;

    T* Resolve(unsigned int handleBits, T*& ownedObject)
    {
        if (handleBits != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
                targetHandle, smartPointer);
            ownedObject = smartPointer.get();
            pointer = ownedObject;
        }
        else
        {
            pointer = cachedObject;
        }
        return pointer;
    }
};

// src: reasoned name (the flag enables the controller's aim check)
class CombatAimController
{
public:
    virtual ~CombatAimController();
    virtual void Update();
    virtual bool CheckAim(float);
    virtual bool CheckAim(const NiPoint3&);
    virtual bool CheckAim(const NiPoint3&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, const NiPoint3&, TESObjectREFR&);
    virtual bool CheckExactAim(const ActorStance&, const NiPoint3&, const NiPoint3&);

    // Members before the flags are outside this partial declaration.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;
    unsigned int flags;

    bool HasExactAim() const { return ((flags >> 11) & 1u) != 0; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 0x14087a350 (event delegate map)
template <class Key, class Value>
class BSTHashMap
{
    // This unit only needs the storage size of the scatter table.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

class CombatDelegateBase;
template <class T, unsigned int N>
class BSTSmallArray;

class CombatEventSource
{
    BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2>*> registeredDelegates;
    BSSpinLock eventLock;
    uint64_t : 64;
};

enum COMBAT_STANCE : int;

class AITimer
{
    float startTime;
    float duration;
};

// src: PC_PDB_2019 0x1408a04e0
class CombatController : public CombatEventSource
{
public:
    bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const;
    bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation,
        const NiPoint3& arTargetLocation) const;

private:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// src: PC_PDB_2019 0x1408a04e0
bool CombatController::CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const
{
    ActorHandle handle = hTarget;
    Actor* cachedTarget = spCachedTarget.get();
    const ActorHandle* selectedHandle = &DAT_1438cce04;
    if (!cachedTarget)
        selectedHandle = &handle;
    const unsigned int handleBits = selectedHandle->bits;

    // Q14: Keep the cached pointer, handle, and owned reference as separate values.
    CombatHandlePtrProxy<Actor> sptarget;
    sptarget.cachedObject = cachedTarget;
    sptarget.smartPointer.pointer = nullptr;
    sptarget.targetHandle.bits = handleBits;

    Actor* ownedTarget = nullptr;
    Actor* target = sptarget.Resolve(handleBits, ownedTarget);

    CombatAimController* aimController = pActiveAimController;
    const NiPoint3& targetLocation = target->position;
    const bool result = aimController && aimController->HasExactAim()
        ? aimController->CheckExactAim(arStance, arLocation, targetLocation)
        : CheckLOS(arStance, arLocation, targetLocation);
    if (ownedTarget)
        ownedTarget->DecRefCount();
    return result;
}
}   // namespace f4m_1408a04e0

// @f4 0x1408a05d0
namespace f4m_1408a05d0 {
struct CombatController;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct CombatController
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x44];
    Object3* pActiveAimController; // +0xb0
    uint8_t padb8[0xc0];
    void* m178; // +0x178
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char vf6(void*, void*, void*);
    uint8_t pad8[0x2c];
    unsigned int m34; // +0x34
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


extern unsigned char DAT_1438cce04[];
void* FUN_140023870(void*, void*, void*, int);
unsigned char FUN_1408a07c0(CombatController*, void*, void*, void*);
void* FUN_140db8e40(void*, void*);

struct StackPair3_1408a05d0
{
    StackObj20 tmp2;
    int tmp3;
};

int FUN_1408a05d0(CombatController* apThis, void* arLocation, void* arTargetLocation)
{
    int tmp;
    StackPair3_1408a05d0 pair3;
    char tmp4;
    void* value;
    Object2* sub;
    int value3;
    Object4* value5;
    void* value6;
    void* result;
    void* result2;
    unsigned char result3;
    unsigned char result4;
    Object5* sub2;
    long result5;
    void* result6;
    tmp = apThis->m68;
    value = apThis->m178;
    pair3.tmp2.m10 = value;
    sub = (Object2*)(value != 0 ? (void*)(DAT_1438cce04) : (void*)(&tmp));
    value3 = sub->m0;
    pair3.tmp2.m0 = 0;
    pair3.tmp3 = value3;
    value5 = 0;
    value6 = value;
    if (value3 != 0)
    {
        result = FUN_140023870(&pair3.tmp3, &pair3.tmp2, arTargetLocation, value3);
        value5 = (Object4*)pair3.tmp2.m0;
        value6 = pair3.tmp2.m0;
    }
    pair3.tmp2.m8 = value6;
    result2 = FUN_140db8e40(value6, &tmp4);
    unsigned char value10;
    if ((&apThis->pActiveAimController)[0] != 0)
    {
        if ((((uint8_t)(apThis->pActiveAimController->m34 >> 11) & 1)) == 0)
        {
            goto L_9a;
        }
        result3 = (&apThis->pActiveAimController)[0]->vf6(result2, arLocation, arTargetLocation);
        value10 = result3;
    }
    else
    {
        L_9a: ;
        result4 = FUN_1408a07c0(apThis, result2, arLocation, arTargetLocation);
        value10 = result4;
    }
    if (value5 != 0)
    {
        sub2 = (Object5*)&value5->m20;
        result5 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            result6 = sub2->vf1();
        }
    }
    return value10;
}
}   // namespace f4m_1408a05d0

// @f4 0x1408a06c0
namespace f4m_1408a06c0 {
// The optional object consulted first; its report method is vtable slot 6.
// src: reasoned name
class CoveredTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Report(void* a, void* b, void* c);

    uint8_t m_pad08[0x2c];
    uint32_t m_flags;  // +0x34
};

// The owning request.  src: reasoned name
struct CoveredOwner {
    uint8_t m_pad00[0xb0];
    CoveredTarget* m_target;  // +0xb0
};

// Fallback used when the target is missing or not flagged.
// src: reasoned name
extern "C" void FUN_1408a07c0(void* owner);

// Reports through the optional target when it is present and flagged,
// otherwise forwards to the fallback.  src: reasoned name
void ReportCovered(CoveredOwner* self, void* a, void* b, void* c)
{
    CoveredTarget* target = self->m_target;
    if (target != NULL) {
        bool flagged = ((target->m_flags >> 11) & 1) != 0;
        if (flagged) {
            target->Report(a, b, c);
            return;
        }
    }
    FUN_1408a07c0(self);
}
}   // namespace f4m_1408a06c0

// @f4 0x1408a0a00
namespace f4m_1408a0a00 {
extern const void* const DAT_142c4a948[];
extern uint32_t FUN_141b10d80(void* array, void* functor, uint32_t capacity, uint32_t elemSize);

class CombatViewController;

class CombatController {
public:
    char pad00[0xC0];
    BSTArrayBase ViewControllerArray;
    char padD8[0x90];

    void AddViewController(CombatViewController* apViewController);
};

// src: PC_PDB_2019 0x1408a0a00
void CombatController::AddViewController(CombatViewController* apViewController)
{
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(this) + 0xC0);
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(DAT_142c4a948));
    functor[1] = array;
    uint32_t index = FUN_141b10d80(reinterpret_cast<uint8_t*>(array) + 0x10, functor, *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(array) + 8), 8);
    if (index != 0xFFFFFFFF) {
        void** slot = reinterpret_cast<void**>(*reinterpret_cast<void**>(array)) + index;
        if (slot)
            *slot = apViewController;
    }
}
}   // namespace f4m_1408a0a00

// @f4 0x1408a0a70
namespace f4m_1408a0a70 {
// The sub-object callback.  src: traced callee
extern "C" void FUN_1408a66d0(void* a1, void* a2);

// The owner's reset.  src: traced callee
extern "C" void FUN_1408a2c60(void* self);

// The owner.  src: reasoned name
struct CallOwner {
    uint8_t m_pad000[0xc0];
    uint8_t m_subField0c0[0x18];
    void* m_pField0d8;   // +0xd8
};

// Passes the argument by address and resets when it matches.  src: reasoned name
void FUN_1408a0a70(CallOwner* self, void* arg)
{
    void* saved = arg;
    FUN_1408a66d0((char*)self + 0xc0, &arg);

    if (saved == self->m_pField0d8)
        FUN_1408a2c60(self);
}
}   // namespace f4m_1408a0a70

// @f4 0x1408a0ac0
namespace f4m_1408a0ac0 {
struct Vec3_1408a0ac0
{
    float x;   
    float y;   
    float z;   
};

struct Source_1408a0ac0
{
    uint8_t unk00[0xd8];
    void* data;   
};

bool FUN_1408a0ac0(Source_1408a0ac0* source, Vec3_1408a0ac0* out)
{
    Vec3_1408a0ac0* src;
    if (source->data != 0)
        src = (Vec3_1408a0ac0*)((char*)source->data + 0x10);
    else
        src = out;

    out->x = src->x;
    out->y = src->y;
    out->z = src->z;

    return source->data != 0;
}
}   // namespace f4m_1408a0ac0

// @f4 0x1408a0b00
namespace f4m_1408a0b00 {
struct Local_1408a0b00
{
    uint8_t unk00[0x20];
};

struct Vtable_1408a0b00
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    bool (*unk30)(void* component, void* data, float value);
};

struct Component_1408a0b00
{
    Vtable_1408a0b00* vtable;
};

struct Object_1408a0b00
{
    uint8_t unk000[0xf8];
    Component_1408a0b00* unk0f8;
};

float FUN_140d864d0(void* arg);
void* FUN_14040bcb0(void* arg, Local_1408a0b00* local);

bool FUN_1408a0b00(Object_1408a0b00* object, void* arg)
{
    Component_1408a0b00* component = object->unk0f8;
    bool result = true;
    if (component)
    {
        Vtable_1408a0b00* vtable = component->vtable;
        float value = FUN_140d864d0(arg);
        Local_1408a0b00 local;
        void* data = FUN_14040bcb0(arg, &local);
        if (!vtable->unk30(object->unk0f8, data, value))
            result = false;
    }
    return result;
}
}   // namespace f4m_1408a0b00

// @f4 0x1408a0b90
namespace f4m_1408a0b90 {
struct Entry {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Update();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    float elapsed;
    float mark;
    uint32_t unk28;
    uint8_t active;
};

struct Group {
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Entry** entries;
    uint64_t unkE8;
    uint32_t count;
};

extern float DAT_145ac7a08;
void FUN_1408a2d40(Group* group);

void FUN_1408a0b90(Group* self)
{
    for (uint32_t i = 0; i < self->count; ++i) {
        self->entries[i]->mark = -1.0f;
        Entry* e = self->entries[i];
        if (DAT_145ac7a08 - e->elapsed >= e->mark && e->active)
            e->Update();
    }
    FUN_1408a2d40(self);
}
}   // namespace f4m_1408a0b90

// @f4 0x1408a0d40
namespace f4m_1408a0d40 {
extern uint32_t DAT_145a5cce0;
extern uint32_t DAT_145a5cce4;

void FUN_1408a2eb0(void*, void*, uint32_t);
uint32_t FUN_14108a550(const char*);

void FUN_1408a0d40(void* object, void* object2)
{
    if ((DAT_145a5cce4 & 1) == 0) {
        DAT_145a5cce4 |= 1;
        DAT_145a5cce0 = FUN_14108a550("CombatAreaHoldPosition");
    }
    FUN_1408a2eb0(object, object2, DAT_145a5cce0);
}
}   // namespace f4m_1408a0d40

// @f4 0x1408a0da0
namespace f4m_1408a0da0 {
class TESObjectREFR;
class MemoryManager;
struct Position {
    float x, y, z;
};
class BGSWorldLocation {
  public:
    Position position;
    void *world;
};
struct DebugSphere {
    unsigned short flags;
    unsigned char type, reserved;
    Position center;
    float radius;
};
namespace CombatMathUtilities {
class GenericShape {
public:
    unsigned short flags;
    unsigned char group, mode;
    unsigned char shapeData[156];
    GenericShape(const DebugSphere &sphere) { memcpy_s(this, sizeof(*this), &sphere, sizeof(sphere)); }
};
}
using CombatMathUtilities::GenericShape;
struct CombatArea {
    void *vtable;
    long referenceCount;
    char state[12];
    void *owner;
    char typeData[8];
    unsigned type;
};
struct CombatAreas {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class CombatController {
  public:
    char controllerState[224];
    CombatAreas CombatAreaArray;
    void AddDebugCombatArea(TESObjectREFR *apRef, const BGSWorldLocation &arWorldLocation, float afRadius);
};
extern unsigned char DAT_145a5cfb4;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_1408a2f50(CombatController *, unsigned);
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, unsigned __int64, unsigned, bool);
extern CombatArea *FUN_140ffbcf0(void *, CombatController *, TESObjectREFR *, const GenericShape &);
extern CombatArea *FUN_1408a70f0(void *, CombatController *, void *, const GenericShape &);

// src: PC_PDB_2019 0x1408a0da0
void CombatController::AddDebugCombatArea(TESObjectREFR *apRef, const BGSWorldLocation &arWorldLocation,
                                          float afRadius) {
    CombatAreas &areas = CombatAreaArray;
    unsigned found = ~0u;
    for (unsigned i = 0; i < areas.base.size && found == ~0u; ++i) {
        CombatArea *area = static_cast<CombatArea **>(areas.allocator.data)[i];
        if (!area->owner && area->type == 5)
            found = i;
    }
    FUN_1408a2f50(this, found);
    DebugSphere sphere = {0, DAT_145a5cfb4, 0, arWorldLocation.position, afRadius};
    CombatArea *area = 0;
    if (apRef) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void *storage = FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), 232, 0, false);
        if (storage) {
            area = FUN_140ffbcf0(storage, this, apRef, sphere);
        }
    } else {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void *storage = FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), 216, 0, false);
        if (storage) {
            area = FUN_1408a70f0(storage, this, arWorldLocation.world, sphere);
        }
    }
    area->type = 5;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&areas.allocator);
    unsigned index =
        areas.base.AddUninitialized(functor, areas.allocator.capacity, sizeof(area));
    if (index != ~0u) {
        CombatArea **slot = static_cast<CombatArea **>(areas.allocator.data) + index;
        if (slot) {
            *slot = area;
            _InterlockedIncrement(&area->referenceCount);
        }
    }
}
}   // namespace f4m_1408a0da0
