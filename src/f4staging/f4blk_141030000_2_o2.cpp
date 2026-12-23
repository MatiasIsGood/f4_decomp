// src/f4staging/f4blk_141030000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141032000
namespace f4m_141032000 {
void FUN_140dfe540(void*, int);

int FUN_141032000(void* apArg1)
{
    FUN_140dfe540(apArg1, 2);
    return 1;
}
}   // namespace f4m_141032000

// @f4 0x141032050
namespace f4m_141032050 {
struct WorldPoint
{
    float x;
    float y;
    float z;
    const void* worldspace;
};

struct Scale3
{
    float x;
    float y;
    float z;
};

struct PointQuery
{
    const WorldPoint* origin;
    const Scale3* scale;
};

union StoredFloat
{
    uint32_t bits;
    float value;
};

struct PointCandidate
{
    uint8_t recordState[0x0c];
    uint32_t flags;
    uint64_t key;
    WorldPoint first;
    uint8_t routingState[0x48];
    WorldPoint second;
    uint8_t cachedState[0x20];
    StoredFloat firstScore;
    StoredFloat secondScore;
};

extern float DAT_143723d08;
float FUN_140390e40(const WorldPoint* candidate, const WorldPoint* origin, const Scale3* scale);

uint32_t FUN_141032050(const PointQuery* query, PointCandidate* candidate)
{
    StoredFloat firstScore;
    StoredFloat secondScore;
    firstScore.bits = candidate->firstScore.bits;
    secondScore.bits = candidate->secondScore.bits;
    const WorldPoint* closest = firstScore.value > secondScore.value ? &candidate->first : &candidate->second;
    const float radius = DAT_143723d08;
    const float distanceSquared = FUN_140390e40(closest, query->origin, query->scale);
    if (!(distanceSquared >= radius * radius))
    {
        candidate->flags |= 0x400000;
    }
    return 1;
}
}   // namespace f4m_141032050

// @f4 0x1410320e0
namespace f4m_1410320e0 {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	char pad00[0x328];
	unsigned __int64 u328;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x24];
	float f24;
};

unsigned char FUN_140d89c60(Arg1*);
unsigned char FUN_1408a1120(unsigned __int64, Type2_0*, float);

unsigned int FUN_1410320e0(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_140d89c60(apArg1);
	if ((unsigned char)r0)
	{
	unsigned __int64 v0 = apArg1->u328;
	if (v0)
	{
	unsigned __int64 v1 = r0;
	unsigned char r1 = FUN_1408a1120(v0, apThis->p0, apThis->p0->f24);
	unsigned __int64 v2 = r1;
	if ((unsigned char)v2)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace f4m_1410320e0

// @f4 0x141032140
namespace f4m_141032140 {
struct Actor_141032140
{
    char pad00[8];
    void* link;         // 0x08
    float x;            // 0x10
    float y;            // 0x14
    float z;            // 0x18
};

extern float DAT_14371d1e0;
extern float DAT_14371d228;
extern float DAT_14371d1f8;
extern float DAT_14371d210;

float FUN_141032140(void* self, Actor_141032140* a, Actor_141032140* b)
{
    float scale;
    if (a->link == b->link)
        scale = a->link ? DAT_14371d1e0 : DAT_14371d228;
    else if (a->link && b->link)
        scale = DAT_14371d1f8;
    else
        scale = DAT_14371d210;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return (dy * dy + dx * dx + dz * dz) * scale * scale;
}
}   // namespace f4m_141032140

// @f4 0x1410321d0
namespace f4m_1410321d0 {
void FUN_141032140(int, void*, void*);

void FUN_1410321d0(void* apArg1, void* apArg2)
{
    FUN_141032140(0, apArg1, apArg2);
}
}   // namespace f4m_1410321d0

// @f4 0x1410321f0
namespace f4m_1410321f0 {
// FUN_1410321f0: returns the address of FUN_1410321d0.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void FUN_1410321d0();
void* FUN_1410321f0(void* self) { return (void*)&FUN_1410321d0; }
}   // namespace f4m_1410321f0

// @f4 0x141032200
namespace f4m_141032200 {
// A plain element of the array.
struct Element {
    uint64_t unk00;
};

// An array of plain elements, laid out as the engine's dynamic array.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Destroys the elements and keeps the storage.
    void clear()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            size = 0;
        }
    }
};

struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    ElementArray items;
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
    float bestDistance;
};

