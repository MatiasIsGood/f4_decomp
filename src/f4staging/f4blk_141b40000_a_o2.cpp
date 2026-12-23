// src/f4staging/f4blk_141b40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <Windows.h>

// @f4 0x141b4a020
namespace f4m_141b4a020 {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage10000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x10000);
    fields[16384] = 0;
    fields[16416] = 0;
    return fields;
}
}   // namespace f4m_141b4a020

// @f4 0x141b4a0b0
namespace f4m_141b4a0b0 {
class BSThread {
public:
    BSThread();
    virtual ~BSThread();
    virtual unsigned ThreadProc();

private:
    CRITICAL_SECTION criticalSection;
    HANDLE thread;
    HANDLE creatorThread;
    DWORD threadID;
    DWORD creatorThreadID;
    bool initialized;
};

static_assert(sizeof(BSThread) == 0x50, "thread base size");

class BSSystemFileStreamer {
public:
    class Streamer {
    public:
        class StreamerThread : public BSThread {
        public:
            StreamerThread() : streamer(nullptr), running(false) {}
            virtual ~StreamerThread();

        private:
            Streamer* streamer;
            volatile bool running;
        };

        class ControlThread : public StreamerThread {
        public:
            ControlThread();
            virtual ~ControlThread();
            virtual unsigned ThreadProc();
        };
    };
};

// src: PC_PDB_2019 0x141b4a0b0
BSSystemFileStreamer::Streamer::ControlThread::ControlThread() {}
}   // namespace f4m_141b4a0b0

// @f4 0x141b4a140
namespace f4m_141b4a140 {
class BSThread {
public:
    BSThread();
    virtual ~BSThread();
    virtual unsigned ThreadProc();

private:
    CRITICAL_SECTION criticalSection;
    HANDLE thread;
    HANDLE creatorThread;
    DWORD threadID;
    DWORD creatorThreadID;
    bool initialized;
};

static_assert(sizeof(BSThread) == 0x50, "thread base size");

class BSSystemFileStreamer {
public:
    class Streamer {
    public:
        class StreamerThread : public BSThread {
        public:
            StreamerThread() : streamer(nullptr), running(false) {}
            virtual ~StreamerThread();

        private:
            Streamer* streamer;
            volatile bool running;
        };

        class PhysicalReadThread : public StreamerThread {
        public:
            PhysicalReadThread();
            virtual ~PhysicalReadThread();
            virtual unsigned ThreadProc();
        };
    };
};

// src: PC_PDB_2019 0x141b4a140
BSSystemFileStreamer::Streamer::PhysicalReadThread::PhysicalReadThread() {}
}   // namespace f4m_141b4a140

// @f4 0x141b4a3a0
namespace f4m_141b4a3a0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned __int64 u50;
	unsigned char u58;
};
extern void* DAT_142e0f600[];
void FUN_141b15980(Object* apThis);

