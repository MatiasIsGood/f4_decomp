// src/f4staging/f4blk_141c90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141c90020
namespace f4m_141c90020 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* FUN_141c90020();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141c90020()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace f4m_141c90020

// @f4 0x141c90060
namespace f4m_141c90060 {
// addr: 0x141c90060
// src: RTTI

void* FUN_141b7db90(uint32_t size);

struct Atomic32_141c90060
{
    volatile uint32_t v;
    Atomic32_141c90060& operator=(const Atomic32_141c90060& o) { v = o.v; return *this; }
};

struct REntryCache_141c90060
{
    REntryCache_141c90060* FUN_141c90060();

    Atomic32_141c90060 lock;        // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t unk20;                 // 0x20
};

REntryCache_141c90060* REntryCache_141c90060::FUN_141c90060()
{
    Atomic32_141c90060 zeroLock;
    zeroLock.v = 0;
    lock = zeroLock;
    void* mem = FUN_141b7db90(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    unk20 = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace f4m_141c90060

// @f4 0x141c90210
namespace f4m_141c90210 {
extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_141b6d1a0(void* object);
extern "C" void FUN_141b7dbe0(void* object);
extern "C" void FUN_141c8f7d0(void* buckets, void** key);
extern "C" void FUN_141c90d00(void* object);
extern "C" void FUN_141c90f60(void* object);

extern "C" uint8_t DAT_142e2dd98[];
extern "C" uint64_t DAT_1458cd0a0;

// One 0x18-byte interned-string slot.  src: reasoned name
struct FixedStringSlot
{
    uint8_t m_auBytes[0x18];
};

// The table payload at +0x100 of the store.  src: reasoned name
struct EntryDBPayload
{
    uint8_t m_kMember00[0x80];           // 0x00000
    uint8_t m_kSub80[8];                 // 0x00080
    void* m_pField88;                    // 0x00088
    uint8_t m_auGap90[0x70510 - 0x90];   // 0x00090
    FixedStringSlot m_auStrings[0x1000]; // 0x70510
    uint8_t m_auGapStrings[0xF0];        // 0x88510
    uint8_t m_kBuckets[1];               // 0x88600
};

// The model-database store.  src: RTTI (class key
// ??_7?$EntryDB@UDBTraits@BSModelDB@@@BSResource@@6B@)
struct ModelEntryDB
{
    void* m_pVtable;             // 0x0000
    uint8_t m_auGap0008[0xF8];   // 0x0008
    EntryDBPayload m_kPayload;   // 0x0100
};

// src: reasoned name — releases the store's buckets and strings.
void FUN_141c90210(ModelEntryDB* self)
{
    self->m_pVtable = DAT_142e2dd98;

    EntryDBPayload* base = &self->m_kPayload;

    FUN_141c90f60(base->m_kMember00);

    {
        void* key = base;
        for (uint32_t i = 0; i < 0x200; ++i)
            FUN_141c8f7d0(base->m_kBuckets, &key);
    }

    DAT_1458cd0a0 = 0;

    FixedStringSlot* slot = &base->m_auStrings[0x1000];
    for (int i = 0x0fff; i >= 0; --i)
    {
        --slot;
        FUN_141b41e60(slot);
    }

    FUN_141c90d00(base->m_kSub80);
    FUN_141b7dbe0(base->m_pField88);

    return FUN_141b6d1a0(self);
}
}   // namespace f4m_141c90210

// @f4 0x141c902d0
namespace f4m_141c902d0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141c90d00(void* self);
extern "C" void FUN_141b7dbe0(void* self);

struct Cls_141c902d0 {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* unk88;
    uint8_t unk90[0x88480];
    uint8_t strings[0x18 * 0x1000];
};

extern "C" void FUN_141c902d0(Cls_141c902d0* self)
{
    void* rsi = self;
    int i = 0xfff;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x88510;
    do {
        rbx -= 0x18;
        FUN_141b41e60(rbx);
        --i;
    } while (i >= 0);
    FUN_141c90d00(reinterpret_cast<uint8_t*>(rsi) + 0x80);
    FUN_141b7dbe0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x88));
}
}   // namespace f4m_141c902d0