struct EntryResetter {
    uint32_t FUN_141032200(Entry* entry);
};

// Resets an entry: empties its item array and puts its best distance back to the largest float. Always returns 1
// so the walk goes on.
uint32_t EntryResetter::FUN_141032200(Entry* entry)
{
    entry->items.clear();
    entry->bestDistance = FLT_MAX;
    return 1;
}
}   // namespace f4m_141032200

// @f4 0x141032230
namespace f4m_141032230 {
// src: reasoned name. Conditional counter reset, always a float reset, return 1.
struct S
{
    char pad00[0x10];     // 0
    void* field10;        // 0x10
    char pad18[8];        // 0x18
    int field20;          // 0x20
    char pad24[0x6c];     // 0x24
    volatile float field90;  // 0x90 - volatile member pins store order
};

int FUN_141032230(S* self)
{
    if (self->field10)
        self->field20 = 0;
    self->field90 = 3.4028234663852886e38f;
    return 1;
}
}   // namespace f4m_141032230

// @f4 0x141032260
namespace f4m_141032260 {
// FUN_141032260: returns the address of FUN_141032230.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void FUN_141032230();
void* FUN_141032260(void* self) { return (void*)&FUN_141032230; }
}   // namespace f4m_141032260

// @f4 0x141032270
namespace f4m_141032270 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141032270(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141032270

// @f4 0x141032290
namespace f4m_141032290 {
// src: PC_PDB_2019 0x141032290

class Actor;
class CombatMember;
class BSScrapArrayAllocator;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    bool IsFleeing();
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p) {
        if (m_pObject) _InterlockedIncrement(&m_pObject->m_refObject.m_refCount);
    }
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject) {
        if (m_pObject) _InterlockedIncrement(&m_pObject->m_refObject.m_refCount);
    }
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <unsigned B, unsigned S>
class BSUntypedPointerHandle {
public:
    unsigned int bits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    H h;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};

template <class T>
class CombatHandlePtr {
public:
    T* spObject;
    T* pObject;
    CombatHandlePtr(T* p) throw() : spObject(p), pObject(p) {}
    CombatHandlePtr(const CombatHandlePtr& o) throw() : spObject(o.spObject), pObject(o.pObject) {}
};

class CombatMember {
public:
    BSPointerHandle<Actor> m_handle;
};

struct CombatStrengthActorData {
    char pad[0x10];
    float fStrength;
    char pad2[0x4];
};

template <class T, class Allocator>
class BSTArray {
public:
    void* pScrapHeap;
    T* data;
    uint32_t capacity;
    uint32_t size;

    template <class A1, class A2>
    unsigned int Add(A1 a1, A2 a2);
};

class CombatGroup {
public:
    char pad[0x80];
    float fMemberTotalHealth;
};

struct LambdaState {
    BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>* m_pArray;
    CombatGroup* m_pGroup;
};

// src: PC_PDB_2019 0x141032290
int FUN_141032290(LambdaState* aState, CombatMember* arMember)
{
    BSPointerHandle<Actor> handle = arMember->m_handle;
    NiPointer<Actor> spmember;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spmember);
    Actor* member = spmember.m_pObject;
    if (member) {
        if (!member->IsFleeing()) {
            _InterlockedIncrement(&member->m_refObject.m_refCount);
            member = spmember.m_pObject;
            unsigned int idx = aState->m_pArray->Add<CombatMember*, CombatHandlePtr<Actor> >(
                arMember, CombatHandlePtr<Actor>(member));
            aState->m_pGroup->fMemberTotalHealth += aState->m_pArray->data[idx].fStrength;
        }
        releaseActor(member);
    }
    return 1;
}
}   // namespace f4m_141032290

