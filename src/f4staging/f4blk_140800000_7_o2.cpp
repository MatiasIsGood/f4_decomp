// src/f4staging/f4blk_140800000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140807000
namespace f4m_140807000 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a58620;  // the cached result
extern void* DAT_145b067a0;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a58620). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void FUN_140807000()
{
    LazyResult* result = DAT_145a58620;
    DAT_145b067a0 = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a58620 = 0;
    }
}
}   // namespace f4m_140807000

// @f4 0x140807040
namespace f4m_140807040 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a58608;  // the cached result
extern void* DAT_145b06788;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a58608). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void FUN_140807040()
{
    LazyResult* result = DAT_145a58608;
    DAT_145b06788 = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a58608 = 0;
    }
}
}   // namespace f4m_140807040

// @f4 0x140807080
namespace f4m_140807080 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline (count after the inline space).
struct SmallArray10 : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x8-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void FUN_140807080(SmallArray10* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x8);
}
}   // namespace f4m_140807080

// @f4 0x140807330
namespace f4m_140807330 {
struct SmallArray_140807330
{
    uint32_t flags;             // 0x00: bit 31 = elements live inline at 0x08
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[16];
    };
    BSTArrayBase base;          // 0x18

    void* Data() { return (flags & 0x80000000) ? (void*)inlineData : heapData; }

    void FUN_140807330(uint32_t index, uint32_t count);
};

void SmallArray_140807330::FUN_140807330(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    uint32_t total = count;
    uint32_t remaining = size - index - count;
    if (remaining < count)
        count = remaining;
    uint32_t src = size - count;
    base.MoveItems(Data(), index, src, count, 8);
    base.size -= total;
}
}   // namespace f4m_140807330

// @f4 0x140807390
namespace f4m_140807390 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_140807390 {
    uint8_t items[0x600];
    Page_140807390* next;
};

