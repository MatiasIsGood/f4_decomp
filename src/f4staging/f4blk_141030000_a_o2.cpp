// src/f4staging/f4blk_141030000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14103a050
namespace f4m_14103a050 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

struct BSTScatterTableDefaultHashPolicy;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T> class CombatBlackboardKey;

void FUN_141001390(CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardKey@V?$BSTSet@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14103a050

// @f4 0x14103a0b0
namespace f4m_14103a0b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

struct BSTScatterTableDefaultHashPolicy;

class CombatBlackboardMemberBase;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T0, class T1> class CombatBlackboardMember;

void FUN_141001390(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardMember@VCombatBlackboardMemberBase@@V?$BSTSet@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14103a0b0

// @f4 0x14103a110
namespace f4m_14103a110 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14103a110(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14103a110

// @f4 0x14103a180
namespace f4m_14103a180 {
// CombatCluster::`scalar deleting destructor'  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// A CombatCluster begins with its NiRefObject base (vftable + reference
// count), then its member array.  // src: PDB 1.10.155
struct CombatCluster
{
    void* vftable;                              // +0x00
    unsigned int refCount;                      // +0x08
    unsigned int reserved;                      // +0x0C
    BSTArrayHeapAllocator memberArrayAllocator; // +0x10 : data, capacity
    BSTArrayBase memberArraySize;               // +0x20 : size
};

void FUN_141b111f0(BSTArrayHeapAllocator* allocator); // Deallocate
void FUN_141b10fc0(BSTArrayBase* base);                // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // ~BSTArrayHeapAllocator
void FUN_14108a530(CombatCluster* obj);               // ~CombatObjectBase
void FUN_141b0f450(void* cbuffer, void* fence);       // UpdateInitState
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool release); // Deallocate

CombatCluster* FUN_14103a180(CombatCluster* cluster, unsigned int flags)
{
    if (cluster->memberArrayAllocator.data != nullptr) {
        FUN_141b111f0(&cluster->memberArrayAllocator);
        cluster->memberArraySize.size = 0;
    }
    FUN_141b10fc0(&cluster->memberArraySize);
    FUN_141b11250(&cluster->memberArrayAllocator);
    FUN_14108a530(cluster);

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, cluster, false);
    }
    return cluster;
}
}   // namespace f4m_14103a180

// @f4 0x14103a210
namespace f4m_14103a210 {
extern volatile long DAT_145c08e70;
extern const void* const DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI CombatGroupDetectionListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteCombatGroupDetectionListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14103a210

// @f4 0x14103a270
namespace f4m_14103a270 {
// CombatCluster: vtable at 0, refCount at offset 8, DeleteThis at vtable slot 1
struct CombatCluster {
    volatile long m_uiRefCount;

    virtual void __first_virtual_table_function__() {}
    virtual void DeleteThis() {}
};

struct CombatActor {
    char pad[0x10];
};

struct CombatMember : CombatActor {
    CombatCluster* spCluster;
};

// Callees
void __fastcall FUN_141b0f450(char* a1, unsigned int* a2);
void __fastcall FUN_141b0f2e0(void* a1, void* a2, int a3);

// Globals
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// CombatMember scalar deleting destructor // src: PDB 1.10.155
CombatMember* __fastcall FUN_14103a270(CombatMember* a_this, int a_flags) {
    CombatCluster* pObject = a_this->spCluster;
    if (pObject != nullptr) {
        long remaining = _InterlockedDecrement(&pObject->m_uiRefCount);
        if (remaining == 0) {
            pObject->DeleteThis();
        }
    }
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, a_this, 0);
    }
    return a_this;
}
}   // namespace f4m_14103a270

// @f4 0x14103a300
namespace f4m_14103a300 {
struct Entry_14103a300
{
    Entry_14103a300(uint32_t a_, uint32_t b_, uint8_t c_, uint8_t d_, uint8_t e_) : a(a_), b(b_), c(c_), d(d_), e(e_) {}
    Entry_14103a300(const Entry_14103a300& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {}

    uint32_t a;                 // 0x00
    uint32_t b;                 // 0x04
    uint8_t c;                  // 0x08
    uint8_t d;                  // 0x09
    uint8_t e;                  // 0x0a
};

class Array_14103a300 : public BSTArrayHeapAllocator
{
public:
    uint32_t FUN_14103a300(const Entry_14103a300* value);