Object* FUN_141b4a3a0(Object* apThis)
{
	FUN_141b15980(apThis);
	apThis->pVtable = DAT_142e0f600;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141b4a3a0

// @f4 0x141b4a410
namespace f4m_141b4a410 {
// One chained hash-table slot.
struct HashEntry
{
    void* key;        // 00
    void* value;      // 08
    HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    HashEntry* buckets;  // 20
};

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b4c110(HashEntry* entry, void** value);
void FUN_141b41e60(HashEntry* entry);
void FUN_141b0f450(void* global, void* flag);
void FUN_141b0f2e0(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void FUN_141b4a410(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                FUN_141b4c110(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_141b4a410

// @f4 0x141b4a770
namespace f4m_141b4a770 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseMemory(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

struct ArrayCookie
{
    size_t count;
};

void* FUN_141b4a770(void* elements, uint32_t flags)
{
    if (flags & 2)
    {
        ArrayCookie* cookie = static_cast<ArrayCookie*>(elements) - 1;
        if (flags & 1)
            ReleaseMemory(cookie);
        return cookie;
    }
    if (flags & 1)
        ReleaseMemory(elements);
    return elements;
}
}   // namespace f4m_141b4a770

// @f4 0x141b4a800
namespace f4m_141b4a800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141b4a800(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_141b4a800

// @f4 0x141b4a860
namespace f4m_141b4a860 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b159c0(void* object);

namespace BSSystemFileStreamer
{
	namespace Streamer
	{
// src: RTTI (BSSystemFileStreamer::Streamer::StreamerThread, vtable slot 0 is its scalar deleting destructor)
		class StreamerThread
		{
		public:
			virtual ~StreamerThread() { FUN_141b159c0(this); }

			void* FUN_141b4a860(unsigned int flags);
		};

		void* StreamerThread::FUN_141b4a860(unsigned int flags)
		{
			this->StreamerThread::~StreamerThread();
			if (flags & 1) {
				if (DAT_1438cce00 != 2)
					FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
				FUN_141b0f2e0(&DAT_1438cc980, this, false);
			}
			return this;
		}
	}
}
}   // namespace f4m_141b4a860

// @f4 0x141b4a8c0
namespace f4m_141b4a8c0 {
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

namespace BSSystemFileStreamer
{
namespace Streamer
{
class StreamerThread;
}
}

void FUN_141b159c0(BSSystemFileStreamer::Streamer::StreamerThread* thread);

namespace BSSystemFileStreamer
{
namespace Streamer
{
// Worker thread of the file streamer.  src: RTTI
class StreamerThread
{
public:
    virtual ~StreamerThread() { FUN_141b159c0(this); }
};

// Thread that performs the physical reads.  src: RTTI
class PhysicalReadThread : public StreamerThread
{
public:
    PhysicalReadThread* FUN_141b4a8c0(uint32_t flags);
};
}
}

using BSSystemFileStreamer::Streamer::PhysicalReadThread;
using BSSystemFileStreamer::Streamer::StreamerThread;

// Deleting destructor: tears down to the thread base and frees the object when asked to.
PhysicalReadThread* PhysicalReadThread::FUN_141b4a8c0(uint32_t flags)
{
    this->StreamerThread::~StreamerThread();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141b4a8c0

// @f4 0x141b4a920
namespace f4m_141b4a920 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSSystemFileStreamer {
    class Streamer;
}

void FUN_141b4a560(BSSystemFileStreamer::Streamer* object);  // BSSystemFileStreamer::Streamer's destructor

// src: RTTI (slot 0 of BSSystemFileStreamer::Streamer's vtable, .?AVStreamer@BSSystemFileStreamer@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSystemFileStreamer::Streamer* object, unsigned int flags)
{
    FUN_141b4a560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b4a920

// @f4 0x141b4a980
namespace f4m_141b4a980 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b159c0(void* object);

namespace BSSystemFileStreamer
{
	namespace Streamer
	{
// src: RTTI (BSSystemFileStreamer::Streamer::StreamerThread, vtable slot 0 is its scalar deleting destructor)
		class StreamerThread
		{
		public:
			virtual ~StreamerThread() { FUN_141b159c0(this); }

			void* FUN_141b4a980(unsigned int flags);
		};

		void* StreamerThread::FUN_141b4a980(unsigned int flags)
		{
			this->StreamerThread::~StreamerThread();
			if (flags & 1) {
				if (DAT_1438cce00 != 2)
					FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
				FUN_141b0f2e0(&DAT_1438cc980, this, false);
			}
			return this;
		}
	}
}
}   // namespace f4m_141b4a980

// @f4 0x141b4a9e0
namespace f4m_141b4a9e0 {
struct CacheEntryConcurrentState { volatile unsigned int state; };
extern void** FUN_141b4b640(void* cache, unsigned int key, unsigned __int64 tag);
// src: reasoned name; acquires a matching live cache entry and records hits or misses.
void* AcquireMatchingCacheEntry(void* cache, const unsigned int* key, unsigned __int64 token, void* context)
{
    unsigned __int64 tag = token >> 16;
    void* entry = *FUN_141b4b640(cache, *key, tag);
    void* result = 0;
    char* state = static_cast<char*>(cache);
    if (entry && entry != *reinterpret_cast<void**>(state + 0x210)) {
        char* node = static_cast<char*>(entry);
        long* lock = reinterpret_cast<long*>(node + 0x50);
        long expected = *lock & 0x7fffffff;
        if (_InterlockedCompareExchange(lock, expected + 1, expected) == expected) {
            if (*reinterpret_cast<unsigned int*>(node + 0x48) == *key &&
                *reinterpret_cast<unsigned __int64*>(node + 0x10) == tag &&
                reinterpret_cast<CacheEntryConcurrentState*>(node + 0x4c)->state == 0 &&
                *reinterpret_cast<void**>(node + 0x18) &&
                *reinterpret_cast<void**>(node + 0x38) == context) {
                _InterlockedIncrement(reinterpret_cast<long*>(node + 0x54));
                result = entry;
                _InterlockedIncrement64(reinterpret_cast<__int64*>(state + 0x1b8));
            } else {
                _InterlockedDecrement(lock);
            }
        }
    }
    _InterlockedExchangeAdd64(reinterpret_cast<__int64*>(state + 0x1c0), result == 0 ? 1 : 0);
    return result;
}
}   // namespace f4m_141b4a9e0

// @f4 0x141b4aab0
namespace f4m_141b4aab0 {
struct LockFreeQueue_141b4aab0 {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_141b4aab0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141b4aab0::FUN_141b4aab0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3fff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3fff] = item;
    long tail = writeTail;
    if (items[tail & 0x3fff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3fff]);
    }
}
}   // namespace f4m_141b4aab0

// @f4 0x141b4ab80
namespace f4m_141b4ab80 {
namespace BSSystemFileStreamer {
struct Entry;
}

namespace BSTLocklessQueue {

// Single-producer/single-consumer ring of pointers; the start and end indices sit on their own 128-byte lines.
template <class T, unsigned int SIZE>
class PtrSingleProdCons {
public:
    void Add(T* element);

    T* QueueA[SIZE];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
};

// src: PC_PDB_2019 0x141b4ab80
template <>
void PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192>::Add(BSSystemFileStreamer::Entry* element)
{
    unsigned int uiSpinCount = 0;
    while (((uiQueueEnd + 1) % 8192) == (uiQueueStart % 8192)) {
        if (uiSpinCount < 10000) {
            ++uiSpinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    QueueA[uiQueueEnd] = element;
    _mm_mfence();
    uiQueueEnd = (uiQueueEnd + 1) % 8192;
}

} // namespace BSTLocklessQueue
}   // namespace f4m_141b4ab80

// @f4 0x141b4ac20
namespace f4m_141b4ac20 {
// src: PC_PDB_2019 0x141b4ac20
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
class PhysicalRequest;
class PtrSingleProdCons8 {
public:
    PhysicalRequest* QueueA[8];
    char pad0[0x40];
    volatile unsigned int uiQueueStart;
    char pad1[0x7c];
    volatile unsigned int uiQueueEnd;
};
void FUN_141b4ac20(PtrSingleProdCons8* q, PhysicalRequest* element) {
    unsigned int spins = 0;
    while (((q->uiQueueEnd + 1) & 7) == (q->uiQueueStart & 7)) {
        if (spins < 10000) { ++spins; Sleep(0); }
        else Sleep(1);
    }
    q->QueueA[q->uiQueueEnd] = element;
    _mm_mfence();
    q->uiQueueEnd = (q->uiQueueEnd + 1) & 7;
}
}   // namespace f4m_141b4ac20

// @f4 0x141b4ad10
namespace f4m_141b4ad10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b4ad10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141b4ad10

// @f4 0x141b4add0
namespace f4m_141b4add0 {
// FUN_141b4add0: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141b4add0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141b4add0 {
    void FUN_141b4add0();

    uint64_t       table[0x4000];  // 0
    Bucket_141b4add0 buckets[4];    // 20000
};

void Object_141b4add0::FUN_141b4add0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141b4add0

// @f4 0x141b4ae10
namespace f4m_141b4ae10 {
// src: REASONED clears the ring storage and resets its indices.
void ClearRingStorage10000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x10000);
    fields[16384] = 0;
    fields[16416] = 0;
}
}   // namespace f4m_141b4ae10

// @f4 0x141b4ae90
namespace f4m_141b4ae90 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void FUN_141b4ae90(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace f4m_141b4ae90

// @f4 0x141b4af20
namespace f4m_141b4af20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b4af20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b4af20
