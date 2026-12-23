// src/f4staging/f4blk_140640000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <new>

// @f4 0x140643030
namespace f4m_140643030 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140643030(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140643030

// @f4 0x140643070
namespace f4m_140643070 {
void FUN_140642ea0(void* apThis);

void* FUN_140643070(void* apThis)
{
	FUN_140642ea0(apThis);
	return apThis;
}
}   // namespace f4m_140643070

// @f4 0x140643090
namespace f4m_140643090 {
void FUN_141b10d00(void*);

void* FUN_140643090(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140643090

// @f4 0x140643110
namespace f4m_140643110 {
uint64_t FUN_14062f710(uint64_t, uint64_t);

extern unsigned char DAT_142cbf3a8[];

uint64_t FUN_140643110(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    FUN_14062f710(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbf3a8);
    return arg1;
}
}   // namespace f4m_140643110

// @f4 0x140643140
namespace f4m_140643140 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x18];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	Member8_Arg1 k8;
	unsigned __int64 u20;
};

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	Member8_Object k8;
	unsigned __int64 u20;
};

void FUN_140642ea0(void*, void*);

Object* FUN_140643140(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	FUN_140642ea0(&apThis->k8, &apArg1->k8);
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace f4m_140643140

// @f4 0x140643180
namespace f4m_140643180 {
uint64_t FUN_141b158f0();
void FUN_141b10d00(BSTArrayBase* base);

// Small-buffer allocator of a BSTSmallArray with 8 bytes of inline storage (bit 31 of capacity: inline in use).
struct SmallArrayAllocator
{
    uint32_t capacity;
    union
    {
        void* heap;
        char local[8];
    };

    void Init() { capacity = 0x80000000; }
};

struct SmallArray
{
    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

struct TimedEntry
{
    uint32_t key;
    uint32_t value;
    SmallArray items;
    uint64_t start;

    TimedEntry* FUN_140643180(const uint32_t& entryKey, const uint32_t& entryValue);
};

TimedEntry* TimedEntry::FUN_140643180(const uint32_t& entryKey, const uint32_t& entryValue)
{
    key = entryKey;
    value = entryValue;
    uint32_t* slot = &items.allocator.capacity;
    *slot = 0x80000000;
    FUN_141b10d00(&items.base);
    start = FUN_141b158f0();
    start = FUN_141b158f0();
    return this;
}
}   // namespace f4m_140643180

// @f4 0x140643320
namespace f4m_140643320 {
// src: PC_PDB_2019 0x140643320
// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::~BSTArray() (Shared/Havok/TESTrapListener.cpp):
// destroys the trigger infos (each frees its small array), frees the heap block, then the BSTArrayBase and
// BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class ActiveTriggers
{
public:
    // src: PC_PDB_2019 (ActiveTriggers::TrapTriggerInfo, reduced)
    struct TrapTriggerInfo
    {
        void* pTrap;                       // 00
        BSTSmallArray<void*, 1> TargetsA;  // 08
        char unk20[0x28 - 0x20];
    };
};

template class BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>;
}   // namespace f4m_140643320

// @f4 0x1406433c0
namespace f4m_1406433c0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_1406433c0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_1406433c0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1406433c0

// @f4 0x140643420
namespace f4m_140643420 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140643420(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140643420

// @f4 0x140643540
namespace f4m_140643540 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_140643540();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_140643540()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140643540

// @f4 0x140643590
namespace f4m_140643590 {
struct Inner
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner inner;
};

void FUN_141b11be0(Inner* inner);
void FUN_141b10fc0(uint32_t* value);

void FUN_140643590(Object* object)
{
    Inner* inner = &object->inner;
    void* target = (inner->flags & 0x80000000) != 0 ? (void*)&inner->pointer : inner->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(inner);
        inner->value = 0;
    }
    FUN_141b10fc0(&inner->value);
}
}   // namespace f4m_140643590

// @f4 0x1406435e0
namespace f4m_1406435e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1406435e0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace f4m_1406435e0

// @f4 0x140643710
namespace f4m_140643710 {
// src: PC_PDB_2019 0x140643710
// BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>::SetForEachConstShimFunctor<<lambda_fcd86065518896d613a06576ac24d166>>::operator()

namespace BSContainer { enum ForEachResult { kContinue = 1, kBreak = 0 }; }

struct hknpBody {};

struct RefrHandle { unsigned int m_bits; };

struct SmartPtr;

extern "C" {
    bool FUN_14000ab60(RefrHandle& aHandle, SmartPtr& aOut);
    void FUN_140641c50(hknpBody const& aBody, SmartPtr& aRef);
}

struct RefCounted
{
    void** m_vtable;
    volatile long m_refCount;
};
struct TESObjectREFR_impl
{
    char m_pad[0x20];
    RefCounted m_refCounted;
};
struct SmartPtr
{
    TESObjectREFR_impl* m_p;
    SmartPtr() : m_p(0) {}
    ~SmartPtr();
};
inline SmartPtr::~SmartPtr()
{
    if (m_p)
    {
        RefCounted* rc = &m_p->m_refCounted;
        long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
        if (((prev - 1) & 0x3ff) == 0)
            ((void (*)(RefCounted*))rc->m_vtable[1])(rc);
    }
}

struct BodyHolder { hknpBody* m_pBody; };

// Named functor type carrying the lambda tag in its decorated name.
template<class Lambda> struct SetForEachConstShimFunctor
{
    BodyHolder* m_pHolder;
    BSContainer::ForEachResult operator()(RefrHandle const& akKey, RefrHandle const&) const;
};

struct lambda_fcd86065518896d613a06576ac24d166 {};

template<class Lambda>
BSContainer::ForEachResult SetForEachConstShimFunctor<Lambda>::operator()(RefrHandle const& akKey, RefrHandle const&) const
{
    BodyHolder* holder = m_pHolder;
    RefrHandle key;
    key.m_bits = *(unsigned int const*)&akKey;
    SmartPtr sp;
    FUN_14000ab60(key, sp);
    FUN_140641c50(*holder->m_pBody, sp);
    return BSContainer::kContinue;
}

// Force instantiation so the decorated name is emitted.
template struct SetForEachConstShimFunctor<lambda_fcd86065518896d613a06576ac24d166>;
}   // namespace f4m_140643710

// @f4 0x140643780
namespace f4m_140643780 {
struct SmartPtr_14000ac90 {
    void* ptr;
};

struct TrapTriggerInfo_140643780 {
    uint32_t hTriggerRef;
    uint32_t hHitRef;
    uint8_t pad08[24];
    uint32_t timer;
};

struct RefTarget_140643780 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

void FUN_14000ac90(const uint32_t* key, SmartPtr_14000ac90* result);
void FUN_140437e20(const SmartPtr_14000ac90& hit, const SmartPtr_14000ac90& trigger);

namespace ActiveTriggers {
struct RemoveFoundTrigger {
    uint32_t hRemoveTrigger;

    // src: PC_PDB_2019 0x140643780
    int operator()(const TrapTriggerInfo_140643780& arOne, bool& arbDelete);
};
}

int ActiveTriggers::RemoveFoundTrigger::operator()(const TrapTriggerInfo_140643780& arOne, bool& arbDelete)
{
    SmartPtr_14000ac90 sphitref;
    SmartPtr_14000ac90 sptrigger;
    bool equal = (arOne.hTriggerRef == hRemoveTrigger);
    arbDelete = equal;
    if (equal == true) {
        sphitref.ptr = 0;
        FUN_14000ac90(&arOne.hTriggerRef, &sphitref);
        sptrigger.ptr = 0;
        FUN_14000ac90(&arOne.hHitRef, &sptrigger);

        if (sphitref.ptr != 0 && sptrigger.ptr != 0)
            FUN_140437e20(sphitref, sptrigger);

        if (sptrigger.ptr != 0) {
            RefTarget_140643780* target = (RefTarget_140643780*)((uint8_t*)sptrigger.ptr + 0x20);
            if ((_InterlockedExchangeAdd(&target->refCount, (long)-1) - 1) & 0x3ff)
                ;
            else
                target->unk08();
        }

        if (sphitref.ptr != 0) {
            RefTarget_140643780* target = (RefTarget_140643780*)((uint8_t*)sphitref.ptr + 0x20);
            if ((_InterlockedExchangeAdd(&target->refCount, (long)-1) - 1) & 0x3ff)
                ;
            else
                target->unk08();
        }
    }
    return 1;
}
}   // namespace f4m_140643780

// @f4 0x140643840
namespace f4m_140643840 {
struct MemoryManager;
struct ZoneTarget;

struct TESTrapListener
{
    const void* zoneListenerVtable;
    ZoneTarget* activeTargets;
    const void* trapListenerVtable;
};

extern const void* DAT_142cbf3c8[];
extern const void* DAT_142cbf3e8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14062faa0(TESTrapListener* listener);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

TESTrapListener* FUN_140643840(TESTrapListener* listener, uint32_t flags)
{
    listener->zoneListenerVtable = DAT_142cbf3c8;
    listener->trapListenerVtable = DAT_142cbf3e8;
    FUN_14062faa0(listener);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, listener, false);
    }
    return listener;
}
}   // namespace f4m_140643840