    BSTArrayBase base;          // 0x10
};

uint32_t Array_14103a300::FUN_14103a300(const Entry_14103a300* value)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry_14103a300));
    if (index != 0xffffffff)
    {
        Entry_14103a300* item = (Entry_14103a300*)data + index;
        new (item) Entry_14103a300(*value);
    }
    return index;
}
}   // namespace f4m_14103a300

// @f4 0x14103a390
namespace f4m_14103a390 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_14103a390(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p10 = v3;
	}
	return v1;
}
}   // namespace f4m_14103a390

// @f4 0x14103a420
namespace f4m_14103a420 {
class TESWorldSpace;
class Actor;

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

// src: PC_PDB_2019 (BGSWorldLocation)
struct BGSWorldLocation
{
    NiPoint3 kPos;
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (CombatSearchLocation)
// src: PC_PDB_2019 (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
class ActorHandle
{
public:
    ActorHandle(const ActorHandle& rhs) : iHandle(rhs.iHandle) {}

    uint32_t iHandle;
};

class CombatSearchLocation
{
public:
    enum TYPE
    {
    };

    BGSWorldLocation WorldLoc;
    ActorHandle hActor;
    TYPE eType;
    float fTimeStamp;
    float fRadius;
    int Flags;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amValue);
};

// src: PC_PDB_2019 0x14103a420
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, this->capacity, sizeof(T));
    new (&((T*)this->data)[index]) T(amValue);
    return index;
}

template class BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>;
}   // namespace f4m_14103a420

// @f4 0x14103a4c0
namespace f4m_14103a4c0 {
extern void FUN_141033830(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize30(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x30);
    if (index != UINT32_MAX) {
        FUN_141033830(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14103a4c0

// @f4 0x14103a530
namespace f4m_14103a530 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// CombatTarget copy constructor  // src: PDB 1.10.155
void FUN_141038ac0(void* destination, const void* source);

// BSTArray<CombatTarget,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatTargetArray
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    CombatTargetArray* allocator;

    HeapAllocatorFunctor(CombatTargetArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_14103a530(CombatTargetArray* array, const void* amValue)
{
    HeapAllocatorFunctor functor(array);
    uint32_t capacity = array->allocator.capacity;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0xD0u);
    functor.vftable = DAT_142c496c8;

    char* element = (char*)array->allocator.data + (uint64_t)index * 0xD0u;
    if (element != nullptr)
        FUN_141038ac0(element, amValue);
    return index;
}
}   // namespace f4m_14103a530

// @f4 0x14103a5b0
namespace f4m_14103a5b0 {
extern void FUN_141033a00(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeD0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xd0);
    if (index != UINT32_MAX) {
        FUN_141033a00(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14103a5b0

// @f4 0x14103a630
namespace f4m_14103a630 {
struct UIntArray_14103a630 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // +0x10 within the array

    void Push(const uint32_t& value)
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(uint32_t));
        if (index != 0xffffffff) {
            uint32_t* element = &((uint32_t*)data)[index];
            if (element)
                *element = value;
        }
    }
};

struct Owner_14103a630
{
    char pad[0x10];
    UIntArray_14103a630 array;
};

void FUN_14103a630(Owner_14103a630* self, const uint32_t* value)
{
    self->array.Push(*value);
}
}   // namespace f4m_14103a630

// @f4 0x14103a690
namespace f4m_14103a690 {
// src: PC_PDB_2019 0x14103a690

class BSScrapArrayAllocator {
public:
    void* unk0;
    void* data;
    uint32_t capacity;
};

extern bool FUN_141b10f40(BSTArrayBase* base,
                          BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& functor,
                          uint32_t capacity, uint32_t newCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t AddN(const T& aValue, uint32_t aiHowMany) {
        uint32_t oldSize = this->size;
        BSTArrayAllocatorFunctor<Allocator> functor(static_cast<Allocator*>(this));
        if (!FUN_141b10f40(static_cast<BSTArrayBase*>(this), functor,
                           this->capacity, oldSize + aiHowMany, (uint32_t)sizeof(T)))
            return (uint32_t)-1;
        T* dest = static_cast<T*>(this->data) + this->size;
        if (aiHowMany != 0) {
            uint64_t n = aiHowMany;
            do {
                if (dest)
                    *dest = aValue;
                ++dest;
            } while (--n);
        }
        this->size += aiHowMany;
        return oldSize;
    }
};

template uint32_t BSTArray<uint32_t, BSScrapArrayAllocator>::AddN(const uint32_t&, uint32_t);
}   // namespace f4m_14103a690

// @f4 0x14103a740
namespace f4m_14103a740 {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// A scrap array of 4-byte values.  src: reasoned name
class ValueArray : public BSScrapArrayAllocator
{
public:
    uint32_t* m_pItems;      // +0x08
    uint32_t m_uiCapacity;   // +0x10
    uint32_t m_uiUnused14;   // +0x14
    BSTArrayBase m_base;     // +0x18
};

// Grows the array and reports whether it succeeded.  src: reasoned name
extern "C" bool FUN_141b10f40(BSTArrayBase* base,
                              BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& allocator,
                              uint32_t capacity, uint32_t newCount, uint32_t itemSize);

extern "C" void FUN_14076db30(ValueArray* self, uint32_t index, uint32_t count,
                              const uint32_t* value);

// Appends count copies of the value, returning the old element count or -1.
// src: reasoned name
uint32_t FUN_14103a740(ValueArray* self, const uint32_t* value, uint32_t count)
{
    uint32_t oldCount = self->m_base.size;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    if (!FUN_141b10f40(&self->m_base, allocator, self->m_uiCapacity, oldCount + count, 4))
        return 0xFFFFFFFF;

    FUN_14076db30(self, self->m_base.size, count, value);
    self->m_base.size += count;
    return oldCount;
}
}   // namespace f4m_14103a740

// @f4 0x14103a7d0
namespace f4m_14103a7d0 {
struct BSTTupleFloatBGSWorldLocation;  // BSTTuple<float,BGSWorldLocation>
class ScrapHeap;

// BSTArray<BSTTuple<float,BGSWorldLocation>, BSScrapArrayAllocator>
struct BSTTupleFloatBGSWorldLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBGSWorldLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<float,BGSWorldLocation>) */);
}
}   // namespace f4m_14103a7d0

