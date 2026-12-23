// src/f4staging/f4blk_140190000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140196000
namespace f4m_140196000 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }
};

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {};

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class TType, class TCArgs>
class Entry;

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    TEntry* AcquireIfExistImpl(const ID& arID) const;

public:
    TEntry* AcquireIfExist(const ID& arID);
};

typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
    DAP,
    64> FaceGenCacheTraits;

// src: PC_PDB_2019 0x140196000
template <>
FaceGenCacheTraits::TEntry* REntryCache<FaceGenCacheTraits>::AcquireIfExist(const ID& arID)
{
    SpinBackoff spinCount;
    uint32_t expected = Ctrl.Value & 0x7fffffffU;
    uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
    while (prev != expected) {
        if (static_cast<int32_t>(prev) < 0) {
            spinCount.Wait();
            expected = Ctrl.Value;
        } else {
            expected = prev;
        }
        expected &= 0x7fffffffU;
        prev = Ctrl.CompareExchange(expected, expected + 1);
    }
    TEntry* pEntry = AcquireIfExistImpl(arID);
    Ctrl.Decrement();
    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_140196000

// @f4 0x1401960b0
namespace f4m_1401960b0 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d4100;

Entry** FUN_140198660(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1401960b0(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_140198660(a_map, a_key, &DAT_1436d4100);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4100 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1401960b0

// @f4 0x140196130
namespace f4m_140196130 {
struct _140196130_VolInt {
    volatile long v;
    explicit _140196130_VolInt(long x) : v(x) {}
};

extern "C" {
extern void (__stdcall *DAT_142c175b8)(uint32_t ms);
}

struct _SpinRWLock_140196130 {
    _140196130_VolInt lock;

    void LockRead_140196130(uint32_t& spins);
};

// Acquires a shared reader lock with spin-and-sleep backoff while an exclusive writer holds bit 31.
// src: reasoned name
void _SpinRWLock_140196130::LockRead_140196130(uint32_t& spins) {
    int32_t cur = lock.v & 0x7FFFFFFF;
    _140196130_VolInt expected(cur);
    _140196130_VolInt desired(cur + 1);
    long prev = _InterlockedCompareExchange(&lock.v, desired.v, expected.v);
    while (prev != cur) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                DAT_142c175b8(0);
            } else {
                DAT_142c175b8(1);
            }
            cur = lock.v & 0x7FFFFFFF;
        } else {
            cur = prev & 0x7FFFFFFF;
        }
        _140196130_VolInt exp2(cur);
        _140196130_VolInt des2(cur + 1);
        prev = _InterlockedCompareExchange(&lock.v, des2.v, exp2.v);
    }
}
}   // namespace f4m_140196130

// @f4 0x1401962d0
namespace f4m_1401962d0 {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1401962d0(CellGrassData* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CellGrassDataPtrArray::FUN_1401962d0(CellGrassData* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(CellGrassData*));
    if (index != (uint32_t)-1) {
        new (&static_cast<CellGrassData**>(data)[index]) CellGrassData*(item);
    }
    return index;
}
}   // namespace f4m_1401962d0

// @f4 0x140196330
namespace f4m_140196330 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown140196330Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown140196330Functor {
    const void* const* vtable;
    Unknown140196330Allocator* allocator;
};

struct Unknown140196330Field {
    void* unk00;
};

void FUN_141b41e40(Unknown140196330Field* field, Unknown140196330Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown140196330Item {
    Unknown140196330Item(Unknown140196330Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        FUN_141b41e40(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown140196330Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown140196330 {
public:
    Unknown140196330Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown140196330Item*>(items);
    }

    uint32_t FUN_140196330(Unknown140196330Item& item);

    Unknown140196330Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown140196330::FUN_140196330(Unknown140196330Item& item)
{
    Unknown140196330Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown140196330Item(static_cast<Unknown140196330Item&&>(item));
    return index;
}
}   // namespace f4m_140196330

// @f4 0x1401963e0
namespace f4m_1401963e0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1401985a0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1401963e0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1401985a0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1401963e0

// @f4 0x140196450
namespace f4m_140196450 {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CellGrassDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CellGrassData*));
}
}   // namespace f4m_140196450

// @f4 0x140196490
namespace f4m_140196490 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t FUN_140196490();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140196490()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_140196490

// @f4 0x1401964d0
namespace f4m_1401964d0 {
struct NiPointerBSInstanceTriShape;  // NiPointer<BSInstanceTriShape>

// BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSInstanceTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSInstanceTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSInstanceTriShape>) */);
}
}   // namespace f4m_1401964d0

// @f4 0x140196520
namespace f4m_140196520 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140196520(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 48); }
}   // namespace f4m_140196520

