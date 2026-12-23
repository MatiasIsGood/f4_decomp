// src/f4staging/f4blk_141b10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141b10040
namespace f4m_141b10040 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141b10040(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141b10040

// @f4 0x141b101f0
namespace f4m_141b101f0 {
void FUN_141b101f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b101f0

// @f4 0x141b10260
namespace f4m_141b10260 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141b101f0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b10260(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b101f0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b10260

// @f4 0x141b10450
namespace f4m_141b10450 {
extern void* DAT_142e0a930[];

void FUN_141b10450(void** apObject)
{
	*apObject = DAT_142e0a930;
}
}   // namespace f4m_141b10450

// @f4 0x141b10470
namespace f4m_141b10470 {
extern "C" const unsigned int DAT_142e0a930[256];

// src: PC_PDB_2019 0x141b10470
namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int len = 0;
    unsigned int crc = aInitialValue;

    if (apString)
    {
        int c;
        switch (eForceCase)
        {
        case FORCE_CASE_LOWER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = tolower(c);
                ++len;
                crc = DAT_142e0a930[(ch ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        case FORCE_CASE_UPPER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = toupper(c);
                ++len;
                crc = DAT_142e0a930[(ch ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        default:
            while ((c = *apString) != 0)
            {
                ++apString;
                ++len;
                crc = DAT_142e0a930[(c ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        }
    }

    aiCRC = crc;
    return len;
}
}
}   // namespace f4m_141b10470

// @f4 0x141b10580
namespace f4m_141b10580 {
extern "C" unsigned int DAT_142e0a930[256];   // uiCRCTable

namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0,
    kForceCaseLower = 1,
    kForceCaseUpper = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue);

// src: PC_PDB_2019 0x141b10580
unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int uiCRC = aInitialValue;
    unsigned int uiCount = 0;
    switch (eForceCase) {
    case kForceCaseLower:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = tolower(c);
            ++uiCount;
            uiCRC = DAT_142e0a930[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    case kForceCaseUpper:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = toupper(c);
            ++uiCount;
            uiCRC = DAT_142e0a930[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    default:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            ++uiCount;
            uiCRC = DAT_142e0a930[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    }
    aiCRC = uiCRC;
    return uiCount;
}
}  // namespace BSCRC32
}   // namespace f4m_141b10580

// @f4 0x141b106b0
namespace f4m_141b106b0 {
extern unsigned int DAT_142e0a930[];
namespace BSCRC32 {
    unsigned int GenerateCRC(unsigned int&,const char*,uint64_t,const char*,unsigned int);
}
// src: PC_PDB_2019 0x141b106b0
unsigned int BSCRC32::GenerateCRC(unsigned int& crc,const char* text,uint64_t length,const char* remapping,unsigned int seed) {
    unsigned int count=0;
    unsigned int currentCRC=seed;
    if(length) {
        do {
            unsigned int mapped=remapping[*text];
            --length;
            ++text;
            if(mapped==0) break;
            unsigned int shifted=currentCRC>>8;
            size_t tableIndex=mapped;
            tableIndex^=currentCRC;
            ++count;
            currentCRC=DAT_142e0a930[tableIndex & 0xff]^shifted;
        } while(length);
    }
    crc=currentCRC;
    return count;
}
}   // namespace f4m_141b106b0

// @f4 0x141b10740
namespace f4m_141b10740 {
extern const unsigned int DAT_142e0a930[256];   // uiCRCTable

// src: PC_PDB_2019
class BSCRC32 {
public:
    static void GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue);
};

// src: PC_PDB_2019 0x141b10740
void BSCRC32::GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue)
{
    const char* data = static_cast<const char*>(apData);
    unsigned int crc = aInitialValue;
    while (aiByteCount--) {
        char byte = *data++;
        crc = DAT_142e0a930[(crc ^ byte) & 0xff] ^ (crc >> 8);
    }
    aiCRC = crc;
}
}   // namespace f4m_141b10740

// @f4 0x141b107a0
namespace f4m_141b107a0 {
// src: PC_PDB_2019 0x141b107a0

extern "C" extern const uint32_t DAT_142e0a930[];

void FUN_141b107a0(uint32_t& out, uint32_t val, uint32_t seed) {
    uint32_t c = seed;
    for (int i = 0; i < 4; ++i) {
        c = DAT_142e0a930[(c ^ val) & 0xff] ^ (c >> 8);
        val >>= 8;
    }
    out = c;
}
}   // namespace f4m_141b107a0

// @f4 0x141b10830
namespace f4m_141b10830 {
namespace BSCRC32 {
extern const uint32_t DAT_142e0a930[256];   // uiCRCTable
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PC_PDB_2019 0x141b10830
// CRC-32 of the eight bytes of a 64-bit value, continuing from aInitialValue.
void BSCRC32::GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue)
{
    uint64_t crc = aInitialValue;
    for (int i = 0; i < 7; ++i) {
        crc = DAT_142e0a930[(crc ^ auiData) & 0xff] ^ (crc >> 8);
        auiData >>= 8;
    }
    uint32_t index = static_cast<uint32_t>((crc ^ auiData) & 0xff);
    aiCRC = DAT_142e0a930[index] ^ static_cast<uint32_t>(crc >> 8);
}
}   // namespace f4m_141b10830

// @f4 0x141b10910
namespace f4m_141b10910 {
// The game's reader/writer lock: the writing thread's id and the lock count, both read and written across threads.
class BSReadWriteLock
{
public:
	BSReadWriteLock* FUN_141b10910();

	volatile long writerThread;  // 00
	volatile long lockCount;     // 04
};

// Sets the lock up free (no writer, count 0) and returns it; it sits with the lock's other functions
// (TryLockWrite at 0x141b10ba0, UnlockWrite at 0x141b10c00) and does what its constructor does.
BSReadWriteLock* BSReadWriteLock::FUN_141b10910()
{
	writerThread = 0;
	lockCount = 0;
	return this;
}
}   // namespace f4m_141b10910

// @f4 0x141b10930
namespace f4m_141b10930 {
// src: PC_PDB_2019 0x141b10930

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct SpinCount_141b10930 { unsigned int count; };

class BSReadWriteLock
{
public:
    void LockForRead();

    unsigned int uiWriterThread;
    volatile long uiLock;
};

void BSReadWriteLock::LockForRead()
{
    if (uiWriterThread == GetCurrentThreadId())
    {
        _InterlockedIncrement(&uiLock);
        return;
    }
    long expected = static_cast<long>(uiLock & 0xfffffff);
    SpinCount_141b10930 spins = { 0 };
    for (;;)
    {
        long old = _InterlockedCompareExchange(&uiLock, expected + 1, expected);
        if (old == expected)
            break;
        if (old < 0)
        {
            if (spins.count < 10000)
            {
                ++spins.count;
                Sleep(0);
            }
            else
                Sleep(1);
            old = uiLock;
        }
        expected = old & 0xfffffff;
    }
}
}   // namespace f4m_141b10930

// @f4 0x141b109b0
namespace f4m_141b109b0 {
// src: PC_PDB_2019 0x141b109b0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Experiment v4: the spin counter lives in a one-field local struct.
// Q5: BSReadWriteLock not in shared headers.
// Pack PDB names uiLock as volatile unsigned int; field typed volatile long so
// Interlocked* takes it without a cast (Q1 refused the cast in v1). Same 4-byte slot.
class BSReadWriteLock {
public:
	unsigned int uiWriterThread;
	volatile long uiLock;

	void LockForWrite();
};

void BSReadWriteLock::LockForWrite()
{
	unsigned int threadId = GetCurrentThreadId();
	if (uiWriterThread == threadId) {
		_InterlockedIncrement(&uiLock);
		return;
	}

	struct SpinCount { unsigned int value; } spins;
	spins.value = 0;
	while (_InterlockedCompareExchange(&uiLock, static_cast<long>(0x80000001), 0) != 0) {
		if (spins.value < 10000) {
			++spins.value;
			Sleep(0);
		} else {
			Sleep(1);
		}
	}

	uiWriterThread = threadId;
	_mm_mfence();
}
}   // namespace f4m_141b109b0

// @f4 0x141b10a40
namespace f4m_141b10a40 {
extern "C" unsigned long (*DAT_142c175c0)();
extern "C" void (*DAT_142c175b8)(unsigned long);

struct BSReadWriteLock {
    void LockForReadAndWrite();
    unsigned int owningThread;
    long lockCount;
};

// src: PC_PDB_2019 0x141b10a40
void BSReadWriteLock::LockForReadAndWrite()
{
    if (owningThread == DAT_142c175c0()) {
        _InterlockedIncrement(&lockCount);
    } else {
        unsigned int uiSpins = 0;
        long lPrevious = _InterlockedCompareExchange(&lockCount, 1, 0);
        while (lPrevious != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                DAT_142c175b8(0);
            } else {
                DAT_142c175b8(1);
            }
            lPrevious = _InterlockedCompareExchange(&lockCount, 1, 0);
        }
    }
}
}   // namespace f4m_141b10a40

// @f4 0x141b10ab0
namespace f4m_141b10ab0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
struct BSReadWriteLock {
    enum {
        kFastSpinThreshold = 10000,
        kLockWrite = 0x80000000
    };

    unsigned int uiWriterThread;     // 00
    volatile unsigned int uiLock;    // 04
};

// src: PDB 1.10.155
// BSReadWriteLock::StartWriteLock
void FUN_141b10ab0(BSReadWriteLock* lock)
{
    unsigned long currentThreadId = GetCurrentThreadId();

    if (lock->uiWriterThread != currentThreadId) {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange((long*)&lock->uiLock, BSReadWriteLock::kLockWrite | 1, 1) != 1) {
            unsigned long sleepMs;
            if (spinCount < BSReadWriteLock::kFastSpinThreshold) {
                ++spinCount;
                sleepMs = 0;
            } else {
                sleepMs = 1;
            }
            Sleep(sleepMs);
        }
        lock->uiWriterThread = (unsigned int)currentThreadId;
        _mm_mfence();
    }
}
}   // namespace f4m_141b10ab0

// @f4 0x141b10b30
namespace f4m_141b10b30 {
bool FUN_141b10b30(BSSpinLock* lock)
{
    if (lock->owningThread == GetCurrentThreadId())
    {
        _InterlockedIncrement((long*)&lock->lockCount);
        return true;
    }

    uint32_t expected = lock->lockCount & 0xfffffff;
    uint32_t observed = (uint32_t)_InterlockedCompareExchange((long*)&lock->lockCount, expected + 1, expected);

    while ((int32_t)observed >= 0 && observed != expected)
    {
        expected = observed & 0xfffffff;
        observed = (uint32_t)_InterlockedCompareExchange((long*)&lock->lockCount, expected + 1, expected);
    }

    return (uint8_t)((observed >> 31) == 0);
}
}   // namespace f4m_141b10b30

// @f4 0x141b10ba0
namespace f4m_141b10ba0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A reader/writer lock: the writing thread at 0, the lock count at 4 (bit 31: held for writing).  src: modding community (F4SE BSReadWriteLock)
class BSReadWriteLock {
public:
    bool TryLockWrite();

    uint32_t threadID;
    volatile long lockValue;
};

// Takes the lock for writing if it is free (or already this thread's), without waiting.  src: modding community (CommonLibF4 + Address Library, try_lock_write)
bool BSReadWriteLock::TryLockWrite()
{
    uint32_t thread = GetCurrentThreadId();
    if (threadID == thread) {
        _InterlockedIncrement(&lockValue);
        return true;
    }
    bool locked = _InterlockedCompareExchange(&lockValue, static_cast<long>(0x80000001), 0) == 0;
    if (locked) {
        threadID = thread;
        _mm_mfence();
    }
    return locked;
}
}   // namespace f4m_141b10ba0

// @f4 0x141b10bf0
namespace f4m_141b10bf0 {
// Object with a reference count at offset 4.
struct FUN_141b10bf0_Object {
    uint32_t unk00;
    long refCount;
};

// Atomically decrement the object's reference count.
void FUN_141b10bf0(FUN_141b10bf0_Object* obj)
{
    _InterlockedDecrement(&obj->refCount);
}
}   // namespace f4m_141b10bf0

// @f4 0x141b10c00
namespace f4m_141b10c00 {
// A reader/writer lock: the writing thread at 0, the lock count at 4 (bit 31: held for writing).  src: modding community (F4SE BSReadWriteLock)
class BSReadWriteLock {
public:
    void UnlockWrite();

    volatile uint32_t threadID;
    volatile long lockValue;
};

// Releases one write hold: the last one clears the owner and the count, others just count down.  src: modding community (F4SE 0.6.23)
void BSReadWriteLock::UnlockWrite()
{
    if (lockValue - 1 == 0x80000000) {
        threadID = 0;
        _mm_mfence();
        _InterlockedExchange(&lockValue, 0);
    } else {
        _InterlockedDecrement(&lockValue);
    }
}
}   // namespace f4m_141b10c00

// @f4 0x141b10c30
namespace f4m_141b10c30 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned; a lock whose first 32 bits are the owning thread id
struct Lock_141b10c30 {
    unsigned long owningThread;  // 00
};

// src: Windows import (GetCurrentThreadId); true when the calling thread owns the lock. Name unknown.
bool FUN_141b10c30(const Lock_141b10c30* lock)
{
    return GetCurrentThreadId() == lock->owningThread;
}
}   // namespace f4m_141b10c30

// @f4 0x141b10c50
namespace f4m_141b10c50 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
};