// @f4 0x141c90360
namespace f4m_141c90360 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_141c90d00(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_141c90360(NiAVObject* object)
{
    FUN_141c90d00(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_141c90360

// @f4 0x141c90380
namespace f4m_141c90380 {
void FUN_141b41e60(void* string);

struct Entry_141c90380 {
    char name[0x18];
};

struct Table_141c90380 {
    char unk00[0x70410];
    Entry_141c90380 entries[0x1000];  // 70410
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void FUN_141c90380(Table_141c90380* table)
{
    int i = 0xfff;
    Entry_141c90380* entry = table->entries + 0x1000;
    for (; i >= 0; --i) {
        --entry;
        FUN_141b41e60(entry);
    }
}
}   // namespace f4m_141c90380

// @f4 0x141c90470
namespace f4m_141c90470 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* FUN_141b41fe0(void* fixedString) throw();
void FUN_141b3f290(void* callback, char* text);
extern const char DAT_142d01958[];
extern const char DAT_142d01948[];

class NiRefObject_141c90470
{
public:
    virtual ~NiRefObject_141c90470();
    virtual void DeleteThis();
    uint32_t refCount;           // 0x08
    char pad0c[4];
    char name[8];                     // 0x10 (BSFixedString)
    char pad18[0x6c - 0x18];
    float value;                      // 0x6c
};

struct Owner_141c90470
{
    NiRefObject_141c90470* unused00;
    char pad[0x20 - 8];
    NiRefObject_141c90470* node;      // 0x20
};

struct Reporter_141c90470
{
    void* callback;                   // 0x00
    char text[0x184];                 // 0x08
    uint32_t threshold;               // 0x18c

    int FUN_141c90470(void* unused, Owner_141c90470** ownerPtr);
};

int Reporter_141c90470::FUN_141c90470(void* unused, Owner_141c90470** ownerPtr)
{
    NiRefObject_141c90470* node = (*ownerPtr)->node;
    if (node)
        _InterlockedIncrement((long*)&node->refCount);
    if (node->refCount > threshold) {
        const char* name = FUN_141b41fe0(node->name);
        FormatTextBuffer(text, 0x184, DAT_142d01958, node->refCount, name ? name : DAT_142d01948, (double)node->value);
        if (callback)
            FUN_141b3f290(callback, text);
    }
    if (AtomicDecrement((long*)&node->refCount) == 0)
        node->DeleteThis();
    return 1;
}
}   // namespace f4m_141c90470

// @f4 0x141c90520
namespace f4m_141c90520 {
// Scalar deleting destructor: run the destructor, then free through the game heap.
void FUN_141c90210(void* object);
void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* block, int aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void* FUN_141c90520(void* object, unsigned int flags)
{
	FUN_141c90210(object);
	if (flags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, object, 0);
	}
	return object;
}
}   // namespace f4m_141c90520

// @f4 0x141c908c0
namespace f4m_141c908c0 {
struct _141c908c0_VolInt {
    volatile long v;
    _141c908c0_VolInt() {}
    explicit _141c908c0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c908c0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c908c0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c90970(_141c908c0_Lock* self, void* arg);
}


struct _141c908c0_Lock {
    _141c908c0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c908c0_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c908c0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c908c0(void* arg);
};


void _141c908c0_Lock::WithReadLock_141c908c0(void* arg) {
    LockRead();
    FUN_141c90970(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c908c0

// @f4 0x141c90970
namespace f4m_141c90970 {
struct _141c90970_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c90970_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4100[];
_141c90970_Key** FUN_140198660(void* self, const _141c90970_Key* key, void* sentinel);
uint32_t FUN_141c913f0(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c90970(void* self, const _141c90970_Key* key) {
    _141c90970_Key** p = FUN_140198660(self, key, DAT_1436d4100);
    if (p && *p && *p != (_141c90970_Key*)DAT_1436d4100) {
        if (*key == **p) {
            return FUN_141c913f0(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c90970

// @f4 0x141c909f0
namespace f4m_141c909f0 {
struct _141c909f0_VolInt {
    volatile long v;
    _141c909f0_VolInt() {}
    explicit _141c909f0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c909f0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c909f0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c90aa0(_141c909f0_Lock* self, void* arg);
}


struct _141c909f0_Lock {
    _141c909f0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c909f0_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c909f0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c909f0(void* arg);
};


void _141c909f0_Lock::WithReadLock_141c909f0(void* arg) {
    LockRead();
    FUN_141c90aa0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c909f0

// @f4 0x141c90aa0
namespace f4m_141c90aa0 {
struct _141c90aa0_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c90aa0_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4100[];
_141c90aa0_Key** FUN_140198660(void* self, const _141c90aa0_Key* key, void* sentinel);
uint32_t FUN_141c91440(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c90aa0(void* self, const _141c90aa0_Key* key) {
    _141c90aa0_Key** p = FUN_140198660(self, key, DAT_1436d4100);
    if (p && *p && *p != (_141c90aa0_Key*)DAT_1436d4100) {
        if (*key == **p) {
            return FUN_141c91440(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c90aa0

// @f4 0x141c90b20
namespace f4m_141c90b20 {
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

void FUN_141c90b20(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_141c90b20

// @f4 0x141c90ba0
namespace f4m_141c90ba0 {
// FUN_141c90ba0: finds the object for a key in the owner's table (FUN_141c909f0 or, when the flag is clear,
// FUN_141c908c0) and hands it to the given holder (FUN_140195840); when the holder already holds that object it is
// cleared first. Returns whether an object was found. The owner, its table, the holder and the object are private
// stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* FUN_141c909f0(void* key);
    FoundObject* FUN_141c908c0(void* key);

    uint8_t unknown000[0x8];
};

struct ObjectHolder
{
    void FUN_140195840(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct TableOwner
{
    bool FUN_141c90ba0(void* key, ObjectHolder& holder, bool second);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

bool TableOwner::FUN_141c90ba0(void* key, ObjectHolder& holder, bool second)
{
    FoundObject* found = second ? table.FUN_141c909f0(key) : table.FUN_141c908c0(key);
    bool result = found != 0;
    if (holder.object == found)
        holder.FUN_140195840(0);
    holder.FUN_140195840(found);
    return result;
}
}   // namespace f4m_141c90ba0

// @f4 0x141c90c10
namespace f4m_141c90c10 {
// FUN_141c90c10: finds the object for a key in the owner's table (FUN_141c909f0 or, when the flag is clear,
// FUN_141c908c0), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* FUN_141c909f0(void* key);
    FoundObject* FUN_141c908c0(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool FUN_141c90c10(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::FUN_141c90c10(void* key, FoundObject*& found, bool second)
{
    found = second ? table.FUN_141c909f0(key) : table.FUN_141c908c0(key);
    return found != 0;
}
}   // namespace f4m_141c90c10

// @f4 0x141c90c50
namespace f4m_141c90c50 {
// BSResource::EntryDBBase<...>::FUN_141c90c50
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" int  FUN_141b6e370(Entry *apEntry);
extern "C" void FUN_14000e6f0(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88600];
    EntryBucketQueue ReleaseQueue;      // +0x88600

    void FUN_141c90c50(Entry *apEntry);
};

void EntryDBBase::FUN_141c90c50(Entry *apEntry)
{
    if (FUN_141b6e370(apEntry) != 1)
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    FUN_14000e6f0(bucket, apEntry);
}
}   // namespace f4m_141c90c50

// @f4 0x141c90cb0
namespace f4m_141c90cb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_141c90f60(void*);

void FUN_141c90cb0(Object* apArg1)
{
    FUN_141c90f60(&apArg1->m100);
}
}   // namespace f4m_141c90cb0

// @f4 0x141c90cc0
namespace f4m_141c90cc0 {
// FUN_141c90cc0: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141c90cc0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141c90cc0 {
    void FUN_141c90cc0();

    uint64_t       table[0x2000];  // 0
    Bucket_141c90cc0 buckets[4];    // 10000
};

void Object_141c90cc0::FUN_141c90cc0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141c90cc0

// @f4 0x141c90d00
namespace f4m_141c90d00 {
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

void FUN_141c90d00(Cache* apThis)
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
}   // namespace f4m_141c90d00

// @f4 0x141c90dd0
namespace f4m_141c90dd0 {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b6cff0(Result1*, unsigned __int64, unsigned int);

Result1* FUN_141c90dd0(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	FUN_141b6cff0(r1, auiArg1, (unsigned int)auiArg2);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141c90dd0

// @f4 0x141c90e60
namespace f4m_141c90e60 {
namespace BSResource
{
  class ID
  {
  public:
    ID(const char* name);
    uint64_t hash;
    uint64_t data;
  };
}

extern void FUN_140196ae0(uint64_t database, const char* name, const BSResource::ID& id, uint64_t argument3, uint8_t argument4, uint64_t argument5);

void FUN_141c90e60(uint64_t database, const char* name, uint64_t argument3, uint8_t argument4, uint64_t argument5)
{
  FUN_140196ae0(database + 0x100, name, BSResource::ID(name), argument3, argument4, argument5);
}
}   // namespace f4m_141c90e60

// @f4 0x141c90ed0
namespace f4m_141c90ed0 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* FUN_141b6f0e0(TempBuffer* buffer);
void FUN_140196ae0(void* target, void* a, void* b, void* c, bool flag, void* extra);

void FUN_141c90ed0(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    FUN_140196ae0(target, arg2, FUN_141b6f0e0(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_141c90ed0

// @f4 0x141c90f40
namespace f4m_141c90f40 {
extern "C" void FUN_140197420(char*, int, unsigned char);
void FUN_141c90f40(char* self, int a) { FUN_140197420(self + 0x100, a, 1); }
}   // namespace f4m_141c90f40

// @f4 0x141c90f50
namespace f4m_141c90f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_141c91590(void*);

void FUN_141c90f50(Object* apArg1)
{
    FUN_141c91590(&apArg1->m200);
}
}   // namespace f4m_141c90f50