// @f4 0x140196530
namespace f4m_140196530 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<unsigned___int64, GrassType*>: one slot of the hash table.
struct Unsigned___int64GrassTypeEntry {
    uint64_t key;
    void* value;
    Unsigned___int64GrassTypeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, GrassType*>>
struct Unsigned___int64GrassTypeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140196530(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64GrassTypeEntryAllocator::FUN_140196530(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(Unsigned___int64GrassTypeEntry), 0, false);
}
}   // namespace f4m_140196530

// @f4 0x140196590
namespace f4m_140196590 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


class BSGeometry;

// src: PDB 1.10.155 (class names and base classes)
class NiProperty : public NiRefObject
{
};

class NiShadeProperty : public NiProperty
{
public:
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    // src: PDB 1.10.155 (virtual function name, vtable slot 42)
    virtual bool SetupGeometry(BSGeometry*);
};

class BSGeometry
{
public:
    void AttachProperty(NiShadeProperty* apProp);

    uint8_t unknown000[0x130];
    NiPointer<NiProperty> spProperties[2];   // src: PDB 1.10.155 (member name and type)
};

// src: PC_PDB_2019 0x140196590 (function name)
// src: PDB 1.10.155 (parameter name)
void BSGeometry::AttachProperty(NiShadeProperty* apProp)
{
    if (apProp != NULL)
    {
        apProp->SetupGeometry(this);
    }
    spProperties[1] = apProp;
}
}   // namespace f4m_140196590