struct Object
{
	Arg1* p0;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
void FUN_141b109b0(Arg1*);
void FUN_141b10a40(Arg1*);

Object* FUN_141b10c50(Object* apThis, Arg1* apArg1)
{
	apThis->p0 = apArg1;
	unsigned int r0 = (unsigned int)GetCurrentThreadId();
	Arg1* v0 = apThis->p0;
	if ((unsigned int)r0 == apArg1->u0)
	{
	FUN_141b109b0(v0);
	return apThis;
	}
	FUN_141b10a40(v0);
	return apThis;
}
}   // namespace f4m_141b10c50

// @f4 0x141b10ca0
namespace f4m_141b10ca0 {
// Holds a spin lock for its lifetime.  src: modding community (BSAutoLock)
struct SpinLockGuard {
    BSSpinLock* lock;
};

// Releases the guard's lock: the owning thread clears ownership on its last release, other releases just count down.
void FUN_141b10ca0(SpinLockGuard* guard) {
    BSSpinLock* lock = guard->lock;
    if (GetCurrentThreadId() == lock->owningThread) {
        lock = guard->lock;
        if (lock->lockCount - 1 == 0x80000000) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedExchange((long*)&lock->lockCount, 0);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    } else {
        _InterlockedDecrement((long*)&guard->lock->lockCount);
    }
}
}   // namespace f4m_141b10ca0