struct ChunkQueue_140807390 {
    uint64_t unk00;
    Page_140807390* head;
    Page_140807390** tailNext;
    Page_140807390* tail;
    Page_140807390* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140807390(ChunkQueue_140807390* queue, bool freePages) {
    Page_140807390* cur = queue->head;
    Page_140807390* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_140807390

// @f4 0x140807490
namespace f4m_140807490 {
// src: reasoned name. A block of a chunked queue: 0x600 bytes of items, then the link to the next block.
struct QueueBlock600 {
    char items[0x600];    // 000
    QueueBlock600* next;  // 600
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition600 {
    QueuePosition600(char* item, QueueBlock600* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock600* block;  // 08
};

// src: reasoned name. A chunked queue of 0x600-byte blocks.
struct ChunkedQueue600 {
    void* unk00;           // 00
    QueueBlock600* first;  // 08
    void* unk10;           // 10
    QueueBlock600* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue600Reader_140807490 : public ChunkedQueue600 {
public:
    QueuePosition600 FUN_140807490();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition600 ChunkedQueue600Reader_140807490::FUN_140807490()
{
    return writePosition == readPosition ? QueuePosition600(ReadStart(), 0)
                                         : QueuePosition600(first ? writePosition : 0, first);
}
}   // namespace f4m_140807490

// @f4 0x140807640
namespace f4m_140807640 {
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
bool FUN_140807640(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140807640

// @f4 0x140807690
namespace f4m_140807690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140807690(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140807690

// @f4 0x1408076e0
namespace f4m_1408076e0 {
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool a4);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_14080ac10(void* self, uint32_t count);

extern "C" uint8_t DAT_142d05718[];
extern "C" uint8_t DAT_142d05738[];
extern "C" void* DAT_1459d7600;
extern "C" uint8_t DAT_14374b534[];
extern "C" uint32_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

struct Cls_1408076e0 {
    void* vtable;
    uint8_t unk08[0x14];
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    void* unk28;
    uint8_t unk30[8];
    void* unk38;
    uint8_t unk40[0x10];
    uint8_t unk50[0x10];
};

extern "C" Cls_1408076e0* FUN_1408076e0(Cls_1408076e0* self)
{
    self->vtable = DAT_142d05718;
    void* p = &self->unk08;
    if (p != nullptr) {
        DAT_1459d7600 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_1459d7600 = nullptr;
    }
    self->vtable = DAT_142d05738;
    uint32_t ebx = 1;
    int ecx = 0x1f;
    do {
        uint32_t eax = static_cast<uint32_t>(ecx);
        --ecx;
        if (eax == 0) {
            break;
        }
        ebx += ebx;
    } while (ebx < 0x32);
    self->unk1c = ebx;
    self->unk20 = ebx;
    self->unk28 = DAT_14374b534;
    self->unk24 = ebx;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    uint64_t size = static_cast<uint64_t>(ebx) * 3 * 8;
    void* mem = FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    self->unk38 = mem;
    if (mem != nullptr) {
        uint32_t count = self->unk1c;
        if (count != 0) {
            uint8_t* q = reinterpret_cast<uint8_t*>(mem) + 0x10;
            do {
                *reinterpret_cast<void**>(q) = nullptr;
                q += 0x18;
                --count;
            } while (count != 0);
        }
    }
    FUN_141b10fd0(&self->unk40);
    FUN_141b10d00(&self->unk50);
    FUN_14080ac10(&self->unk40, 0x32);
    return self;
}
}   // namespace f4m_1408076e0

// @f4 0x1408077f0
namespace f4m_1408077f0 {
struct RecursiveLock
{
    volatile long owner;
    volatile long depth;

    void Leave() throw()
    {
        const long previous = depth;
        if (previous - 1 == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct RefCounted
{
    virtual ~RefCounted() throw();
    long references;
};

struct ObjectPtr
{
    RefCounted* object;

    ObjectPtr() throw() : object(0) {}

    void Release() throw()
    {
        RefCounted* current = object;
        if (current && _InterlockedDecrement(&current->references) == 0)
        {
            delete current;
        }
    }
};

struct Provider
{
    typedef bool (*GetObject)(Provider*, ObjectPtr&);
    const void* const* operations;


};

struct Request
{
    Provider& GetProvider() throw()
    {
        const size_t providerOffset = 0x48;
        return *reinterpret_cast<Provider*>(reinterpret_cast<char*>(this) + providerOffset);
    }
};

struct TargetList;
struct VisitContext
{
    TargetList* targets;
    Request* request;
};

struct TargetOwner
{
    TargetList* Targets() throw()
    {
        const size_t targetsOffset = 0x10;
        return reinterpret_cast<TargetList*>(reinterpret_cast<char*>(this) + targetsOffset);
    }

    void FUN_1408077f0(Request* request);
};

extern RecursiveLock DAT_145a58808;
void FUN_1400244d0(RecursiveLock* lock, uint32_t spinCount) throw();
void FUN_140808a40(RefCounted* object, VisitContext* const& context) throw();

void TargetOwner::FUN_1408077f0(Request* request)
{
    FUN_1400244d0(&DAT_145a58808, 0);
    Provider& provider = request->GetProvider();
    const void* const* operations = provider.operations;
    ObjectPtr resolved;
    if (reinterpret_cast<Provider::GetObject>(operations[4])(&provider, resolved))
    {
        RefCounted* object = resolved.object;
        VisitContext context = { Targets(), request };
        VisitContext* visitor = &context;
        FUN_140808a40(object, visitor);
    }
    resolved.Release();
    DAT_145a58808.Leave();
}
}   // namespace f4m_1408077f0

// @f4 0x1408078c0
namespace f4m_1408078c0 {
extern BSSpinLock DAT_145a58808;

void FUN_140808b60(void* arg, void* context);

struct Pair_1408078c0 {
    void* first;
    void* second;
};

void FUN_1408078c0(uint8_t* target, void** source)
{
    DAT_145a58808.Lock(0);

    if (*source != 0)
    {
        Pair_1408078c0 pair;
        pair.first = target + 0x10;
        pair.second = target + 0x40;
        void* context = &pair;
        FUN_140808b60(*source, &context);
    }

    DAT_145a58808.Unlock();
}
}   // namespace f4m_1408078c0

// @f4 0x140807950
namespace f4m_140807950 {
extern void* DAT_1459d7600;
extern void* DAT_145a58830;
extern void* DAT_145b067c8;

void* FUN_1408076e0(void* aManager);

void FUN_140807950()
{
    if (DAT_1459d7600 == 0)
    {
        DAT_1459d7600 = FUN_1408076e0(&DAT_145a58830);
    }
    DAT_145b067c8 = DAT_1459d7600;
}
}   // namespace f4m_140807950

// @f4 0x140807990
namespace f4m_140807990 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_1459d7600;  // the cached result
extern void* DAT_145b067c8;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_1459d7600). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void FUN_140807990()
{
    LazyResult* result = DAT_1459d7600;
    DAT_145b067c8 = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_1459d7600 = 0;
    }
}
}   // namespace f4m_140807990

// @f4 0x1408079d0
namespace f4m_1408079d0 {
extern "C" void FUN_1400244d0(void* lock, uint32_t flags);
extern "C" void FUN_140808800(void* self, void* arg);

extern "C" uint32_t DAT_145a58808;
extern "C" volatile long DAT_145a5880c;

struct Cls_1408079d0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint8_t unk40[0x08];
};

struct RefCounted_1408079d0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct VtblHolder_1408079d0 {
    uint8_t unk00[0x48];
    void* vtbl;
};

extern "C" void FUN_1408079d0(Cls_1408079d0* self, VtblHolder_1408079d0* holder)
{
    FUN_1400244d0(&DAT_145a58808, 0);

    void* result = nullptr;
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(holder) + 0x48);
    bool ok = reinterpret_cast<bool(*)(void*, void**)>(vtbl[4])(reinterpret_cast<uint8_t*>(holder) + 0x48, &result);
    if (ok) {
        uint8_t* ctx = reinterpret_cast<uint8_t*>(self) + 0x10;
        void* p1 = ctx;
        void* p2 = reinterpret_cast<uint8_t*>(self) + 0x40;
        void* p3 = holder;
        void* args[3];
        args[0] = p1;
        args[1] = p2;
        args[2] = p3;
        void* arg = args;
        FUN_140808800(result, &arg);
    }

    void* rc = result;
    if (rc != nullptr) {
        RefCounted_1408079d0* obj = reinterpret_cast<RefCounted_1408079d0*>(rc);
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }

    long count = DAT_145a5880c;
    if (count - 1 == 0) {
        DAT_145a58808 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a5880c, 0, count);
    } else {
        _InterlockedDecrement(&DAT_145a5880c);
    }
}
}   // namespace f4m_1408079d0

// @f4 0x140807ba0
namespace f4m_140807ba0 {
struct Entry_140807ba0
{
    uint8_t pad00[0x1d];
    uint8_t skip;       // 0x1d
    uint8_t pad1e;
    uint8_t pending;    // 0x1f
    uint8_t pad20[8];
};

struct Owner_140807ba0
{
    uint8_t pad00[0x40];
    Entry_140807ba0* data;  // 0x40
    uint32_t pad48;
    uint32_t pad4c;
    uint32_t size;          // 0x50

    Entry_140807ba0* begin() { return size == 0 ? 0 : data; }
    Entry_140807ba0* end() { return size == 0 ? 0 : data + size; }
};

void FUN_140807ba0(Owner_140807ba0* self)
{
    Entry_140807ba0* it = self->begin();
    Entry_140807ba0* last = self->end();
    for (; it != last; ++it)
    {
        if (!it->skip)
            it->pending = 0;
    }
}
}   // namespace f4m_140807ba0

// @f4 0x140807bf0
namespace f4m_140807bf0 {
// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned from the handle comparison
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle();

    Handle handle; // src: reasoned from the handle comparison
};

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// src: RTTI
class hkbSpatialQueryInterface
{
public:
    virtual ~hkbSpatialQueryInterface();
};

// src: PC_PDB_2019 0x14080a750, 0x14080a780
class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    ObjectRefHandle refr;
    float hitFraction; // src: reasoned from the castRay output parameters
    NiPoint3 hitNormal;
    bool castPending;
    bool graphCastResults;
    bool hasCastResults;
    bool hit;
    uint64_t unknownCastData;
};

static_assert(sizeof(CachedRaycastData) == 40, "Cached raycast entry size");

// src: PC_PDB_2019 0x140809610
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class hkbCharacter;
struct BSTDefaultScatterTable;

// src: PC_PDB_2019 0x140807bf0
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: modding community, scatter table layout
template <class Key, class Value, class ScatterTable>
class BSTHashMap
{
    struct Entry
    {
        BSTTuple<Key, Value> item;
        Entry* next;
    };

    uint64_t unknownTableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const Entry* endSentinel;
    uint64_t unknownAllocatorState;
    Entry* entries;
};

// src: RTTI
class BSIFootIkRaycastInterfaceDB
{
public:
    virtual ~BSIFootIkRaycastInterfaceDB();
};

struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 0x140807bf0
template <class T, class BufferPolicy>
struct BSTSingletonSDM
{
    bool initialized; // src: reasoned from singleton state
};

// src: PC_PDB_2019 0x140807bf0
class BGSFootIkRaycastInterfaceDB
    : public BSIFootIkRaycastInterfaceDB,
      public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const;

private:
    BSTHashMap<const hkbCharacter*, BSTTuple<ObjectRefHandle, int>, BSTDefaultScatterTable> CharacterCastM;
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> CachedRaycastA;
};

static_assert(sizeof(BGSFootIkRaycastInterfaceDB) == 88, "Foot IK raycast database size");

// src: PC_PDB_2019 0x140807bf0
bool BGSFootIkRaycastInterfaceDB::GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const
{
    bool found = false;
    for (uint32_t index = 0; index < CachedRaycastA.size && !found; ++index)
    {
        if (!CachedRaycastA[index].graphCastResults)
        {
            const ObjectRefHandle cachedRefr = CachedRaycastA[index].refr;
            if (cachedRefr.handle.value == arRefr.GetHandle().handle.value)
            {
                arbHit = CachedRaycastA[index].hit;
                found = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_140807bf0

// @f4 0x140807f00
namespace f4m_140807f00 {
extern float DAT_142c48d60;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_140807f00()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140807f00
