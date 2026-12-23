// src/f4staging/f4blk_140360000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <Windows.h>
#include <string.h>

// @f4 0x140367060
namespace f4m_140367060 {
struct _140367060_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140367060_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4358[];
_140367060_Key** FUN_140370560(void* self, const _140367060_Key* key, void* sentinel);
uint32_t FUN_14036f210(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140367060(void* self, const _140367060_Key* key) {
    _140367060_Key** p = FUN_140370560(self, key, DAT_1436d4358);
    if (p && *p && *p != (_140367060_Key*)DAT_1436d4358) {
        if (*key == **p) {
            return FUN_14036f210(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140367060

// @f4 0x1403670e0
namespace f4m_1403670e0 {
struct _1403670e0_VolInt {
    volatile long v;
    _1403670e0_VolInt() {}
    explicit _1403670e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1403670e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1403670e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_140367240(_1403670e0_Lock* self, void* arg);
}


struct _1403670e0_Lock {
    _1403670e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1403670e0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1403670e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1403670e0(void* arg);
};


void _1403670e0_Lock::WithReadLock_1403670e0(void* arg) {
    LockRead();
    FUN_140367240(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1403670e0

// @f4 0x140367190
namespace f4m_140367190 {
struct _140367190_VolInt {
    volatile long v;
    _140367190_VolInt() {}
    explicit _140367190_VolInt(long x) : v(x) {}
};

static __forceinline long _140367190_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140367190_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1403672c0(_140367190_Lock* self, void* arg);
}


struct _140367190_Lock {
    _140367190_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140367190_Cas(&lock.v, cur + 1, cur);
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
            prev = _140367190_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140367190(void* arg);
};


void _140367190_Lock::WithReadLock_140367190(void* arg) {
    LockRead();
    FUN_1403672c0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140367190

// @f4 0x140367240
namespace f4m_140367240 {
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

extern Entry DAT_1436d4358;

Entry** FUN_140370560(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_140367240(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_140370560(a_map, a_key, &DAT_1436d4358);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4358 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_140367240

// @f4 0x1403672c0
namespace f4m_1403672c0 {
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

extern Entry DAT_1436d4354;

Entry** FUN_140370620(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1403672c0(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_140370620(a_map, a_key, &DAT_1436d4354);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4354 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1403672c0

// @f4 0x140367340
namespace f4m_140367340 {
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

void FUN_140367340(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_140367340

// @f4 0x1403673d0
namespace f4m_1403673d0 {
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

void FUN_1403673d0(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_1403673d0

// @f4 0x140367460
namespace f4m_140367460 {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

struct CritSecGuard_140367460
{
    CRITICAL_SECTION_X* cs;
    CritSecGuard_140367460(CRITICAL_SECTION_X* c) : cs(c) { EnterCriticalSection(cs); }
    ~CritSecGuard_140367460() { if (cs) LeaveCriticalSection(cs); }
};

namespace BGSCombinedCellGeometryDB {
class Unpacker
{
public:
    void AcquireUpdate();

    unsigned char pad0[0x60580];
    void* hSemaphore;
    unsigned char pad1[0x60590 - 0x60588];
    void* hWaitEvent;
    void* hResetEvent;
    CRITICAL_SECTION_X lock;
    void* pad2;
    volatile long count;
    volatile bool flag;  // cross-thread "update pending" flag, cleared by the worker in ReleaseUpdate (0x14036e840)
};

// src: PC_PDB_2019 0x140367460
void Unpacker::AcquireUpdate()
{
    {
        CritSecGuard_140367460 guard(&lock);
        if (!flag)
        {
            ResetEvent(hResetEvent);
            flag = true;
            ReleaseSemaphore(hSemaphore, 1, 0);
        }
    }
    _InterlockedIncrement(&count);
    WaitForSingleObjectEx(hWaitEvent, 0xFFFFFFFF, 0);
}
}
}   // namespace f4m_140367460

// @f4 0x1403674f0
namespace f4m_1403674f0 {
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

void FUN_1403674f0(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1403674f0

// @f4 0x140367570
namespace f4m_140367570 {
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

void FUN_140367570(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140367570

// @f4 0x1403676f0
namespace f4m_1403676f0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown1403676f0Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown1403676f0Functor {
    const void* const* vtable;
    Unknown1403676f0Allocator* allocator;
};

struct Unknown1403676f0Field {
    void* unk00;
};

void FUN_141b41e40(Unknown1403676f0Field* field, Unknown1403676f0Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown1403676f0Item {
    Unknown1403676f0Item(Unknown1403676f0Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        FUN_141b41e40(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown1403676f0Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown1403676f0 {
public:
    Unknown1403676f0Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown1403676f0Item*>(items);
    }

    uint32_t FUN_1403676f0(Unknown1403676f0Item& item);

    Unknown1403676f0Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown1403676f0::FUN_1403676f0(Unknown1403676f0Item& item)
{
    Unknown1403676f0Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown1403676f0Item(static_cast<Unknown1403676f0Item&&>(item));
    return index;
}
}   // namespace f4m_1403676f0

// @f4 0x1403677a0
namespace f4m_1403677a0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_14036fdb0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1403677a0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_14036fdb0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403677a0

// @f4 0x1403677d0
namespace f4m_1403677d0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_14036fe40(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1403677d0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_14036fe40(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403677d0

// @f4 0x140367800
namespace f4m_140367800 {
struct LockFreeQueue_140367800 {
    void* items[0x800];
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

    void FUN_140367800(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140367800::FUN_140367800(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = item;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace f4m_140367800

// @f4 0x1403678d0
namespace f4m_1403678d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueEntry;

struct QueueCursor
{
    __declspec(align(128)) volatile long position;
};

struct WorkQueue
{
    enum { capacity = 0x4000, indexMask = capacity - 1 };

    QueueEntry* entries[capacity];
    QueueCursor reservedRead;
    QueueCursor committedRead;
    QueueCursor committedWrite;
    QueueCursor reservedWrite;
};

void FUN_1403678d0(WorkQueue* queue, QueueEntry* entry)
{
    long write = queue->reservedWrite.position;
    for (;;)
    {
        const long nextWrite = static_cast<long>(static_cast<uint32_t>(write) + 1);
        if (((queue->committedRead.position ^ nextWrite) & WorkQueue::indexMask) == 0)
            Sleep(0);
        else if (_InterlockedCompareExchange(&queue->reservedWrite.position, nextWrite, write) == write)
            break;
        write = queue->reservedWrite.position;
    }

    queue->entries[write & WorkQueue::indexMask] = entry;
    long committed = queue->committedWrite.position;
    while (queue->entries[committed & WorkQueue::indexMask] &&
           queue->committedWrite.position != queue->reservedWrite.position &&
           _InterlockedCompareExchange(&queue->committedWrite.position,
               static_cast<long>(static_cast<uint32_t>(committed) + 1), committed) == committed)
    {
        committed = queue->committedWrite.position;
    }
}
}   // namespace f4m_1403678d0

// @f4 0x1403679a0
namespace f4m_1403679a0 {
struct LockFreeQueue_1403679a0 {
    void* items[0x4];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    uint64_t gap0_08;
    uint64_t gap0_09;
    uint64_t gap0_10;
    uint64_t gap0_11;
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

    void FUN_1403679a0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1403679a0::FUN_1403679a0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3] = item;
    long tail = writeTail;
    if (items[tail & 0x3]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3]);
    }
}
}   // namespace f4m_1403679a0

// @f4 0x140367a70
namespace f4m_140367a70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IOManager {
public:
	void ForceSignal();
};

extern IOManager* DAT_145fff088;

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else {
			Sleep(1);
		}
	}
	unsigned int uiCount;
};

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey {
public:
	unsigned __int64 HighBits;
	unsigned __int64 LowBits;
};

class LoadTask {
public:
	virtual void DeleteThis(unsigned int auiFlags);
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	volatile long lRefCount;
};

class PreloadTask {
public:
	struct PreloadRequest {
		CDXInfoKey Key;
		LoadTask* pTask;
	};

	class RequestQueue {
	public:
		virtual void Unk00();
		virtual void Unk08();
		virtual bool TryPush(PreloadRequest* apRequest);
	};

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
	RequestQueue Queue;

	void AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask);
};

// src: PC_PDB_2019 0x140367a70
void PreloadTask::AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask)
{
	LoadTask* pPending = apLoadTask;
	SpinWait kWait;

	for (;;) {
		PreloadRequest kRequest;
		kRequest.pTask = pPending;
		kRequest.Key = aCellKey;

		if (pPending)
			_InterlockedIncrement(&pPending->lRefCount);

		bool bFailed = !Queue.TryPush(&kRequest);

		LoadTask* pReleased = kRequest.pTask;
		if (pReleased) {
			long lRemaining = _InterlockedDecrement(&pReleased->lRefCount);
			if (lRemaining == 0)
				pReleased->DeleteThis(1);
		}

		DAT_145fff088->ForceSignal();

		if (!bFailed)
			return;

		kWait.Wait();
	}
}

}
}   // namespace f4m_140367a70

// @f4 0x140367b30
namespace f4m_140367b30 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* a_handle, unsigned long a_milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* a_semaphore, long a_releaseCount, long* a_previousCount);

// FUN_140367b30: blocking push. Waits on the free-slot semaphore until the queue accepts
// a_item, then signals the item semaphore once.

struct PreloadRequest
{
    void* unk00;
};

class RequestQueue
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual bool TryPush(const PreloadRequest& a_item);
};

struct RequestQueueOwner
{
    void FUN_140367b30(const PreloadRequest& a_item);

    unsigned char pad00000[0x80];
    RequestQueue queue;
    unsigned char pad00088[0x604f8];
    void* itemSemaphore;
    void* freeSemaphore;
};

void RequestQueueOwner::FUN_140367b30(const PreloadRequest& a_item)
{
    do {
        WaitForSingleObject(freeSemaphore, 0xffffffff);
    } while (!queue.TryPush(a_item));
    ReleaseSemaphore(itemSemaphore, 1, 0);
}
}   // namespace f4m_140367b30

// @f4 0x140367c20
namespace f4m_140367c20 {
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
    uint32_t FUN_140367c20();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140367c20()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_140367c20

// @f4 0x140367c60
namespace f4m_140367c60 {
// Copies the indexed 8-byte slot of the source table and the entry after it into the destination pair.
void FUN_140367c60(void* dest, void* src, uint32_t index)
{
    memcpy_s(dest, 8, (char*)src + (uint64_t)index * 8, 8);
    uint64_t value = *(uint64_t*)((char*)src + 0x30 + (uint64_t)(index + 1) * 8);
    *(uint64_t*)((char*)dest + 8) = value;
}
}   // namespace f4m_140367c60

// @f4 0x140367ce0
namespace f4m_140367ce0 {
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

// BSTScatterTableEntry<uint, NiPointer<NiNode>>: one slot of the hash table.
struct UintNiPointerNiNodeEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<NiNode>>>
struct UintNiPointerNiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140367ce0(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerNiNodeEntryAllocator::FUN_140367ce0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintNiPointerNiNodeEntry), 0, false);
}
}   // namespace f4m_140367ce0

// @f4 0x140367d30
namespace f4m_140367d30 {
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

// BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>: one slot of the hash table.
struct BSGeometryNiPointerBSFadeNodeEntry {
    void* key;
    void* value;
    BSGeometryNiPointerBSFadeNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>>
struct BSGeometryNiPointerBSFadeNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140367d30(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSGeometryNiPointerBSFadeNodeEntryAllocator::FUN_140367d30(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSGeometryNiPointerBSFadeNodeEntry), 0, false);
}
}   // namespace f4m_140367d30

// @f4 0x140367d80
namespace f4m_140367d80 {
struct LeafEntry {
    unsigned __int64 first;
    unsigned __int64 second;
    LeafEntry(const LeafEntry& other) : first(other.first), second(other.second) {}
};

struct TreeLeaf {
    enum { capacity = 254 };
    LeafEntry entries[capacity];
    unsigned char pageMetadata[28];
    unsigned countAndType;

    unsigned count() const { return countAndType & 0x7fffffff; }
    void setCount(unsigned size) { countAndType = 0x80000000u | size; }

    void copy(unsigned dest, const TreeLeaf& source, unsigned first, unsigned count) {
        if (count != 0) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memcpy_s(entries + dest, bytes, source.entries + first, bytes);
        }
    }

    void openSlot(unsigned index, unsigned count) {
        if (count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + index + 1, bytes, entries + index, bytes);
        }
    }

    void move(unsigned dest, unsigned first, unsigned count) {
        if (first != dest && count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + dest, bytes, entries + first, bytes);
        }
    }
};

struct LeafSplit {
    unsigned middle;
    unsigned transfer;
};

struct InteriorPage {
    LeafEntry keys[170];
};

enum RebalancedSide { Neither, MovedLeft, MovedRight };

bool FUN_140367d80(TreeLeaf* left, TreeLeaf* right, TreeLeaf* leaf, const LeafEntry& entry,
                   unsigned index, InteriorPage* parent, unsigned child, RebalancedSide& changed)
{
    const unsigned capacity = TreeLeaf::capacity;
    enum { leftSibling, rightSibling };
    unsigned sizes[2];
    const unsigned leftSize = left ? left->count() : capacity;
    sizes[leftSibling] = leftSize;
    sizes[rightSibling] = right ? right->count() : capacity;

    bool success;
    if (sizes[rightSibling] < capacity) {
        LeafSplit split;
        split.middle = (sizes[rightSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        right->move(split.transfer, 0, sizes[rightSibling]);
        if (index <= split.middle) {
            right->copy(0, *leaf, split.middle, split.transfer);
            leaf->openSlot(index, split.middle - index);
            new (leaf->entries + index) LeafEntry(entry);
        } else {
            unsigned suffixStart = index - split.middle;
            unsigned rightIndex = suffixStart - 1;
            right->copy(0, *leaf, split.middle + 1, rightIndex);
            new (right->entries + rightIndex) LeafEntry(entry);
            right->copy(suffixStart, *leaf, index, capacity - index);
        }
        unsigned siblingSize = sizes[rightSibling] + split.transfer;
        leaf->setCount(split.middle + 1);
        right->setCount(siblingSize);
        parent->keys[child] = leaf->entries[split.middle];
        changed = MovedRight;
        success = true;
    } else if (sizes[leftSibling] < sizes[rightSibling]) {
        LeafSplit split;
        split.middle = (sizes[leftSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        if (split.transfer <= index) {
            left->copy(sizes[leftSibling], *leaf, 0, split.transfer);
            unsigned dest = index - split.transfer;
            leaf->move(0, split.transfer, dest);
            new (leaf->entries + index - split.transfer) LeafEntry(entry);
            leaf->move(dest + 1, index, capacity - index);
        } else {
            left->copy(sizes[leftSibling], *leaf, 0, index);
            unsigned remaining = split.transfer - index;
            unsigned dest = sizes[leftSibling] + index;
            new (left->entries + dest) LeafEntry(entry);
            --remaining;
            left->copy(dest + 1, *leaf, index, remaining);
            leaf->move(0, remaining + index, split.middle + 1);
        }
        unsigned siblingSize = sizes[leftSibling] + split.transfer;
        leaf->setCount(split.middle + 1);
        left->setCount(siblingSize);
        parent->keys[child - 1] = left->entries[siblingSize - 1];
        changed = MovedLeft;
        success = true;
    } else {
        success = false;
        changed = Neither;
    }
    return success;
}
}   // namespace f4m_140367d80