// @f4 0x14103a810
namespace f4m_14103a810 {
struct ClusterMember;  // ClusterMember
class ScrapHeap;

// BSTArray<ClusterMember, BSScrapArrayAllocator>
struct ClusterMemberArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ClusterMemberArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(ClusterMember) */);
}
}   // namespace f4m_14103a810

// @f4 0x14103a850
namespace f4m_14103a850 {
struct CombatSearchDoor;  // CombatSearchDoor

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatSearchDoorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(CombatSearchDoor) */);
}
}   // namespace f4m_14103a850

// @f4 0x14103a890
namespace f4m_14103a890 {
struct CombatStrengthActorData;  // CombatStrengthActorData
class ScrapHeap;

// BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>
struct CombatStrengthActorDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatStrengthActorDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatStrengthActorData) */);
}
}   // namespace f4m_14103a890

// @f4 0x14103a8d0
namespace f4m_14103a8d0 {
struct NiPointerCombatCluster;  // NiPointer<CombatCluster>

// BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>
struct NiPointerCombatClusterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatClusterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatCluster>) */);
}
}   // namespace f4m_14103a8d0

// @f4 0x14103a910
namespace f4m_14103a910 {
struct CombatMember;  // CombatMember

// BSTArray<CombatMember, BSTArrayHeapAllocator>
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatMemberArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatMember) */);
}
}   // namespace f4m_14103a910

// @f4 0x14103a950
namespace f4m_14103a950 {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatSearchLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CombatSearchLocation) */);
}
}   // namespace f4m_14103a950

// @f4 0x14103a990
namespace f4m_14103a990 {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 208  /* sizeof(CombatTarget) */);
}
}   // namespace f4m_14103a990

// @f4 0x14103a9d0
namespace f4m_14103a9d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14103a9d0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14103a9d0

// @f4 0x14103aa20
namespace f4m_14103aa20 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary600(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x600) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x600);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14103aa20

