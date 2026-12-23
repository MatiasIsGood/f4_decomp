// src/f4staging/f4blk_1409b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x1409b6460
namespace f4m_1409b6460 {
struct Info_1409b6460
{
    char pad00[0x27];
    uint8_t blocked;                // 0x27
};

struct Holder_1409b6460
{
    char pad00[0x48];
    Info_1409b6460* info;           // 0x48
};

struct Object_1409b6460
{
    char pad00[0x328];
    Holder_1409b6460* holder;       // 0x328
};

struct Checker_1409b6460;

struct Options_1409b6460
{
    uint32_t bits;
    bool Test() const { return (bits & 1) != 0; }
    bool Has1() const { return (bits >> 1) & 1; }
    bool Has2() const { return (bits >> 2) & 1; }
    bool Has3() const { return (bits >> 3) & 1; }
};

bool FUN_14089e260(Holder_1409b6460* holder);
bool FUN_1409b6530(Checker_1409b6460* self, Object_1409b6460* object);
bool FUN_1410b1e70(Object_1409b6460* object);
bool FUN_1410b2080(Object_1409b6460* object);

bool FUN_1409b6460(Checker_1409b6460* self, Object_1409b6460* object, Options_1409b6460 flags)
{
    bool result = true;
    if (result && flags.Has1())
    {
        if (object->holder->info->blocked != 0)
            result = false;
    }
    if ((!flags.Has2() || FUN_1410b2080(object)) && (!flags.Has3() || FUN_1410b1e70(object)) && (!flags.Test() || FUN_1409b6530(self, object)))
    {
        if (FUN_14089e260(object->holder))
            result = false;
        return result;
    }
    return false;
}
}   // namespace f4m_1409b6460

// @f4 0x1409b6650
namespace f4m_1409b6650 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData()
    {
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        return this->size == 0 ? 0 : GetData() + this->size;
    }
};

template <class T>
class BSTArrayIterator
{
public:
    T* pCurrent;