// @f4 0x141032380
namespace f4m_141032380 {
typedef uint64_t code_t(...);

uint64_t FUN_140023740(uint64_t, uint64_t);
unsigned char FUN_140d97220(uint64_t);
uint32_t FUN_141033090(int64_t a1, uint64_t a2, int64_t* __restrict a3);

int FUN_141032380(int64_t* a1, int32_t* __restrict a2)
{
    uint64_t l6;
    int i2;
    unsigned char c4;
    uint32_t h10[2];
    uint32_t u5;
    uint64_t s28[2];
    int64_t s18[2];

    h10[0] = *a2;
    s28[0] = 0;
    FUN_140023740((uint64_t)(h10), (uint64_t)(s28));
    l6 = s28[0];
    if (0 != s28[0]) {
        c4 = FUN_140d97220(s28[0]);
        if (c4 == 0) {
            _InterlockedIncrement((long*)(0x28u + l6));
            l6 = s28[0];
            s18[0] = l6;
            s18[1] = l6;
            u5 = FUN_141033090(*a1, (uint64_t)(a2), s18);
            *(float*)(0x8c + a1[1]) =
                *(float*)(*(int64_t*)(*a1 + 8) + 0x10 + (uint64_t)u5 * 0x18) +
                *(float*)(a1[1] + 0x8c);
        }
        int64_t* sub90 = (int64_t*)(0x20 + l6);
        i2 = _InterlockedExchangeAdd((long*)(1 + sub90), -0x1);
        if (0 == (i2 - 1U & 0x3ff)) {
            (**(code_t**)(*sub90 + 8))(sub90);
        }
    }
    return 1;
}
}   // namespace f4m_141032380

// @f4 0x141032460
namespace f4m_141032460 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ACTOR_COMBAT_STATE
{
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCHING = 2,
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool IsFleeing() throw();
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first, then its two strength values; field names assumed)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    float fAttackStrength;    // 0x04
    float fDefendStrength;    // 0x08
    char cData0C[0x0c];
};

// src: PC_PDB_2019 (CombatGroup: the group's strengths at 0x84 and 0x88; field names assumed)
class CombatGroup
{
public:
    char cData00[0x84];
    float fAttackStrength;    // 0x84
    float fDefendStrength;    // 0x88
};

// The functor that adds the strength of every member that is not fleeing to the group's.
struct AddMemberStrengthFunctor
{
    BSContainer::ForEachResult FUN_141032460(CombatMember& arMember) const;

    CombatGroup* pGroup;
};