// @f4 0x141b10d00
namespace f4m_141b10d00 {
struct Integer {
    int value;
};

Integer* FUN_141b10d00(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_141b10d00

// @f4 0x141b10d10
namespace f4m_141b10d10 {
void FUN_141b10d10(uint64_t arg1, uint64_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    static_cast<uint32_t>(memmove_s(reinterpret_cast<void*>((static_cast<uint64_t>((arg6 * arg3)) + arg2)), static_cast<size_t>((arg5 * arg6)), reinterpret_cast<const void*>((static_cast<uint64_t>((arg4 * arg6)) + arg2)), static_cast<size_t>((arg5 * arg6))));
    return;
}
}   // namespace f4m_141b10d10

// @f4 0x141b10d50
namespace f4m_141b10d50 {
class Arg1;

class Arg1
{

public:
	virtual unsigned char V0(unsigned int, unsigned int);
};



unsigned char FUN_141b10d50(void*, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	if ((unsigned int)auiArg2)
	{
	return apArg1->V0((unsigned int)auiArg2, (unsigned int)auiArg3);

	}
	return 1;
}
}   // namespace f4m_141b10d50

// @f4 0x141b10d80
namespace f4m_141b10d80 {
class DispatchInterface141b10d80_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
};
class DispatchInterface141b10d80_38 {
public:

    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint32_t FUN_141b10d80(uint64_t arg1, uint64_t arg2, uint32_t arg3, uint32_t arg4)
{
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(value91 >= arg3)) {
        *reinterpret_cast<uint32_t*>(arg1) = static_cast<uint32_t>(static_cast<uint64_t>(value91) + 0x1);
        return value91;
    } else {
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(arg3 != 0)) {
            const uint64_t callResult561 = reinterpret_cast<DispatchInterface141b10d80_38*>(arg2)->Invoke(1, arg4);
            if (!(static_cast<uint8_t>(callResult561) == 0)) {
                *reinterpret_cast<uint32_t*>(arg1) = 1;
                return 0;
            } else {
                return (static_cast<uint32_t>(callResult561) | 0xffffffffu);
            }
        } else {
            const uint64_t callResult961 = reinterpret_cast<DispatchInterface141b10d80_60*>(arg2)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(value91) + 0x1), value91, 0, 0, arg4);
            if (!(static_cast<uint8_t>(callResult961) == 0)) {
                *reinterpret_cast<uint32_t*>(arg1) = (*reinterpret_cast<const uint32_t*>(arg1) + 1);
                const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(arg1);
                return (value1051 - 1);
            } else {
                return (static_cast<uint32_t>(callResult961) | 0xffffffffu);
            }
        }
    }
}
}   // namespace f4m_141b10d80

