// src/f4staging/f4blk_1401d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1401d9060
namespace f4m_1401d9060 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_1401d9bb0(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1401d9060(NiAVObject* object)
{
    FUN_1401d9bb0(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1401d9060

// @f4 0x1401d9080
namespace f4m_1401d9080 {
// The BSFixedString destructor.  src: traced callee
extern "C" void FUN_141b41e60(void* pObject);

// The object that owns the string array.  src: reasoned name
struct StringArrayOwner {
    uint8_t m_pad000[0x2008];
    uint8_t m_strings[64 * 16];   // +0x2008
};

// Destroys the string array from the last entry back.  src: reasoned name
void FUN_1401d9080(StringArrayOwner* self)
{
    int i = 63;
    uint8_t* p = self->m_strings + 64 * 16;

    for (; i >= 0; --i) {
        p -= 0x10;
        FUN_141b41e60(p);
    }
}
}   // namespace f4m_1401d9080

// @f4 0x1401d9120
namespace f4m_1401d9120 {
// src: PC_PDB_2019 0x1401d9120

class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<LipSynchAnim*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[608];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {

template <>
RHandleType<
    Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    EntryDB<LipSynchAnimDB::DBTraits>
>& RHandleType<
    Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    EntryDB<LipSynchAnimDB::DBTraits>
>::operator=(Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<LipSynchAnimDB::DBTraits>* db = DAT_1458d0790;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1401d9120

// @f4 0x1401d91a0
namespace f4m_1401d91a0 {
void FUN_141b41ed0(void*, void*);

void* FUN_1401d91a0(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    FUN_141b41ed0(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1401d91a0

// @f4 0x1401d9360
namespace f4m_1401d9360 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401d8f10(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401d9360(void* object, uint32_t flags)
{
    FUN_1401d8f10(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d9360

// @f4 0x1401d93c0
namespace f4m_1401d93c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1401d93c0(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1401d93c0

// @f4 0x1401d9420
namespace f4m_1401d9420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5f928;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401d9420(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5f928;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401d9420

// @f4 0x1401d9470
namespace f4m_1401d9470 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5f928;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401d9470(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5f928;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401d9470

// @f4 0x1401d94c0
namespace f4m_1401d94c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401d5480(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401d94c0(void* object, uint32_t flags)
{
    FUN_1401d5480(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d94c0

// @f4 0x1401d9530
namespace f4m_1401d9530 {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* FUN_141b41ed0(void* destination, void* source, Heap* heap);

void* FUN_1401d9530(uint8_t* begin, uint8_t* node, Heap* heap)
{
    void* target = ((Node*)node)->target;
    FUN_141b41ed0(&heap->unknown008, &((Storage*)begin)->entries[(uint32_t)((node - begin - 0x400) >> 6)], heap);
    ((Node*)node)->target = nullptr;
    return target;
}
}   // namespace f4m_1401d9530

// @f4 0x1401d9580
namespace f4m_1401d9580 {
struct _1401d9580_VolInt {
    volatile long v;
    _1401d9580_VolInt() {}
    explicit _1401d9580_VolInt(long x) : v(x) {}
};

static __forceinline long _1401d9580_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1401d9580_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1401d9630(_1401d9580_Lock* self, void* arg);
}


struct _1401d9580_Lock {
    _1401d9580_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1401d9580_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1401d9580_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x1401d9580
    void WithReadLock_1401d9580(void* arg);
};


void _1401d9580_Lock::WithReadLock_1401d9580(void* arg) {
    LockRead();
    FUN_1401d9630(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1401d9580

// @f4 0x1401d9630
namespace f4m_1401d9630 {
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

extern Entry DAT_1436cb704;

Entry** FUN_1401dc370(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1401d9630(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_1401dc370(a_map, a_key, &DAT_1436cb704);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb704 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1401d9630

// @f4 0x1401d96b0
namespace f4m_1401d96b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void FUN_1401d96b0(volatile long* lock, uint32_t* spin)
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
}   // namespace f4m_1401d96b0

// @f4 0x1401d9740
namespace f4m_1401d9740 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void FUN_1401d9740(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1401d9740

// @f4 0x1401d97c0
namespace f4m_1401d97c0 {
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

DestinationObject* FUN_1401dc060(TargetObject* object, SourceObject* source);

uint32_t FUN_1401d97c0(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = FUN_1401dc060(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_1401d97c0

// @f4 0x1401d97f0
namespace f4m_1401d97f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing1401d97f0 {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1401d97f0(LockFreePointerRing1401d97f0* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1401d97f0

// @f4 0x1401d9900
namespace f4m_1401d9900 {
struct EventSlot
{
    uint64_t value;
};

struct EventPage
{
    EventSlot slots[128];
    EventPage* next;
};

class EventIterator
{
public:
    EventIterator(EventSlot* position, EventPage* page) : position(position), page(page) {}

private:
    EventSlot* position;
    EventPage* page;
};

struct EventQueue
{
    EventPage* firstPage;
    EventPage* lastPage;
    EventPage* freePage;
    EventPage* readPage;
    uint64_t unknown20;
    EventSlot* readPosition;
    EventSlot* writePosition;

    EventSlot* EmptyPosition() const
    {
        EventSlot* position = readPosition;
        if (readPage && position >= readPage->slots + 128)
        {
            EventPage* next = readPage->next;
            if (next)
            {
                position = next->slots;
            }
        }
        return position;
    }

    EventIterator FUN_1401d9900() const;
};

EventIterator EventQueue::FUN_1401d9900() const
{
    return writePosition == readPosition
        ? EventIterator(EmptyPosition(), 0)
        : EventIterator(lastPage ? writePosition : 0, lastPage);
}
}   // namespace f4m_1401d9900

// @f4 0x1401d9970
namespace f4m_1401d9970 {
struct Source_1401d9970;

struct Reader_1401d9970
{
    void  FUN_141cc5c70(Source_1401d9970* source, bool flag); // constructor
    void* FUN_1401d5600();
    void  FUN_141cc5dc0();                                     // destructor

    uint8_t unk00[0x20];
};

struct Result_1401d9970
{
    uint8_t unk00[0x20];
    void*   value; // 0x20
};

// Reads a value from the source and stores it in the result.
void FUN_1401d9970(void* unk1, Source_1401d9970* source, void* unk3, void* unk4, Result_1401d9970* result)
{
    Reader_1401d9970 reader;
    reader.FUN_141cc5c70(source, true);
    result->value = reader.FUN_1401d5600();
    reader.FUN_141cc5dc0();
}
}   // namespace f4m_1401d9970

// @f4 0x1401d99c0
namespace f4m_1401d99c0 {
struct EntryNode_1401d99c0 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_1401d99c0* apEntry);
extern "C" void FUN_140011ed0(void* apQueue, EntryNode_1401d99c0* apEntry);

struct QueueSlot_1401d99c0 {
    EntryNode_1401d99c0* pHead;
    EntryNode_1401d99c0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1401d99c0* apEntry) {
        FUN_140011ed0(this, apEntry);
    }
};

struct BucketQueue_1401d99c0 {
    QueueSlot_1401d99c0 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1401d99c0* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase_1401d99c0 {
    uint64_t aHeader[1216];
    BucketQueue_1401d99c0 Queue;

    void CancelEntry(EntryNode_1401d99c0* apEntry);
};

// src: PC_PDB_2019 0x1401d99c0
void EntryDBBase_1401d99c0::CancelEntry(EntryNode_1401d99c0* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        Queue.Push(apEntry);
    }
}
}   // namespace f4m_1401d99c0

// @f4 0x1401d9a10
namespace f4m_1401d9a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_1401da1e0(void*);

void FUN_1401d9a10(Object* apArg1)
{
    FUN_1401da1e0(&apArg1->m100);
}
}   // namespace f4m_1401d9a10

// @f4 0x1401d9a20
namespace f4m_1401d9a20 {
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
void FUN_1401d9a20(ObjectArena* arena, bool release)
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
}   // namespace f4m_1401d9a20

// @f4 0x1401d9b70
namespace f4m_1401d9b70 {
struct Object
{
    uint8_t unknown000[0x400];
    uint32_t unknown400;
    uint8_t unknown404[0x7c];
    uint32_t unknown480;
    uint8_t unknown484[0x7c];
    uint32_t unknown500;
    uint8_t unknown504[0x7c];
    uint32_t unknown580;
};

void FUN_1401d9b70(Object* object)
{
    memset(object, 0, 0x400);
    object->unknown400 = 0;
    object->unknown500 = 0;
    object->unknown480 = 0;
    object->unknown580 = 0;
}
}   // namespace f4m_1401d9b70

// @f4 0x1401d9bb0
namespace f4m_1401d9bb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_1401d9bb0(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1401d9bb0

// @f4 0x1401d9c70
namespace f4m_1401d9c70 {
// FUN_1401d9c70: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1401d9c70(bool releaseBlock);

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

void SlotPool::FUN_1401d9c70(bool releaseBlock)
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
}   // namespace f4m_1401d9c70

// @f4 0x1401d9e90
namespace f4m_1401d9e90 {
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
HeapObject* FUN_1401d9e90(void* owner, void* argument)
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
}   // namespace f4m_1401d9e90

// @f4 0x1401d9f20
namespace f4m_1401d9f20 {
void FUN_1401d9f50(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_1401d9f20(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_1401d9f50(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1401d9f20

// @f4 0x1401d9f50
namespace f4m_1401d9f50 {
struct FUN_1401d9f50_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_1401d76f0(void* table, void* key, void* create);
void* FUN_1401d9580(void* table, void* key);
void* FUN_1401d7a80(void* table, void* key, void* args);
void  FUN_1401da9d0();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_1401d9120(void** slot, void* value);
int   FUN_1401da090(FUN_1401d9f50_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_1401d9f50(FUN_1401d9f50_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_1401d76f0(&owner->table, key, (void*)&FUN_1401da9d0);
    }
    else
    {
        entry = FUN_1401d9580(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_1401d7a80(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_1401d9120(slot, 0);
    return FUN_1401da090(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1401d9f50
