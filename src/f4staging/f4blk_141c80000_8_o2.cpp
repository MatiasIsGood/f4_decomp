// src/f4staging/f4blk_141c80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x141c881b0
namespace f4m_141c881b0 {
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long size);

// src: reasoned; true when the 20-byte key a orders at or before b. Name unknown.
bool FUN_141c881b0(const void* a, const void* b)
{
    return memcmp(a, b, 0x14) <= 0;
}
}   // namespace f4m_141c881b0

// @f4 0x141c881d0
namespace f4m_141c881d0 {
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long size);

// src: reasoned; true when the 20-byte key a orders after b. Name unknown.
bool FUN_141c881d0(const void* a, const void* b)
{
    return memcmp(a, b, 0x14) > 0;
}
}   // namespace f4m_141c881d0

// @f4 0x141c88268
namespace f4m_141c88268 {
// src: RTTI, primary base of BSQueuedResourceCollection
// Only the extent of QueuedFile is known here.
class QueuedFile {
public:
    virtual ~QueuedFile();

private:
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
};

// src: RTTI, secondary base of BSQueuedResourceCollection
namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class Traits> class EntryDB;
}

namespace BSStaticTriShapeDB {
    struct DBTraits;
}

// src: RTTI, PostFlushNotify destructor override
// src: PC_PDB_2019 0x141c88280
template <class Database, unsigned int Count>
class BSQueuedResourceCollection : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollection() {}
    virtual ~BSQueuedResourceCollection();
};

static_assert(sizeof(QueuedFile) == 0x60, "PostFlushNotify must follow QueuedFile");
template BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::BSQueuedResourceCollection();
}   // namespace f4m_141c88268

// @f4 0x141c88274
namespace f4m_141c88274 {
namespace BSStaticTriShapeDB {

struct QueuedHandlesPrimaryBase_141c88274 {
    virtual ~QueuedHandlesPrimaryBase_141c88274();
    char pad[0x58];
};

struct QueuedHandlesSecondaryBase_141c88274 {
    virtual ~QueuedHandlesSecondaryBase_141c88274();
};

class QueuedHandles : public QueuedHandlesPrimaryBase_141c88274, public QueuedHandlesSecondaryBase_141c88274 {
public:
    // src: RTTI 0x141c88274
    virtual ~QueuedHandles();
};

} // namespace BSStaticTriShapeDB

template <class T>
void InstantiateVtable_141c88274() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141c88274<BSStaticTriShapeDB::QueuedHandles>();
}   // namespace f4m_141c88274