    template <class A>
    explicit BSTArrayIterator(A& arArray)
    {
        pCurrent = arArray.size == 0 ? 0 : arArray.GetData();
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class Actor;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;

class CombatEventSource
{
public:
    char pad0000[0x30];
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

class CombatController : public CombatEventSource
{
public:
    template <class T>
    void NotifyGroupMembers(const T& arEvent, Actor* apIgnoreMember) throw();
};

class Actor
{
public:
    char pad0000[0x328];
    CombatController* pCombatController;
};

struct CombatControllerScoreFunctor
{
    bool operator()(const BSTTuple<float, CombatController*>& a, const BSTTuple<float, CombatController*>& b) const;
};

typedef BSTTuple<float, CombatController*> CombatControllerScore;
typedef BSTArray<CombatControllerScore, BSTArrayHeapAllocator> CombatControllerScoreArray;

class CombatSuppressiveFireRequest
{
public:
    CombatControllerScoreArray SuppressorArray;
    Actor* pActor;
    char pad0020[0x40 - 0x20];
    CombatSuppressiveFireBehavior* spBehavior;
    int eType;
    unsigned int Flags;
};

extern unsigned int FUN_1409b7020(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor,
    unsigned int auiLow,
    unsigned int auiHigh) throw();
extern void FUN_1409b71d0(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor,
    unsigned int auiLow,
    unsigned int auiHigh) throw();
extern bool FUN_1409b7e30(CombatEventSource* self, CombatSuppressiveFireRequest& arEvent) throw();

struct CombatLockRelease
{
    BSSpinLock* pLock;

    explicit CombatLockRelease(BSSpinLock& arLock) throw()
    {
        pLock = arLock.owningThread == GetCurrentThreadId() ? &arLock : 0;
        if (pLock)
            pLock->Unlock();
    }

    ~CombatLockRelease() throw()
    {
        if (pLock)
            pLock->Lock();
    }
};

static inline void SortControllers(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor) throw()
{
    if (arArray.size > 1)
    {
        unsigned int uiLast = arArray.size - 1;
        if (uiLast > 0)
        {
            unsigned int uiPivot = FUN_1409b7020(arArray, arFunctor, 0, uiLast);
            if (uiPivot)
                FUN_1409b71d0(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                FUN_1409b71d0(arArray, arFunctor, uiPivot + 1, uiLast);
        }
    }
}

class CombatTacticalUtilities
{
protected:
    static CombatSuppressiveFireBehavior* FindSuppressor(CombatSuppressiveFireRequest& arRequest);
};

// src: PC_PDB_2019 0x1409b6650
CombatSuppressiveFireBehavior* CombatTacticalUtilities::FindSuppressor(CombatSuppressiveFireRequest& arRequest)
{
    CombatLockRelease kRelease(arRequest.pActor->pCombatController->Lock);
    arRequest.pActor->pCombatController->NotifyGroupMembers(arRequest, 0);
    arRequest.Flags |= 0x20000000;
    SortControllers(arRequest.SuppressorArray, CombatControllerScoreFunctor());
    BSTArrayIterator<CombatControllerScore> it(arRequest.SuppressorArray);
    CombatControllerScore* pEnd = arRequest.SuppressorArray.end();
    for (; it.pCurrent != pEnd; ++it.pCurrent)
    {
        FUN_1409b7e30(it.pCurrent->second, arRequest);
        if (arRequest.spBehavior)
            break;
    }
    return arRequest.spBehavior;
}
}   // namespace f4m_1409b6650

// @f4 0x1409b67d0
namespace f4m_1409b67d0 {
struct Node_1409b67d0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b67d0* a_node, Node_1409b67d0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1409b67d0
{
    Node_1409b67d0* node;
};

uint32_t FUN_1409b67d0(NodeRef_1409b67d0* a_this, Node_1409b67d0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b67d0

// @f4 0x1409b6840
namespace f4m_1409b6840 {
struct Condition
{
    uint16_t operation;
    uint8_t valueType;
    uint8_t flags;
};

typedef uint8_t (*ConditionTest)(const Condition* condition, const Condition* input);
extern ConditionTest** DAT_145a5cf50;

struct ConditionVisitor
{
    const Condition* input;
    uint32_t FUN_1409b6840(const Condition* condition);
};

uint32_t ConditionVisitor::FUN_1409b6840(const Condition* condition)
{
    if (!(condition->flags & 0x80))
    {
        const Condition* operand = input;
        const uint8_t result = DAT_145a5cf50[condition->valueType][operand->valueType](condition, operand);
        if (result == (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1409b6840

// @f4 0x1409b68b0
namespace f4m_1409b68b0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        DAT_145a5cf50[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t FUN_1409b68b0(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1409b68b0

// @f4 0x1409b6980
namespace f4m_1409b6980 {
class WalkContext;

// src: reasoned name. What the walk fills: its found entry at +0x40.
struct WalkState {
    char unk00[0x40];
    void* found;  // 40
};

// src: reasoned name. A visitor holding the walk state.
struct WalkVisitor {
    WalkState* state;  // 00
};

// src: reasoned name. The item visited: its node at +8.
struct WalkItem {
    void* unk00;  // 00
    void* node;   // 08
};

void FUN_1409b7e30(void* node, WalkState* state);  // walks the node

// src: reasoned name (one instance of a visitor template). Walks the item's node and asks for the next item while
// nothing has been found.
bool FUN_1409b6980(WalkVisitor* visitor, WalkItem* item)
{
    FUN_1409b7e30(item->node, visitor->state);
    return visitor->state->found == 0;
}
}   // namespace f4m_1409b6980

// @f4 0x1409b69e0
namespace f4m_1409b69e0 {
extern "C" float FUN_1409b6040(void* a, void* b, void* c, void* d);

struct FUN_1409b69e0_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
    float* unk18;
    void** unk20;
};

extern "C" int FUN_1409b69e0(FUN_1409b69e0_Struct* self, void* param)
{
    float result = FUN_1409b6040(self->unk00, self->unk08, param, self->unk10);
    float* threshold = self->unk18;
    if (result > *threshold) {
        *threshold = result;
        *self->unk20 = param;
    }
    return 1;
}
}   // namespace f4m_1409b69e0

// @f4 0x1409b6c60
namespace f4m_1409b6c60 {
struct Array_1409b6c60 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

struct Holder_1409b6c60
{
    Array_1409b6c60* array;
};

int FUN_1409b6c60(Holder_1409b6c60* holder, const uint32_t* value)
{
    Array_1409b6c60* array = holder->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff)
        new ((uint32_t*)array->data + index) uint32_t(*value);
    return 1;
}
}   // namespace f4m_1409b6c60

// @f4 0x1409b6ce0
namespace f4m_1409b6ce0 {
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

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409b6ce0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b6ce0

// @f4 0x1409b6d60
namespace f4m_1409b6d60 {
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

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409b6d60(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b6d60

// @f4 0x1409b6df0
namespace f4m_1409b6df0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1409b6df0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409b6df0

// @f4 0x1409b6e10
namespace f4m_1409b6e10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409b6e10(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409b6e10

// @f4 0x1409b6e60
namespace f4m_1409b6e60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409b6e60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409b6e60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409b6e60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1409b6e60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409b6e60(void* context, Entry1409b6e60** item)
{
    EntryManager1409b6e60* manager = DAT_1438ccfd0;
    Entry1409b6e60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409b6e60

// @f4 0x1409b6eb0
namespace f4m_1409b6eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b6eb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409b6eb0

// @f4 0x1409b6f20
namespace f4m_1409b6f20 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" float FUN_1409b6040(void* a, void* b, void* c, void* d);

struct RefCounted_1409b6f20 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1409b6f20 {
    void* unk00;
    void* unk08;
    void* unk10;
    float* unk18;
    void** unk20;
};

extern "C" int FUN_1409b6f20(Cls_1409b6f20* self, void* a, void* b)
{
    void* result = nullptr;
    FUN_14000ab60(b, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        Cls_1409b6f20* inner = *reinterpret_cast<Cls_1409b6f20**>(self);
        float f = FUN_1409b6040(inner->unk00, inner->unk08, rbx, inner->unk10);
        float* pf = inner->unk18;
        if (f > *pf) {
            *pf = f;
            void** slot = inner->unk20;
            *slot = rbx;
        }
        RefCounted_1409b6f20* rc = reinterpret_cast<RefCounted_1409b6f20*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_1409b6f20

// @f4 0x1409b6fe0
namespace f4m_1409b6fe0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Makes sure there is room for count more 0x4-byte
// items, asking 0x141b10f40 for the larger capacity only when needed.
void FUN_1409b6fe0(HeapArrayForResize* array, uint32_t count)
{
    uint32_t needed = array->size + count;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        FUN_141b10f40(&static_cast<BSTArrayBase&>(*array), allocator, capacity, needed, 0x4);
    }
}
}   // namespace f4m_1409b6fe0