// @f4 0x14103aa90
namespace f4m_14103aa90 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14103aa90();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14103aa90() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14103aa90

// @f4 0x14103ab40
namespace f4m_14103ab40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14103ab40(bool enable);
};

void NiCamera::FUN_14103ab40(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14103ab40

// @f4 0x14103ab70
namespace f4m_14103ab70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14103ab70(bool enable);
};

void NiCamera::FUN_14103ab70(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14103ab70

// @f4 0x14103aba0
namespace f4m_14103aba0 {
struct CombatSearchDoor;  // CombatSearchDoor

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatSearchDoorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14103aba0

// @f4 0x14103abd0
namespace f4m_14103abd0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14103abd0(bool enable);
};

void NiCamera::FUN_14103abd0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14103abd0

// @f4 0x14103ac00
namespace f4m_14103ac00 {
struct RefBase_14103ac00 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_14103ac00 {
    RefBase_14103ac00* obj;
};
struct Elem16_14103ac00 {
    RefBase_14103ac00* obj;
    uint64_t unk08;
};

struct ScrapArr_14103ac00 {
    Elem8_14103ac00* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_14103ac00(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_14103ac00::FUN_14103ac00(bool freeMem) {
    Elem8_14103ac00* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_14103ac00

// @f4 0x14103ac80
namespace f4m_14103ac80 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
class CombatMember
{
    uint64_t unk00;
    uint64_t unk08;
    NiPointer<NiRefObject> unk10;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14103ac80
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<CombatMember, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_14103ac80

// @f4 0x14103ad00
namespace f4m_14103ad00 {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatSearchLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14103ad00

// @f4 0x14103ad30
namespace f4m_14103ad30 {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14103ad30

// @f4 0x14103ad60
namespace f4m_14103ad60 {
// BSTObjectArena<BSTTuple3<unsigned int,unsigned int,float>,BSTObjectArenaScrapAlloc,128>::Clear  // src: PDB 1.10.155

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
    void FUN_141b138c0(void* page);
};

struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    struct Page
    {
        char cBuffer[0x600];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void FUN_14103ad60(bool abFreeMemory);
};

void BSTObjectArena::FUN_14103ad60(bool abFreeMemory)
{
    if (this->Size != 0)
    {
        Page** p_pHead = &this->pHead;
        do
        {
            Page* v5 = *p_pHead;
            this->pCurrHeadPos += 12;
            Page** p_pNext = &v5->pNext;
            if (this->pCurrHeadPos >= (char*)&v5->pNext)
            {
                Page* v7 = *p_pNext;
                if (v5 == this->pCurr)
                {
                    this->pCurrAddPos = nullptr;
                    this->pCurrHeadPos = nullptr;
                    this->ppTail = p_pHead;
                    this->pCurr = nullptr;
                }
                else
                {
                    this->pCurrHeadPos = (char*)v7;
                }
                if (abFreeMemory)
                {
                    this->FUN_141b138c0(v5);
                }
                else
                {
                    *p_pNext = this->pAvail;
                    this->pAvail = *p_pHead;
                }
                *p_pHead = v7;
            }
        } while (--this->Size != 0);
    }

    while (this->pHead != nullptr)
    {
        Page* next = this->pHead->pNext;
        if (this->pHead == this->pCurr)
        {
            this->pCurrAddPos = nullptr;
            this->pCurrHeadPos = nullptr;
            this->ppTail = &this->pHead;
            this->pCurr = nullptr;
        }
        else
        {
            this->pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory)
        {
            this->FUN_141b138c0(this->pHead);
        }
        else
        {
            this->pHead->pNext = this->pAvail;
            this->pAvail = this->pHead;
        }
        this->pHead = next;
    }

    this->pCurr = nullptr;
    this->pCurrAddPos = nullptr;
    this->pCurrHeadPos = nullptr;
    this->ppTail = &this->pHead;

    if (abFreeMemory && this->pAvail != nullptr)
    {
        do
        {
            Page* pNext = this->pAvail->pNext;
            this->FUN_141b138c0(this->pAvail);
            this->pAvail = pNext;
        } while (this->pAvail != nullptr);
    }
}
}   // namespace f4m_14103ad60

// @f4 0x14103aeb0
namespace f4m_14103aeb0 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_14103aeb0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_14103aeb0
