// src/f4staging/f4blk_141c90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141c9f080
namespace f4m_141c9f080 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_141ca00c0(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_141c9f080(NiAVObject* object)
{
    FUN_141ca00c0(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_141c9f080

// @f4 0x141c9f0a0
namespace f4m_141c9f0a0 {
void FUN_141b41e60(void* string);

struct Entry_141c9f0a0 {
    char name[0x10];
};

struct Table_141c9f0a0 {
    char unk00[0xe0408];
    Entry_141c9f0a0 entries[0x2000];  // e0408
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void FUN_141c9f0a0(Table_141c9f0a0* table)
{
    int i = 0x1fff;
    Entry_141c9f0a0* entry = table->entries + 0x2000;
    for (; i >= 0; --i) {
        --entry;
        FUN_141b41e60(entry);
    }
}
}   // namespace f4m_141c9f0a0

// @f4 0x141c9f0e0
namespace f4m_141c9f0e0 {
// src: PDB 1.10.155
struct BSMaterialEntry;

// One bucket of the release queue.
struct BSMaterialReleaseQueue
{
    struct Bucket
    {
        BSSpinLock Lock;          // 0x00
        unsigned int uiPad08;     // 0x08
        unsigned int uiPad0C;     // 0x0C
        BSMaterialEntry* pWrite;  // 0x10
    };

    Bucket Buckets[32];             // 0x000
    volatile unsigned int uiStep;   // 0x300
};

// src: PDB 1.10.155
struct BSMaterialDB
{
    unsigned char m_Pad0000[0x100700];
    BSMaterialReleaseQueue ReleaseQueue;  // 0x100700
};

// A queued entry handle: the entry pointer, then its name.  // src: PDB 1.10.155
struct MaterialEntryHandle
{
    BSMaterialEntry* pEntry;  // 0x00
    BSFixedString Name;       // 0x08
};

extern BSMaterialDB* DAT_1458cf070;   // material entry database singleton
extern char FUN_141b6e100(BSMaterialEntry* apEntry);                                   // release action
extern void FUN_1400541c0(BSMaterialReleaseQueue::Bucket* apBucket, BSMaterialEntry* apEntry);
extern void FUN_141b41e60(BSFixedString* name);

// Destroys an entry handle: releases its name, then returns the entry to the release queue.
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry::~HandleEntry
// src: PDB 1.10.155
void FUN_141c9f0e0(MaterialEntryHandle* handle)
{
    FUN_141b41e60(&handle->Name);
    BSMaterialEntry* pEntry = handle->pEntry;
    if (pEntry != nullptr)
    {
        BSMaterialDB* pDB = DAT_1458cf070;
        if (FUN_141b6e100(pEntry))
        {
            unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 31;
            uiIndex &= 0x1F;
            FUN_1400541c0(&pDB->ReleaseQueue.Buckets[uiIndex], pEntry);
        }
    }
}
}   // namespace f4m_141c9f0e0

// @f4 0x141c9f140
namespace f4m_141c9f140 {
// src: PC_PDB_2019 0x141c9f140

class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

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
    typedef Entry<BSShaderData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[65632];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;

namespace BSResource {

template <>
RHandleType<
    Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
    EntryDB<BSMaterialDB::DBTraits>
>& RHandleType<
    Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
    EntryDB<BSMaterialDB::DBTraits>
>::operator=(Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSMaterialDB::DBTraits>* db = DAT_1458cf070;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_141c9f140

// @f4 0x141c9f300
namespace f4m_141c9f300 {
// src: PC_PDB_2019 0x141c9f300
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_141c9fe60(void* state, bool flag) throw();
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
        FUN_141c9fe60(this, true);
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

// // src: PC_PDB_2019 0x141c9f300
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
QueuedCollection* FUN_141c9f300(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_141c9f300

// @f4 0x141c9f390
namespace f4m_141c9f390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c9ef30(void*, int);

void* FUN_141c9f390(void* apArg1, int apArg2)
{
    FUN_141c9ef30(apArg1, apArg2);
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
}   // namespace f4m_141c9f390

// @f4 0x141c9f3f0
namespace f4m_141c9f3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1403901f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c9f3f0(void* apArg1, int apArg2)
{
    FUN_1403901f0(apArg1, apArg2);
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
}   // namespace f4m_141c9f3f0

// @f4 0x141c9f450
namespace f4m_141c9f450 {
struct RefObject;
struct ObjectPool;
struct ReleaseManager;

// The holder's second member; only its destructor is called here.
struct Member
{
    void* unk00;
};

// One per-frame list of objects whose last reference was dropped (lock, head, tail).
struct ReleaseQueue
{
    int lock;
    void* head;
    void* tail;
};

bool FUN_141b6e100(RefObject* obj);
void FUN_1400541c0(ReleaseQueue* queue, RefObject* obj);
void FUN_141b41e60(Member* member);
void FUN_141b0f450(ObjectPool* pool, int* state);
void FUN_141b0f2e0(ObjectPool* pool, void* mem, int flags);

extern ReleaseManager* DAT_1458cf070;
extern ObjectPool DAT_1438cc980;
extern int DAT_1438cce00;

struct Holder
{
    RefObject* obj;
    Member member;
    Holder* FUN_141c9f450(unsigned int flags);
};

// Destroys the holder: tears down the member at +8, then drops the reference it holds; an object whose last
// reference goes is queued on the release manager's list for the previous of its 32 frames. With bit 0 of flags
// set, the holder's memory goes back to its pool (initialised on first use).
Holder* Holder::FUN_141c9f450(unsigned int flags)
{
    FUN_141b41e60(&member);
    RefObject* object = obj;
    if (object)
    {
        ReleaseManager* manager = DAT_1458cf070;
        if (FUN_141b6e100(object))
        {
            char* base = (char*)manager;
            unsigned int previous = *(unsigned int*)(base + 0x100a00) + 31;
            const unsigned int* frame = &previous;
            FUN_1400541c0((ReleaseQueue*)(base + 0x100700) + (*frame & 31), object);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c9f450

// @f4 0x141c9f500
namespace f4m_141c9f500 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSMaterialDB::QueuedHandles
extern void* DAT_142e2e238[];
extern void* DAT_142e2e2f0[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_141c9fe60(HandleArray* array, bool freeMemory) throw();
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
    ~HandleArray() { FUN_141c9fe60(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSMaterialDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2e238;
        LockBase::vtable = DAT_142e2e2f0;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* FUN_141c9f500(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141c9f500

// @f4 0x141c9f5c0
namespace f4m_141c9f5c0 {
struct _141c9f5c0_VolInt {
    volatile long v;
    _141c9f5c0_VolInt() {}
    explicit _141c9f5c0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9f5c0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9f5c0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c9f670(_141c9f5c0_Lock* self, void* arg);
}


struct _141c9f5c0_Lock {
    _141c9f5c0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9f5c0_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c9f5c0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9f5c0(void* arg);
};


void _141c9f5c0_Lock::WithReadLock_141c9f5c0(void* arg) {
    LockRead();
    FUN_141c9f670(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9f5c0

// @f4 0x141c9f670
namespace f4m_141c9f670 {
struct _141c9f670_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9f670_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1437892a8[];
_141c9f670_Key** FUN_141ca1fd0(void* self, const _141c9f670_Key* key, void* sentinel);
uint32_t FUN_141ca15b0(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9f670(void* self, const _141c9f670_Key* key) {
    _141c9f670_Key** p = FUN_141ca1fd0(self, key, DAT_1437892a8);
    if (p && *p && *p != (_141c9f670_Key*)DAT_1437892a8) {
        if (*key == **p) {
            return FUN_141ca15b0(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9f670

// @f4 0x141c9f6f0
namespace f4m_141c9f6f0 {
struct _141c9f6f0_VolInt {
    volatile long v;
    _141c9f6f0_VolInt() {}
    explicit _141c9f6f0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9f6f0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9f6f0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c9f7a0(_141c9f6f0_Lock* self, void* arg);
}


struct _141c9f6f0_Lock {
    _141c9f6f0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9f6f0_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c9f6f0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9f6f0(void* arg);
};


void _141c9f6f0_Lock::WithReadLock_141c9f6f0(void* arg) {
    LockRead();
    FUN_141c9f7a0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9f6f0

// @f4 0x141c9f7a0
namespace f4m_141c9f7a0 {
struct _141c9f7a0_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9f7a0_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1437892a8[];
_141c9f7a0_Key** FUN_141ca1fd0(void* self, const _141c9f7a0_Key* key, void* sentinel);
uint32_t FUN_141ca1600(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9f7a0(void* self, const _141c9f7a0_Key* key) {
    _141c9f7a0_Key** p = FUN_141ca1fd0(self, key, DAT_1437892a8);
    if (p && *p && *p != (_141c9f7a0_Key*)DAT_1437892a8) {
        if (*key == **p) {
            return FUN_141ca1600(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9f7a0

// @f4 0x141c9f820
namespace f4m_141c9f820 {
struct _141c9f820_VolInt {
    volatile long v;
    _141c9f820_VolInt() {}
    explicit _141c9f820_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9f820_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9f820_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c9f8d0(_141c9f820_Lock* self, void* arg);
}


struct _141c9f820_Lock {
    _141c9f820_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9f820_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c9f820_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9f820(void* arg);
};


void _141c9f820_Lock::WithReadLock_141c9f820(void* arg) {
    LockRead();
    FUN_141c9f8d0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9f820

// @f4 0x141c9f8d0
namespace f4m_141c9f8d0 {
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

extern Entry DAT_1437892a8;

Entry** FUN_141ca1fd0(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_141c9f8d0(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_141ca1fd0(a_map, a_key, &DAT_1437892a8);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1437892a8 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_141c9f8d0

// @f4 0x141c9f950
namespace f4m_141c9f950 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void FUN_141c9f950(volatile long* lock, uint32_t* spin)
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
}   // namespace f4m_141c9f950

// @f4 0x141c9f9e0
namespace f4m_141c9f9e0 {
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

void FUN_141c9f9e0(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_141c9f9e0

// @f4 0x141c9fb60
namespace f4m_141c9fb60 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown141c9fb60Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown141c9fb60Functor {
    const void* const* vtable;
    Unknown141c9fb60Allocator* allocator;
};

struct Unknown141c9fb60Field {
    void* unk00;
};

void FUN_141b41e40(Unknown141c9fb60Field* field, Unknown141c9fb60Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown141c9fb60Item {
    Unknown141c9fb60Item(Unknown141c9fb60Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        FUN_141b41e40(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown141c9fb60Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown141c9fb60 {
public:
    Unknown141c9fb60Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown141c9fb60Item*>(items);
    }

    uint32_t FUN_141c9fb60(Unknown141c9fb60Item& item);

    Unknown141c9fb60Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown141c9fb60::FUN_141c9fb60(Unknown141c9fb60Item& item)
{
    Unknown141c9fb60Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown141c9fb60Item(static_cast<Unknown141c9fb60Item&&>(item));
    return index;
}
}   // namespace f4m_141c9fb60

// @f4 0x141c9fc10
namespace f4m_141c9fc10 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_141ca1d50(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_141c9fc10(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_141ca1d50(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_141c9fc10

// @f4 0x141c9fc80
namespace f4m_141c9fc80 {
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
    uint32_t FUN_141c9fc80();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141c9fc80()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141c9fc80

// @f4 0x141c9fcd0
namespace f4m_141c9fcd0 {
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
Cursor* FUN_141c9fcd0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141c9fcd0

// @f4 0x141c9fd40
namespace f4m_141c9fd40 {
struct Node_141c9fd40;

// A counted pointer to a node.
struct NodePtr_141c9fd40
{
    void FUN_141c9f140(Node_141c9fd40* node); // assigns

    Node_141c9fd40* node;
};

struct List_141c9fd40
{
    Node_141c9fd40* FUN_141c9f6f0(Node_141c9fd40* from); // the next node
    Node_141c9fd40* FUN_141c9f5c0(Node_141c9fd40* from); // the previous node
};

struct Owner_141c9fd40
{
    bool FUN_141c9fd40(Node_141c9fd40* from, NodePtr_141c9fd40* result, bool forward);

    uint8_t        unk000[0x180];
    List_141c9fd40 list; // 0x180
};

// Moves the result to the next or previous node from the given one; returns whether there was one.
bool Owner_141c9fd40::FUN_141c9fd40(Node_141c9fd40* from, NodePtr_141c9fd40* result, bool forward)
{
    Node_141c9fd40* node = forward ? list.FUN_141c9f6f0(from) : list.FUN_141c9f5c0(from);
    bool found = node != NULL;
    if (result->node == node)
    {
        result->FUN_141c9f140(NULL);
    }
    result->FUN_141c9f140(node);
    return found;
}
}   // namespace f4m_141c9fd40

// @f4 0x141c9fdb0
namespace f4m_141c9fdb0 {
// FUN_141c9fdb0: finds the object for a key in the owner's table (FUN_141c9f6f0 or, when the flag is clear,
// FUN_141c9f5c0), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* FUN_141c9f6f0(void* key);
    FoundObject* FUN_141c9f5c0(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool FUN_141c9fdb0(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::FUN_141c9fdb0(void* key, FoundObject*& found, bool second)
{
    found = second ? table.FUN_141c9f6f0(key) : table.FUN_141c9f5c0(key);
    return found != 0;
}
}   // namespace f4m_141c9fdb0

// @f4 0x141c9fe00
namespace f4m_141c9fe00 {
struct EntryNode_141c9fe00 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_141c9fe00* apEntry);
extern "C" void FUN_1400541c0(void* apQueue, EntryNode_141c9fe00* apEntry);

struct QueueSlot_141c9fe00 {
    EntryNode_141c9fe00* pHead;
    EntryNode_141c9fe00** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141c9fe00* apEntry) {
        FUN_1400541c0(this, apEntry);
    }
};

struct BucketQueue_141c9fe00 {
    QueueSlot_141c9fe00 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141c9fe00* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_141c9fe00 {
    uint64_t aHeader[131264];
    BucketQueue_141c9fe00 CancelQueue;

    void CancelEntry(EntryNode_141c9fe00* apEntry);
};

// src: PC_PDB_2019 0x141c9fe00
void EntryDBBase_141c9fe00::CancelEntry(EntryNode_141c9fe00* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_141c9fe00

// @f4 0x141c9fe50
namespace f4m_141c9fe50 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_141ca0720(void*);

void FUN_141c9fe50(Object* apArg1)
{
    FUN_141ca0720(&apArg1->m100);
}
}   // namespace f4m_141c9fe50

// @f4 0x141c9ff30
namespace f4m_141c9ff30 {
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
void FUN_141c9ff30(ObjectArena* arena, bool release)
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
}   // namespace f4m_141c9ff30