// @f4 0x141c88280
namespace f4m_141c88280 {
// src: PC_PDB_2019 0x141c88280
// BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_141c89220(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
    void* vtable;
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
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        FUN_141c89220(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141c88280
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* FUN_141c88280(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_141c88280

// @f4 0x141c88310
namespace f4m_141c88310 {
extern void FUN_141c87810(void *thisPtr);
extern void FUN_141b0f450(void *cbuffer, void *fence);
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, int param);
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Scalar deleting destructor for BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> // src: PDB 1.10.155
void *__fastcall FUN_141c88310(void *thisPtr, int flags)
{
	FUN_141c87810(thisPtr);
	if (flags & 1)
	{
		if (DAT_1438cce00 != 2)
		{
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		}
		FUN_141b0f2e0(DAT_1438cc980, thisPtr, 0);
	}
	return thisPtr;
}
}   // namespace f4m_141c88310

// @f4 0x141c88370
namespace f4m_141c88370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c83380(void*, int);

void* FUN_141c88370(void* apArg1, int apArg2)
{
    FUN_141c83380(apArg1, apArg2);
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
}   // namespace f4m_141c88370

// @f4 0x141c883d0
namespace f4m_141c883d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c81570(void*, int);

void* FUN_141c883d0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        FUN_141c81570(apArg1->m10, apArg2);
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
}   // namespace f4m_141c883d0

// @f4 0x141c88430
namespace f4m_141c88430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c879c0(void*, int);

void* FUN_141c88430(void* apArg1, int apArg2)
{
    FUN_141c879c0(apArg1, apArg2);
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
}   // namespace f4m_141c88430

// @f4 0x141c88490
namespace f4m_141c88490 {
extern "C" int32_t DAT_1438cce00;   // global memory-manager init state (2 == initialized)
extern "C" char   DAT_1438cc980[];  // the global memory manager object itself

void FUN_141b0f450(void* manager, int32_t* state);        // lazy manager init/guard
void FUN_141b0f2e0(void* manager, void* block, bool flag);// manager free/deallocate

// The object held at +0x10 of the owner: vtable at +0, packed refcount at +0xc.
struct Counter {
    virtual void OnZero(int release);   // vtable slot 0, 32-bit arg
    uint32_t unk08;                     // +0x08
    volatile long count;                // +0x0c : high 20 bits = strong refs, low 12 = flags/weak
};
struct Owner {
    uint64_t  unk00, unk08;   // +0x00, +0x08
    Counter*  counter;       // +0x10
};

// returns `this`  (rax = rbx)
Owner* FUN_141c88490(Owner* self, uint32_t flags)
{
    // +0x000a..0x0016: rbx=self; rcx=[self+0x10]; edi=flags(32-bit!); null-check ref target
    Counter* c = self->counter;
    if (c)
    {
        // +0x0018..0x0033: CAS retry loop.  Crucially, the *return* of the CAS
        // is stored in `current` and compared to the comparand `oldCount`
        // (do/while form). That is what makes MSVC emit `cmp eax,r8d; jne`
        // instead of folding to the cmpxchg ZF.
        uint32_t current  = c->count;      // mov eax,[rcx+0xc]; nop (loop alignment)
        uint32_t oldCount, newCount;
        do {
            oldCount = current;                                   // mov r8d,eax
            newCount = oldCount - 0x1000u;                        // lea r9d,[rax-0x1000]
            current = (uint32_t)_InterlockedCompareExchange(
                (long*)&c->count, (long)newCount, (long)oldCount); // lock cmpxchg; eax = actual
        } while (current != oldCount);                            // cmp eax,r8d; jne

        // +0x0035..0x003c: high 20 bits of the NEW count are zero -> last strong ref gone
        if ((newCount & 0xfffff000u) == 0)
            c->OnZero(1);                  // +0x003e..0x0046: mov rax,[rcx]; mov edx,1; call [rax]
    }

    // +0x0048..0x004c: bit 0 of the 32-bit flags argument
    if (flags & 1)
    {
        // +0x004e..0x0065: lazy one-time init of the global manager
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        // +0x006a..0x0077: free `this` from that manager (r8d=0 => third arg false)
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;                           // +0x007c: mov rax,rbx
}
}   // namespace f4m_141c88490

// @f4 0x141c88520
namespace f4m_141c88520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c87b40(void*, int);

void* FUN_141c88520(void* apArg1, int apArg2)
{
    FUN_141c87b40(apArg1, apArg2);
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
}   // namespace f4m_141c88520

// @f4 0x141c88580
namespace f4m_141c88580 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    unsigned char mc; // +0xc
    uint8_t padd[0x2b];
    unsigned char m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c57290[];
extern unsigned char DAT_142e2dca0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c0c418;
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b59da0(void*);
void* FUN_141c874b0(void*, int);

void* FUN_141c88580(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e2dca0;
    FUN_141c874b0(&apArg1->m38, apArg2);
    FUN_141b59da0(&apArg1->mc);
    DAT_145c0c418 = 0;
    apArg1->m0 = DAT_142c57290;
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
}   // namespace f4m_141c88580

// @f4 0x141c88610
namespace f4m_141c88610 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSStaticTriShapeDB::QueuedHandles
extern void* DAT_142e2dba8[];
extern void* DAT_142e2dc60[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_141c89220(HandleArray* array, bool freeMemory) throw();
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

// src: reasoned name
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
    ~HandleArray() { FUN_141c89220(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSStaticTriShapeDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2dba8;
        LockBase::vtable = DAT_142e2dc60;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* FUN_141c88610(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141c88610

// @f4 0x141c88700
namespace f4m_141c88700 {
struct _141c88700_VolInt {
    volatile long v;
    _141c88700_VolInt() {}
    explicit _141c88700_VolInt(long x) : v(x) {}
};

static __forceinline long _141c88700_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c88700_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c887b0(_141c88700_Lock* self, void* arg);
}


struct _141c88700_Lock {
    _141c88700_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c88700_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c88700_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c88700(void* arg);
};


void _141c88700_Lock::WithReadLock_141c88700(void* arg) {
    LockRead();
    FUN_141c887b0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c88700

// @f4 0x141c887b0
namespace f4m_141c887b0 {
extern unsigned char DAT_1436cb110[];

// BSResource::REntryCache<...>::Search // src: PDB 1.10.155
void** FUN_141c8ce40(void* self, const void* arID, const void* tombstone);

// BSResource::ID: file, extension and directory identifiers. // src: PDB 1.10.155
struct ResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// Common part of every resource entry. // src: PDB 1.10.155
struct EntryBase
{
    ResourceID nameId;
    volatile long ctrl;
};

// BSResource::REntryCache<...>::AcquireIfExistImpl: look up an existing entry
// by resource ID and add a reference to it. // src: PDB 1.10.155
EntryBase* FUN_141c887b0(void* self, const ResourceID* arID)
{
    const ResourceID* id = arID;
    void** slot = FUN_141c8ce40(self, id, DAT_1436cb110);
    if (slot == nullptr)
        return nullptr;

    EntryBase* entry = (EntryBase*)*slot;
    if (entry == nullptr || (void*)entry == DAT_1436cb110)
        return nullptr;

    bool sameFile = ((uint64_t)entry->nameId.uiExt << 32 | entry->nameId.uiFile) ==
                    ((uint64_t)id->uiExt << 32 | id->uiFile);
    bool sameDir = entry->nameId.uiDir == id->uiDir;
    if ((sameFile & sameDir) == 0)
        return nullptr;

    _InterlockedIncrement(&entry->ctrl);
    _mm_mfence();
    return entry;
}
}   // namespace f4m_141c887b0

// @f4 0x141c88830
namespace f4m_141c88830 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void FUN_141c88830(volatile long* lock, uint32_t* spin)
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
}   // namespace f4m_141c88830

// @f4 0x141c888c0
namespace f4m_141c888c0 {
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

void FUN_141c888c0(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_141c888c0

// @f4 0x141c88a50
namespace f4m_141c88a50 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::Add(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(data)[index]) BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*(item);
    }
    return index;
}
}   // namespace f4m_141c88a50

// @f4 0x141c88ab0
namespace f4m_141c88ab0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown141c88ab0Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown141c88ab0Functor {
    const void* const* vtable;
    Unknown141c88ab0Allocator* allocator;
};

struct Unknown141c88ab0Field {
    void* unk00;
};

void FUN_141b41e40(Unknown141c88ab0Field* field, Unknown141c88ab0Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown141c88ab0Item {
    Unknown141c88ab0Item(Unknown141c88ab0Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        FUN_141b41e40(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown141c88ab0Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown141c88ab0 {
public:
    Unknown141c88ab0Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown141c88ab0Item*>(items);
    }

    uint32_t FUN_141c88ab0(Unknown141c88ab0Item& item);

    Unknown141c88ab0Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown141c88ab0::FUN_141c88ab0(Unknown141c88ab0Item& item)
{
    Unknown141c88ab0Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown141c88ab0Item(static_cast<Unknown141c88ab0Item&&>(item));
    return index;
}
}   // namespace f4m_141c88ab0

// @f4 0x141c88b60
namespace f4m_141c88b60 {
void* FUN_141c8ca30(void*, void*);

int FUN_141c88b60(void* apArg1, void* apArg2)
{
    void* result = FUN_141c8ca30(apArg1, apArg2);
    if (result != 0)
    {
        *(void**)result = *(void**)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x30);
    value--;
    return value;
}
}   // namespace f4m_141c88b60

// @f4 0x141c88b90
namespace f4m_141c88b90 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_141c8cac0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_141c88b90(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_141c8cac0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_141c88b90

// @f4 0x141c88c00
namespace f4m_141c88c00 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*));
}
}   // namespace f4m_141c88c00

// @f4 0x141c88c40
namespace f4m_141c88c40 {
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
    uint32_t FUN_141c88c40();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141c88c40()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141c88c40

// @f4 0x141c88c80
namespace f4m_141c88c80 {
struct Item_141c88c80
{
    uint8_t unk00[0x28];
};

struct Source_141c88c80
{
    Item_141c88c80 items[20]; // 0x000
    void*          extras[1]; // 0x320
};

struct Entry_141c88c80
{
    void FUN_141c88c80(const Source_141c88c80* source, uint32_t index);

    Item_141c88c80 item;  // 0x00
    void*          extra; // 0x28
};

// Copies the item at the index and the extra value that follows it.
void Entry_141c88c80::FUN_141c88c80(const Source_141c88c80* source, uint32_t index)
{
    memcpy_s(&item, sizeof(item), &source->items[index], sizeof(item));
    extra = source->extras[index + 1];
}
}   // namespace f4m_141c88c80