// @f4 0x1406438b0
namespace f4m_1406438b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14062f740(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406438b0(void* object, uint32_t flags)
{
    FUN_14062f740(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406438b0

// @f4 0x140643910
namespace f4m_140643910 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Small-array block: one pointer inline (flag bit 31 set), otherwise on the heap.
struct SmallPointerAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void** heapItems;
        void* localItems[1];
    };  // 0x08

    void** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
};

void FUN_141b11be0(SmallPointerAllocator* allocator);
void FUN_141b10fc0(uint32_t* arrayBase);

// Small pointer array: the block followed by the element count.
struct SmallPointerArray
{
    SmallPointerAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10

    ~SmallPointerArray()
    {
        if (allocator.data())
        {
            FUN_141b11be0(&allocator);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};

// Heap object holding a small pointer array.
struct PointerListHolder
{
    void* owner;
    SmallPointerArray items;  // 0x08

    PointerListHolder* FUN_140643910(uint32_t flags);
};

// Deleting destructor: frees the array's heap block, then the holder itself when asked to.
PointerListHolder* PointerListHolder::FUN_140643910(uint32_t flags)
{
    items.~SmallPointerArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140643910

// @f4 0x1406439a0
namespace f4m_1406439a0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1406439a0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace f4m_1406439a0

// @f4 0x1406439e0
namespace f4m_1406439e0 {
extern uint8_t DAT_142c496c8[];

struct EntryTail {
    uint32_t unk00;
    uint32_t unk04;
};

struct Entry {
    uint32_t id;
    uint32_t value;
    char unk08[0x18];
    uint64_t extra;
};

void FUN_140642ea0(void* dest, const void* src);

class EntryArray {
public:
    uint32_t Add(const Entry& src);

    Entry* items;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase array;
};

uint32_t EntryArray::Add(const Entry& src)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t index = array.AddUninitialized(functor, capacity, 0x28);
    *(void**)&functor = (void*)DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        Entry* entry = &items[index];
        if (entry) {
            entry->id = src.id;
            entry->value = src.value;
            FUN_140642ea0(&entry->unk08, &src.unk08);
            entry->extra = src.extra;
        }
    }
    return index;
}
}   // namespace f4m_1406439e0

// @f4 0x140643a80
namespace f4m_140643a80 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140643a80 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t FUN_140643a80(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140643a80::FUN_140643a80(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140643a80

// @f4 0x140643b00
namespace f4m_140643b00 {
struct ActiveTriggers_TrapTriggerInfo;  // ActiveTriggers::TrapTriggerInfo

// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>
struct ActiveTriggers_TrapTriggerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActiveTriggers_TrapTriggerInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ActiveTriggers::TrapTriggerInfo) */);
}
}   // namespace f4m_140643b00

// @f4 0x140643b40
namespace f4m_140643b40 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4_140643b40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_140643b40

// @f4 0x140643b80
namespace f4m_140643b80 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140643b80(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140643b80

// @f4 0x140643bf0
namespace f4m_140643bf0 {
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate() throw();
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    unsigned int pad04;
    void* buffer;                       // heap block, or the inline storage
};

void FUN_141b10fc0(BSTArrayBase* base) throw();          // BSTArrayBase::~BSTArrayBase

struct SmallArray_140643bf0 {
    BSTSmallArrayHeapAllocatorCore core;    // 0x00
    BSTArrayBase base;                      // 0x10
    uint32_t pad14;

    ~SmallArray_140643bf0() throw()
    {
        void* data = core.uiUsingInternalBuffer ? (void*)&core.buffer : core.buffer;
        if (data)
        {
            core.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct TrapTriggerInfo {
    uint64_t handle;                    // 0x00
    SmallArray_140643bf0 triggers;      // 0x08
    uint64_t pad20;
};

struct TrapTriggerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140643bf0
void TrapTriggerArray::Clear(bool abFreeMemory)
{
    TrapTriggerInfo* items = (TrapTriggerInfo*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            TrapTriggerInfo* it = items;
            for (size_t remaining = count; remaining; --remaining, ++it)
                it->triggers.~SmallArray_140643bf0();
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140643bf0

// @f4 0x140643c90
namespace f4m_140643c90 {
// FUN_140643c90: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140643c90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140643c90 {
    void FUN_140643c90(bool a_freeMemory);

    SmallArrayAllocator_140643c90 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140643c90::FUN_140643c90(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140643c90

// @f4 0x140643cd0
namespace f4m_140643cd0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140643cd0(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140643cd0

// @f4 0x140643e20
namespace f4m_140643e20 {
// FUN_140643e20: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140643e20(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140643e20(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140643e20

// @f4 0x140643eb0
namespace f4m_140643eb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Flags_140643eb0 { uint32_t value; };

struct Handle_140643eb0 {
    uint32_t value;
    Handle_140643eb0(const Handle_140643eb0& o) : value(o.value) {}
};

class TrapBase_FUN_14062f710 {
public:
    TrapBase_FUN_14062f710(Handle_140643eb0 handle, Flags_140643eb0 flags) throw();
    virtual ~TrapBase_FUN_14062f710();
    char pad08[0x28 - 0x8];
};

class TrapEntry : public TrapBase_FUN_14062f710 {
public:
    TrapEntry(Handle_140643eb0 handle, Flags_140643eb0 flags) throw() : TrapBase_FUN_14062f710(handle, flags) {}
    virtual ~TrapEntry();
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
};

// src: RTTI (TESTrapListener, virtual slot 1)
class TESTrapListener {
public:
    virtual void Unknown000();
    TrapEntry* FUN_140643eb0(const Handle_140643eb0* handle, Flags_140643eb0 flags);
};

TrapEntry* TESTrapListener::FUN_140643eb0(const Handle_140643eb0* handle, Flags_140643eb0 flags)
{
    return new TrapEntry(*handle, flags);
}
}   // namespace f4m_140643eb0

// @f4 0x140643f40
namespace f4m_140643f40 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void FUN_141b11be0(BSTSmallArrayHeapAllocator<4>*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<unsigned, 1> TriggerValues;

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

template<>
// src: PC_PDB_2019 0x140643f40
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~TrapTriggerInfo();
}
}   // namespace f4m_140643f40

// @f4 0x140643fd0
namespace f4m_140643fd0 {
// src: reasoned name — seconds-per-tick scale factor.
extern "C" float DAT_143845854;

// src: reasoned name — reads the performance counter.
extern "C" int64_t FUN_141b158f0() throw();

struct TimedObject
{
    int64_t m_start;                     // 0x00
};

float FUN_140643fd0(TimedObject* self)
{
    float scale = DAT_143845854;
    int64_t now = FUN_141b158f0();
    return (float)(now - self->m_start) * scale;
}
}   // namespace f4m_140643fd0
