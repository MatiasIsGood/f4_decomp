// src/f4staging/f4blk_1414a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x1414ab050
namespace f4m_1414ab050 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, Object*, int);
void FUN_141b0f450(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_1414ab050(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414ab050

// @f4 0x1414ab0f0
namespace f4m_1414ab0f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytes);
    virtual void BlockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

struct ProjectDBData {
    const void* const* vtable;
    uint16_t unk08;
    uint16_t memSize;

    void FUN_1414a6340();
    ProjectDBData* FUN_1414ab0f0(uint32_t flags);
};

// Destroys the object and, when asked, returns its block to the thread's Havok heap.
ProjectDBData* ProjectDBData::FUN_1414ab0f0(uint32_t flags) {
    FUN_1414a6340();
    if (flags & 1) {
        int size = memSize == 0xffff ? 0x198 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_1414ab0f0

// @f4 0x1414ab150
namespace f4m_1414ab150 {
// The queue's vtables (primary, then the notify base's).  src: RTTI BShkbHkxDB::QueuedHandles
extern void* DAT_142db9a18[];
extern void* DAT_142db9ad0[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_14054dfb0(HandleArray* array, bool freeMemory) throw();   // BSTArray<...>::Clear
void FUN_141b10fc0(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: RTTI BSResource::IEntryDB<PostFlushNotify>
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_14054dfb0(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BShkbHkxDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142db9a18;
        LockBase::vtable = DAT_142db9ad0;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* FUN_1414ab150(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1414ab150

// @f4 0x1414ab200
namespace f4m_1414ab200 {
// StreamAdaptor scalar deleting destructor (vtable slot 0): run the base-class
// destructor, then, when the delete flag is set, release the object through the
// per-thread memory manager with the size recorded in the object header.

class Manager;

class StreamAdaptor {
public:
    void* vftable;         // +0x00
    unsigned short unk08;  // +0x08
    unsigned short size;   // +0x0a
};

class Manager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Free(void* block, unsigned int size);  // +0x10
};

struct ThreadContext {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Manager* manager;  // +0x58
};

void FUN_1414aa770(StreamAdaptor* self);

extern unsigned int DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

StreamAdaptor* FUN_1414ab200(StreamAdaptor* self, int flags) {
    FUN_1414aa770(self);
    if ((flags & 1) != 0) {
        unsigned int size = 0x20;
        unsigned short stored = self->size;
        if (stored != 0xffff) size = stored;
        ThreadContext* ctx = static_cast<ThreadContext*>(TlsGetValue(DAT_145b02960));
        ctx->manager->Free(self, size);
    }
    return self;
}
}   // namespace f4m_1414ab200

// @f4 0x1414ab260
namespace f4m_1414ab260 {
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

extern void FUN_1417486a0(hkReferencedObject* self);

void* FUN_1414ab260(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417486a0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1414ab260

// @f4 0x1414ab2c0
namespace f4m_1414ab2c0 {
extern uint8_t* DAT_145b02960;
extern void* DAT_142db97d8;
extern void* DAT_142db97b8;

struct Deleter_1414ab2c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_1414ab2c0 {
    uint8_t unk00[0x58];
    Deleter_1414ab2c0* deleter;
};

struct Object_1414ab2c0 {
    void* vtable;              
    uint8_t unk08[2];
    uint16_t size;             
    uint8_t unk0c[0x14];
    void* vtable20;            
};

void FUN_1417486a0(Object_1414ab2c0* object);

Object_1414ab2c0* FUN_1414ab2c0(Object_1414ab2c0* object, uint32_t flags)
{
    object->vtable = &DAT_142db97d8;
    object->vtable20 = &DAT_142db97b8;
    FUN_1417486a0(object);

    if (flags & 1)
    {
        uint32_t size = 0x30;
        uint16_t stored = object->size;
        if (stored != 0xffff)
            size = stored;

        TlsBlock_1414ab2c0* tls = (TlsBlock_1414ab2c0*)TlsGetValue((DWORD)(uintptr_t)DAT_145b02960);
        Deleter_1414ab2c0* deleter = tls->deleter;
        deleter->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1414ab2c0

// @f4 0x1414ab340
namespace f4m_1414ab340 {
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

class BSAnimationDBData;

namespace BShkbHkxDB {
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
    BSAnimationDBData*,
    EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs,
    DAP,
    64> AnimationCacheTraits;

// src: PC_PDB_2019 0x1414ab340
template <>
AnimationCacheTraits::TEntry* REntryCache<AnimationCacheTraits>::AcquireIfExist(const ID& arID)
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
}   // namespace f4m_1414ab340

// @f4 0x1414ab3f0
namespace f4m_1414ab3f0 {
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

extern Entry DAT_1436cb10c;

Entry** FUN_1414ae1e0(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1414ab3f0(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_1414ae1e0(a_map, a_key, &DAT_1436cb10c);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb10c && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1414ab3f0

// @f4 0x1414ab470
namespace f4m_1414ab470 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void FUN_1414ab470(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace f4m_1414ab470

// @f4 0x1414ab600
namespace f4m_1414ab600 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown1414ab600Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown1414ab600Functor {
    const void* const* vtable;
    Unknown1414ab600Allocator* allocator;
};

struct Unknown1414ab600Field {
    void* unk00;
};

void FUN_141b41e40(Unknown1414ab600Field* field, Unknown1414ab600Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown1414ab600Item {
    Unknown1414ab600Item(Unknown1414ab600Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        FUN_141b41e40(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown1414ab600Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown1414ab600 {
public:
    Unknown1414ab600Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown1414ab600Item*>(items);
    }

    uint32_t FUN_1414ab600(Unknown1414ab600Item& item);

    Unknown1414ab600Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown1414ab600::FUN_1414ab600(Unknown1414ab600Item& item)
{
    Unknown1414ab600Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown1414ab600Item(static_cast<Unknown1414ab600Item&&>(item));
    return index;
}
}   // namespace f4m_1414ab600

// @f4 0x1414ab6b0
namespace f4m_1414ab6b0 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* FUN_1414adf60(TargetObject* object, SourceObject* source);

uint32_t FUN_1414ab6b0(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = FUN_1414adf60(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_1414ab6b0

// @f4 0x1414ab720
namespace f4m_1414ab720 {
struct BSQueuedResourceCollectionBSResource_EntryDBBShkbHkxDB_DBTraits2_HandleEntry;  // BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>
struct BSQueuedResourceCollectionBSResource_EntryDBBShkbHkxDB_DBTraits2_HandleEntryArraySmall48 : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSQueuedResourceCollectionBSResource_EntryDBBShkbHkxDB_DBTraits2_HandleEntryArraySmall48::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry) */);
}
}   // namespace f4m_1414ab720

// @f4 0x1414ab780
namespace f4m_1414ab780 {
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
Cursor* FUN_1414ab780(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1414ab780

// @f4 0x1414ab800
namespace f4m_1414ab800 {
// BSResource::EntryDBBase<...>::FUN_1414ab800
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" int  FUN_141b6e370(Entry *apEntry);
extern "C" void FUN_140005280(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[32];         // +0x0000
    unsigned int m_uiCount;             // +0x300
};

struct EntryDBBase
{
    char             m_pad00[0x22600];
    EntryBucketQueue ReleaseQueue;      // +0x22600

    void FUN_1414ab800(Entry *apEntry);
};

void EntryDBBase::FUN_1414ab800(Entry *apEntry)
{
    if (FUN_141b6e370(apEntry) != 1)
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 31;

    Bucket *bucket = &queue.m_Buckets[a[0] & 31];
    FUN_140005280(bucket, apEntry);
}
}   // namespace f4m_1414ab800

// @f4 0x1414ab850
namespace f4m_1414ab850 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_1414ac3b0(void*);

void FUN_1414ab850(Object* apArg1)
{
    FUN_1414ac3b0(&apArg1->m100);
}
}   // namespace f4m_1414ab850

// @f4 0x1414ab860
namespace f4m_1414ab860 {
// src: PC_PDB_2019 0x1414ab860
// void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >::Clear(bool abFreeMemory) (BSAnimation/BShkbHkxDB.cpp):
// drops each loaded behaviour's Havok reference and, when asked, frees the storage.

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

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (LoadedBehavior, reduced)
struct LoadedBehavior
{
    hkRefPtr<hkReferencedObject> spBehavior;
};

template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >::Clear(bool abFreeMemory);
}   // namespace f4m_1414ab860

// @f4 0x1414ab920
namespace f4m_1414ab920 {
class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits>;
}

extern "C" HkxDB* DAT_1438ccfd0;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        static EntryDB* GetSingleton() { return DAT_1438ccfd0; }

        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* pE = pEntry;
            if (pE) {
                DB* pDB = DB::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pE))
                    pDB->ReleaseQueue.Push(pE);
            }
        }
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

typedef BSResource::RHandleType<HkxEntry, HkxDB> HkxHandle;

// src: PC_PDB_2019 0x1414ab920
template <>
void BSTArray<HkxHandle, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) {
    HkxHandle* pData = static_cast<HkxHandle*>(data);
    if (pData) {
        uint32_t uiCount = size;
        for (uint32_t i = 0; i < uiCount; ++i)
            pData[i].~HkxHandle();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1414ab920

// @f4 0x1414ab9d0
namespace f4m_1414ab9d0 {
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
void FUN_1414ab9d0(ObjectArena* arena, bool release)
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
}   // namespace f4m_1414ab9d0

// @f4 0x1414abb20
namespace f4m_1414abb20 {
// FUN_1414abb20: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1414abb20 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1414abb20 {
    void FUN_1414abb20();

    uint64_t       table[0x800];  // 0
    Bucket_1414abb20 buckets[4];    // 4000
};

void Object_1414abb20::FUN_1414abb20()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1414abb20

// @f4 0x1414abb60
namespace f4m_1414abb60 {
// FUN_1414abb60: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1414abb60(bool releaseBlock);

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

void SlotPool::FUN_1414abb60(bool releaseBlock)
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
}   // namespace f4m_1414abb60

// @f4 0x1414abbf0
namespace f4m_1414abbf0 {
// Fills a freshly allocated entry when there is one: copies the name from a_name, the value a_value points to and
// the link a_next.

struct EntryName
{
	void FUN_141b41d70(const EntryName& a_source);

	void* data;  // 00
};

struct NamedEntry
{
	EntryName name;  // 00
	void* value;     // 08
	void* next;      // 10
};

void FUN_1414abbf0(NamedEntry* a_entry, void* a_next, const EntryName& a_name, void* const* a_value)
{
	if (a_entry) {
		a_entry->name.FUN_141b41d70(a_name);
		a_entry->value = *a_value;
		a_entry->next = a_next;
	}
}
}   // namespace f4m_1414abbf0

// @f4 0x1414abc40
namespace f4m_1414abc40 {
class BSFixedString;
class FactoryManager_1414abc40;

class FactoryCreator_1414abc40
{
public:
    virtual ~FactoryCreator_1414abc40();
    virtual void* Create();
};

FactoryManager_1414abc40* FUN_1414ad010();
FactoryCreator_1414abc40* FUN_1414ac700(FactoryManager_1414abc40* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1414abc40(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1414abc40* creator = FUN_1414ac700(FUN_1414ad010(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1414abc40

// @f4 0x1414abc80
namespace f4m_1414abc80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ProjectAllocator
{
    virtual void Release();
    virtual void* Allocate(unsigned size);
};

struct ProjectThreadContext
{
    void* threadState;
    void* memoryRouter;
    void* frameAllocator;
    void* storageAllocator;
    void* jobContext;
    void* heapContext;
    void* scratchContext;
    void* resourceContext;
    void* animationContext;
    void* behaviorContext;
    void* projectContext;
    ProjectAllocator* projectAllocator;
};

struct AnimationDBData;

struct ProjectDBData
{
    void* dispatch;
    void* projectName;
    void* projectFile;
    void* projectState;
    AnimationDBData* AsAnimationData()
    {
        return reinterpret_cast<AnimationDBData*>(this + 1);
    }
};

extern unsigned long DAT_145b02960;
ProjectDBData* FUN_1414a61d0(void* storage);

AnimationDBData* FUN_1414abc80()
{
    ProjectThreadContext* thread = static_cast<ProjectThreadContext*>(TlsGetValue(DAT_145b02960));
    void* storage = thread->projectAllocator->Allocate(0x198);
    ProjectDBData* project = storage ? FUN_1414a61d0(storage) : 0;
    return project ? project->AsAnimationData() : 0;
}
}   // namespace f4m_1414abc80

// @f4 0x1414abcd0
namespace f4m_1414abcd0 {
class BSAnimationDBData
{
public:
    virtual ~BSAnimationDBData();
};

struct hkArrayVoid
{
    hkArrayVoid() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkLoader : public hkReferencedObject
{
public:
    hkLoader() {}
    virtual ~hkLoader();

    hkArrayVoid m_loaded;       // 10
};

namespace BShkbHkxDB
{
class hkxDBData : public hkLoader, public BSAnimationDBData
{
public:
    hkxDBData() : unk28(0) {}
    virtual ~hkxDBData();

    uint64_t unk28;
};
}

template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template <class T, class Base>
class BSTDerivedCreator : public IBSTCreator<Base>
{
public:
    virtual Base* Create() const { return new T; }
};

// src: PC_PDB_2019 0x1414abcd0
template class BSTDerivedCreator<BShkbHkxDB::hkxDBData, BSAnimationDBData>;
}   // namespace f4m_1414abcd0

// @f4 0x1414abd50
namespace f4m_1414abd50 {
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
HeapObject* FUN_1414abd50(void* owner, void* argument)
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
}   // namespace f4m_1414abd50

// @f4 0x1414abdd0
namespace f4m_1414abdd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1414abdd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1414abdd0

// @f4 0x1414abe10
namespace f4m_1414abe10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1414abe10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1414abe10

// @f4 0x1414abe60
namespace f4m_1414abe60 {
void FUN_1414abf00(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_1414abe60(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_1414abf00(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1414abe60

// @f4 0x1414abe90
namespace f4m_1414abe90 {
class BSAnimationDBData;

namespace BSResource {
    enum ErrorCode { EC_OK };
    struct ID {
        unsigned file;
        unsigned extension;
        unsigned directory;
        unsigned entry;
        ID(const char*);
    };
    template <class T, class D> class EntryDBTraits_;
}

namespace BSResource { template <class Traits> class EntryDB; template <class DB, class E> struct EntryDBTraits; template <class T, class A> class Entry; template <class E, class DB> class RHandleType; }

namespace BShkbHkxDB {
    struct DBTraits {
        class ArgsType {
        public:
            bool* pLoadedToken;
            void* DBDataType;
        };
    };
}

namespace BSResource {
    template <class DB, class E> struct EntryDBTraits { struct CArgs { }; };

    template <class E, class DB> class RHandleType { public: void* p; };
    template <class T, class A> class Entry { public: void* p; };

    class IEntryDB { public: virtual ~IEntryDB(); char pad[248]; };

    template <class T> class EntryDBBase {
    public:
        char pad[64];
    friend class EntryDB<BShkbHkxDB::DBTraits>;
    private:
        typedef RHandleType<Entry<BSAnimationDBData*, typename T::CArgs>, EntryDB<BShkbHkxDB::DBTraits> > Handle;
        ErrorCode Demand(const char* apNameText, const ID& aID, Handle& arResult, bool abCreateIfNotExist, const BShkbHkxDB::DBTraits::ArgsType& aArgs);
    };

    template <class Traits> class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > {
    public:
        typedef RHandleType<Entry<BSAnimationDBData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> > Handle;
        ErrorCode Demand(const char* apNameText, Handle& arResult, bool abCreateIfNotExist, const typename Traits::ArgsType& aArgs);
    };
}

// src: PC_PDB_2019 0x1414abe90
template <>
BSResource::ErrorCode BSResource::EntryDB<BShkbHkxDB::DBTraits>::Demand(const char* apNameText, Handle& arResult, bool abCreateIfNotExist, const BShkbHkxDB::DBTraits::ArgsType& aArgs)
{
    return EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > >::Demand(apNameText, ID(apNameText), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace f4m_1414abe90

// @f4 0x1414abf00
namespace f4m_1414abf00 {
struct FUN_1414abf00_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_1414a7d70(void* table, void* key, void* create);
void* FUN_1414ab340(void* table, void* key);
void* FUN_1414a8100(void* table, void* key, void* args);
void  FUN_1414ac970();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_1414aa8c0(void** slot, void* value);
int   FUN_1414ac0a0(FUN_1414abf00_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_1414abf00(FUN_1414abf00_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_1414a7d70(&owner->table, key, (void*)&FUN_1414ac970);
    }
    else
    {
        entry = FUN_1414ab340(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_1414a8100(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_1414aa8c0(slot, 0);
    return FUN_1414ac0a0(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1414abf00