// @f4 0x1401965f0
namespace f4m_1401965f0 {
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
        char* limit = container->field_18 + 0x400;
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
Cursor* FUN_1401965f0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1401965f0

// @f4 0x1401966a0
namespace f4m_1401966a0 {
struct Target_1401966a0;

// A pointer-sized value passed by value.
struct Extra_1401966a0
{
    void* pointer;
};
void FUN_141b6e600(Target_1401966a0* target, bool flag, uint32_t value, Extra_1401966a0 extra);

struct Forwarder_1401966a0
{
    void FUN_1401966a0(Target_1401966a0* target, bool flag, uint32_t value, Extra_1401966a0 extra);
};

// Passes the call on to FUN_141b6e600; the object itself is not used.
void Forwarder_1401966a0::FUN_1401966a0(Target_1401966a0* target, bool flag, uint32_t value, Extra_1401966a0 extra)
{
    FUN_141b6e600(target, flag, value, extra);
}
}   // namespace f4m_1401966a0

// @f4 0x1401966d0
namespace f4m_1401966d0 {
struct RefBase_1401966d0 {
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

struct Elem8_1401966d0 {
    RefBase_1401966d0* obj;
};
struct Elem16_1401966d0 {
    RefBase_1401966d0* obj;
    uint64_t unk08;
};

struct ScrapArr_1401966d0 {
    Elem8_1401966d0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1401966d0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1401966d0::FUN_1401966d0(bool freeMem) {
    Elem8_1401966d0* p = data;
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
}   // namespace f4m_1401966d0

// @f4 0x140196750
namespace f4m_140196750 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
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
void FUN_140196750(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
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
}   // namespace f4m_140196750

// @f4 0x1401968a0
namespace f4m_1401968a0 {
// FUN_1401968a0: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1401968a0(bool releaseBlock);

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

void SlotPool::FUN_1401968a0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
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
}   // namespace f4m_1401968a0

// @f4 0x140196950
namespace f4m_140196950 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_140196950(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140196950

// @f4 0x1401969d0
namespace f4m_1401969d0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1401969d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1401969d0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1401969d0

// @f4 0x1401969e0
namespace f4m_1401969e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401969e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401969e0

// @f4 0x140196a20
namespace f4m_140196a20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140196a20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140196a20

// @f4 0x140196a60
namespace f4m_140196a60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140196a60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140196a60

// @f4 0x140196ab0
namespace f4m_140196ab0 {
void FUN_140196ae0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_140196ab0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_140196ae0(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_140196ab0

// @f4 0x140196ae0
namespace f4m_140196ae0 {
struct FUN_140196ae0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_1401936c0(void* table, void* key, void* create);
void* FUN_140196000(void* table, void* key);
void* FUN_140193a50(void* table, void* key, void* args);
void  FUN_140197380();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_140195840(void** slot, void* value);
int   FUN_140196c20(FUN_140196ae0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_140196ae0(FUN_140196ae0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_1401936c0(&owner->table, key, (void*)&FUN_140197380);
    }
    else
    {
        entry = FUN_140196000(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_140193a50(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_140195840(slot, 0);
    return FUN_140196c20(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_140196ae0

// @f4 0x140196bf0
namespace f4m_140196bf0 {
uint64_t FUN_140196ae0(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t, uint64_t);

uint64_t FUN_140196bf0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = FUN_140196ae0(arg1, 0, arg2, arg3, static_cast<uint8_t>(arg4), arg5);
    return callResult1;
}
}   // namespace f4m_140196bf0

// @f4 0x140196c20
namespace f4m_140196c20 {
struct LocalString_140196c20
{
    const char* text;
};

struct NiPtr_140196c20
{
    void* p;
};

struct QueryContext_140196c20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiPtr_140196c20 data;
    unsigned int userFlags;
};

struct EntryObject_140196c20
{
    virtual void unk00(int flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual bool unk78(const LocalString_140196c20* str) = 0;

    uint32_t unk08Data;
    long refCountAndFlags;

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            unk00(1);
        }
    }
};

uint32_t FUN_141b6da10(void* context, const char* name, QueryContext_140196c20* query,
                       EntryObject_140196c20** entry, int* state, bool flag);
void FUN_140195840(void* arg4, QueryContext_140196c20* query);
void FUN_141b41ca0(LocalString_140196c20* str);
const char* FUN_141b41fe0(LocalString_140196c20* str);
void FUN_141c8d700(EntryObject_140196c20** entry, const char* name, void* arg5,
                   NiPtr_140196c20& first, unsigned int& second);
void FUN_141b6dca0(QueryContext_140196c20* query);
void FUN_141b41e60(LocalString_140196c20* str);

uint32_t FUN_140196c20(void* context, const char* name, QueryContext_140196c20* query,
                       void* arg4, void* arg5, bool flag)
{
    EntryObject_140196c20* entry = 0;
    int state = 0;

    uint32_t result = FUN_141b6da10(context, name, query, &entry, &state, flag);
    FUN_140195840(arg4, query);

    if (state == 1)
    {
        const char* pName = name;
        LocalString_140196c20 text;
        FUN_141b41ca0(&text);

        if (name == 0 || *name == 0)
        {
            if (entry->unk78(&text))
                pName = FUN_141b41fe0(&text);
        }

        FUN_141c8d700(&entry, pName, arg5, query->data, query->userFlags);
        FUN_141b6dca0(query);
        FUN_141b41e60(&text);
    }

    if (entry != 0)
        entry->DecRef();

    return result;
}
}   // namespace f4m_140196c20

// @f4 0x140196d60
namespace f4m_140196d60 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140196d60(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140196d60

// @f4 0x140196db0
namespace f4m_140196db0 {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

namespace BSResource {
class Location;
class AsyncStream;
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoCreateAsyncStream(Location*, const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_140196db0

// @f4 0x140196dc0
namespace f4m_140196dc0 {
namespace BSResource {
class Location;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoDelete(Location*, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_140196dc0

// @f4 0x140196dd0
namespace f4m_140196dd0 {
namespace BSResource {
class Location;
class Info;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoGetInfo(Location*, const char*, Info&, Location*&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_140196dd0

// @f4 0x140196de0
namespace f4m_140196de0 {
namespace BSResource {
class Location;
class Info;
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoGetInfo(Location*, const char*, Info&, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_140196de0

// @f4 0x140196df0
namespace f4m_140196df0 {
namespace BSResource {
class Location;

// src: RTTI and the modding community virtual interface.
uint32_t DoGetMinimumAsyncPacketSize(const Location*)
{
    return 64 * 1024;
}
}
}   // namespace f4m_140196df0

// @f4 0x140196e00
namespace f4m_140196e00 {
// BSResource::Location is known from RTTI; only the part this function needs
// is declared here.
namespace BSResource {
    class Location {
    public:
        virtual int FUN_140196e00();
    };
}

// src: RTTI - BSResource::Location vftable slot 9; stub returning zero.
int BSResource::Location::FUN_140196e00()
{
    return 0;
}
}   // namespace f4m_140196e00

// @f4 0x140196e10
namespace f4m_140196e10 {
// Default virtual implementation for BSResource::Location, vtable slot 1;
// returns a zeroed 32-bit value and touches nothing else.
int FUN_140196e10() // src: RTTI (BSResource::Location, vtable slot 1)
{
    return 0;
}
}   // namespace f4m_140196e10

// @f4 0x140196e20
namespace f4m_140196e20 {
namespace BSResource {
class Location;

// src: RTTI and the modding community virtual interface.
uint32_t DoQBufferHint(const Location*)
{
    return 64 * 1024;
}
}
}   // namespace f4m_140196e20

// @f4 0x140196e30
namespace f4m_140196e30 {
namespace BSResource
{
    class Location;
}

// src: RTTI and CommonLibF4, BSResource::Location::DoUnmount, slot 2.
extern "C" void FUN_140196e30(BSResource::Location*)
{
}
}   // namespace f4m_140196e30

// @f4 0x140196e40
namespace f4m_140196e40 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary400(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x400) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x400);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_140196e40

// @f4 0x140196f50
namespace f4m_140196f50 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140196f50(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140196f50(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140196f50

// @f4 0x140196fb0
namespace f4m_140196fb0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140196fb0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140196fb0