// src: reasoned from the code 0x141032460
BSContainer::ForEachResult AddMemberStrengthFunctor::FUN_141032460(CombatMember& arMember) const
{
    ActorPtr spmember(arMember.hActor);
    if (spmember && !spmember->IsFleeing())
    {
        pGroup->fAttackStrength += arMember.fAttackStrength;
        pGroup->fDefendStrength += arMember.fDefendStrength;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_141032460

// @f4 0x141032520
namespace f4m_141032520 {
// src: PC_PDB_2019 0x141032520

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool FUN_140023740(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    bool FUN_140d97220(Actor* aThis);
}
struct LambdaState { Actor* m_pActor; };
struct CombatTarget {
    BSPointerHandle m_handle;
    float m_f0x4;
    float m_f0x8;
};

// src: PC_PDB_2019 0x141032520
int FUN_141032520(LambdaState* aState, CombatTarget const* arCombatTarget)
{
    BSPointerHandle handle = arCombatTarget->m_handle;
    NiPointer<Actor> sptarget;
    FUN_140023740(handle, sptarget);
    Actor* target = sptarget.m_pObject;
    if (target) {
        if (!FUN_140d97220(target)) {
            aState->m_pActor->m_f0x90 += arCombatTarget->m_f0x4;
            aState->m_pActor->m_f0x94 += arCombatTarget->m_f0x8;
        }
        releaseActor(target);
    }
    return 1;
}
}   // namespace f4m_141032520

// @f4 0x1410325e0
namespace f4m_1410325e0 {
class CombatSearchLocation
{
public:
    float GetScore() const;
    bool QFlag0() const { return (ucFlags & 1) != 0; }
    char pad00[0x18];
    uint32_t uiTargetID;
    int32_t eType;
    char pad20[8];
    unsigned char ucFlags;
};

extern Setting* DAT_1437b83e8[];    // pCombatSearchLocationScoreArray
extern Setting* DAT_1437b8408[4];   // pCombatSearchLocationPriorityScoreArray

inline int GetScorePriority(float afScore)
{
    for (int i = 3; i > 0; --i)
        if (afScore >= DAT_1437b8408[i]->uValue.f) return i;
    return 0;
}

struct TargetRef { uint32_t uiID; };

// The lambda's closure: one capture by reference.
struct Lambda_1410325e0
{
    bool FUN_1410325e0(const CombatSearchLocation& arLocation) const;
    const TargetRef* const& rpTarget;
};

// src: PC_PDB_2019 0x1410325e0 (<lambda_9bc4a40ed05a0dbc34cb7b94248a7f3b>::operator())
bool Lambda_1410325e0::FUN_1410325e0(const CombatSearchLocation& arLocation) const
{
    return arLocation.uiTargetID == rpTarget->uiID && GetScorePriority(DAT_1437b83e8[arLocation.eType]->uValue.f) >= 2 && !arLocation.QFlag0() && arLocation.GetScore() > 0.0f;
}
}   // namespace f4m_1410325e0

// @f4 0x141032680
namespace f4m_141032680 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141032680(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141032680

// @f4 0x141032700
namespace f4m_141032700 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141032700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141032700

// @f4 0x1410327b0
namespace f4m_1410327b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410327b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410327b0

// @f4 0x1410327d0
namespace f4m_1410327d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410327d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410327d0

// @f4 0x141032820
namespace f4m_141032820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141032820(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141032820

// @f4 0x141032870
namespace f4m_141032870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141032870(ManagedObject* const& object)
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
}   // namespace f4m_141032870

// @f4 0x1410328f0
namespace f4m_1410328f0 {
struct EntryFilter1410328f0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1410328f0(const EntryFilter1410328f0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1410328f0

// @f4 0x141032930
namespace f4m_141032930 {
void FUN_1400115b0(void* apArg1);

int FUN_141032930(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141032930

// @f4 0x141032960
namespace f4m_141032960 {
typedef uint64_t code_t(...);

struct Object;
struct Object2;

struct Object
{
    void* ctx; // +0x0
};

struct Object2
{
    void* member; // +0x0
    void* reserved; // +0x8
};

void* FUN_140023740(void*, void*);
int32_t FUN_1410315b0(void*, void*);

int32_t FUN_141032960(Object** a1, int32_t* a2)
{
    uint32_t handle;
    Object2 sp;
    handle = (uint32_t)*a2;
    sp.member = 0;
    FUN_140023740(&handle, &sp);
    void* smartPtr = sp.member;
    int32_t result;
    if (smartPtr != 0)
    {
        result = FUN_1410315b0(*a1, smartPtr);
        uint8_t* sub = (uint8_t*)smartPtr + 0x20;
        long oldCount = _InterlockedExchangeAdd((long*)(sub + 8), -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            code_t** vtable = *(code_t***)sub;
            vtable[1](sub);
        }
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_141032960

// @f4 0x141032af0
namespace f4m_141032af0 {
struct Form_141032af0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141032af0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141032af0** form);

struct Functor_141032af0
{
    const uint8_t* formType;
    Collector_141032af0** collector;

    uint32_t operator()(Form_141032af0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141032af0(Functor_141032af0* self, Form_141032af0** form)
{
    return (*self)(form);
}
}   // namespace f4m_141032af0

// @f4 0x141032b40
namespace f4m_141032b40 {
void FUN_14103c880(void* apThis, void* apA, void* apB);

int FUN_141032b40(char** apThis, void* apA)
{
	FUN_14103c880(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_141032b40

// @f4 0x141032c00
namespace f4m_141032c00 {
void FUN_141032c20(void* apThis);

void* FUN_141032c00(void* apThis)
{
	FUN_141032c20(apThis);
	return apThis;
}
}   // namespace f4m_141032c00

// @f4 0x141032c20
namespace f4m_141032c20 {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Scrap-heap array of 4-byte values.
struct ScrapValueArray : BSScrapArrayAllocator, BSTArrayBase {
    ScrapValueArray* FUN_141032c20(uint32_t reserveCount, uint32_t fillCount, uint32_t value);
    void FUN_14103a690(const uint32_t& value, uint32_t count);
};

// Constructs an empty array, reserves room for reserveCount values and, if that worked, appends fillCount copies of value.
ScrapValueArray* ScrapValueArray::FUN_141032c20(uint32_t reserveCount, uint32_t fillCount, uint32_t value)
{
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (FUN_141b10d50(this, functor, reserveCount, sizeof(uint32_t)))
        FUN_14103a690(value, fillCount);
    return this;
}
}   // namespace f4m_141032c20

// @f4 0x141032cb0
namespace f4m_141032cb0 {
void FUN_141032cd0(void* apThis);

void* FUN_141032cb0(void* apThis)
{
	FUN_141032cd0(apThis);
	return apThis;
}
}   // namespace f4m_141032cb0

// @f4 0x141032cd0
namespace f4m_141032cd0 {
// A scrap-heap array of floats: the allocator followed by the element count.  src: PDB 1.10.155
struct ScrapFloatArray : BSScrapArrayAllocator
{
    BSTArrayBase base;  // 0x18
};

extern "C" const void* DAT_142c49db8[];
extern "C" void FUN_141b10d00(BSTArrayBase* base);
extern "C" bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t reserveSize, uint32_t itemSize);
extern "C" void FUN_14103a740(ScrapFloatArray* array, const float* item, uint32_t count);

// Constructor of BSTArray<float, BSScrapArrayAllocator>  // src: PDB 1.10.155
// Reserves aiReserveSize slots, then fills aiInitialSize of them with aP0.
ScrapFloatArray* __fastcall BSTArrayScrapFloatCtor(ScrapFloatArray* self, uint32_t aiReserveSize, uint32_t aiInitialSize, float aP0)
{
    self->heap = nullptr;
    self->data = nullptr;
    self->capacity = 0;
    FUN_141b10d00(&self->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    if (FUN_141b10d50(&self->base, &functor, aiReserveSize, 4))
        FUN_14103a740(self, &aP0, aiInitialSize);
    return self;
}
}   // namespace f4m_141032cd0

// @f4 0x141032d60
namespace f4m_141032d60 {
extern "C" void* FUN_14103c460(void* self);

struct Cls_141032d60 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t FUN_141032d60(Cls_141032d60* self, uint32_t a, uint32_t b, float c)
{
    void* p = FUN_14103c460(self);
    if (p != nullptr) {
        *reinterpret_cast<float*>(static_cast<uint8_t*>(p) + 8) = c;
        *reinterpret_cast<uint32_t*>(p) = a;
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(p) + 4) = b;
    }
    return self->count - 1;
}
}   // namespace f4m_141032d60

// @f4 0x141032db0
namespace f4m_141032db0 {
class TESForm;
class ScrapHeap;

// src: PC_PDB_2019 0x141032db0
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x141032db0
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PC_PDB_2019 0x141032db0
template <class First, class Second>
struct BSTTuple {
    BSTTuple(const First& first, const Second& second) : first(first), second(second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 0x141032db0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class First, class Second>
    unsigned int Add(First first, Second second);
};

// src: PC_PDB_2019 0x141032db0
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Add<float, BGSWorldLocation>(
    float first, BGSWorldLocation second)
{
    typedef BSTTuple<float, BGSWorldLocation> Entry;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(Entry));
    if (index != static_cast<unsigned int>(-1)) {
        const BGSWorldLocation location(second);
        new (static_cast<Entry*>(this->data) + index) Entry(first, location);
    }
    return index;
}
}   // namespace f4m_141032db0

// @f4 0x141032e40
namespace f4m_141032e40 {
// A two-pointer entry returned by the lookup below.
struct PairEntry
{
    void* first;
    void* second;
};

// The container: an entry count sits at 0x38.
class EntryTable
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    int count;
};

void* FUN_14103c4f0(EntryTable* self, void* first, void* second);

// src: reasoned name (reserves an entry and stores the pair in it, then reports
// how many entries are left).
int FUN_141032e40(EntryTable* self, void* first, void* second)
{
    PairEntry* entry = (PairEntry*)FUN_14103c4f0(self, first, second);
    if (entry)
    {
        entry->first = first;
        entry->second = second;
    }
    return self->count - 1;
}
}   // namespace f4m_141032e40

// @f4 0x141032e80
namespace f4m_141032e80 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_141032e80(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_141032e80

// @f4 0x141032ef0
namespace f4m_141032ef0 {
struct NiPoint4 {
    union {
        __m128 v;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };

    NiPoint4(const NiPoint4& other) : v(other.v) {}
};

// One queued entry: two object pointers and a location.
struct LocationEntry141032ef0 {
    void* first;
    void* second;
    NiPoint3 location;

    LocationEntry141032ef0(void* a, void* b, const NiPoint4& point) : first(a), second(b)
    {
        location.x = point.x;
        location.y = point.y;
        location.z = point.z;
    }
};

struct LocationEntryScrapArray141032ef0 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    uint32_t Add(void* first, void* second, const NiPoint4& point);
};

// src: reasoned name (BSScrapArray emplace_back: appends one slot, builds the entry in it and returns its index)
uint32_t LocationEntryScrapArray141032ef0::Add(void* first, void* second, const NiPoint4& point)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(LocationEntry141032ef0));
    if (index != 0xFFFFFFFF) {
        NiPoint4 location = point;
        new (static_cast<LocationEntry141032ef0*>(allocator.data) + index) LocationEntry141032ef0(first, second, location);
    }
    return index;
}
}   // namespace f4m_141032ef0