// @f4 0x141b10f40
namespace f4m_141b10f40 {
bool FUN_141b10f40(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize, uint32_t auiNewAllocSize, uint32_t auiElemSize)
{
    bool bResult = true;
    uint32_t uiSize = apArray->size;
    if (auiNewAllocSize < uiSize)
    {
        auiNewAllocSize = uiSize;
    }

    if (auiNewAllocSize != auiAllocSize)
    {
        if (auiNewAllocSize == 0)
        {
            arFunctor.Deallocate();
        }
        else if (auiNewAllocSize > auiAllocSize)
        {
            if (auiAllocSize == 0)
            {
                bResult = arFunctor.Allocate(auiNewAllocSize, auiElemSize);
            }
            else
            {
                bResult = arFunctor.Reallocate(auiNewAllocSize, uiSize, 0, 0, auiElemSize);
            }
        }
    }

    return bResult;
}
}   // namespace f4m_141b10f40

// @f4 0x141b10fc0
namespace f4m_141b10fc0 {
// Does nothing (an empty override or callback).
void FUN_141b10fc0()
{
}
}   // namespace f4m_141b10fc0

// @f4 0x141b10fd0
namespace f4m_141b10fd0 {
void** FUN_141b10fd0(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_141b10fd0

// @f4 0x141b10ff0
namespace f4m_141b10ff0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t count, uint32_t itemSize, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b10ff0 {
    void* data;
    uint32_t capacity;
};

extern "C" bool FUN_141b10ff0(Cls_141b10ff0* self, uint32_t count, uint32_t itemSize)
{
    uint32_t cap = 4;
    if (count > cap) {
        cap = count;
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* ptr = FUN_141b0efd0(&DAT_1438cc980, cap * itemSize, 0, false);
    self->data = ptr;
    if (ptr != nullptr) {
        self->capacity = cap;
    }
    return ptr != nullptr;
}
}   // namespace f4m_141b10ff0
