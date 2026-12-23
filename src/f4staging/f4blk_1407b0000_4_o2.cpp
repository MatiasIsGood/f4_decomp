// src/f4staging/f4blk_1407b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <Windows.h>

// @f4 0x1407b4020
namespace f4m_1407b4020 {
// src: PC_PDB_2019 0x1407b4020

class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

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
    typedef Entry<BGSDistantTreeBlock*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[8800];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBttDB::DBTraits>* DAT_145a1cc18;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>,
    EntryDB<BGSBttDB::DBTraits>
>& RHandleType<
    Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>,
    EntryDB<BGSBttDB::DBTraits>
>::operator=(Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBttDB::DBTraits>* db = DAT_145a1cc18;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407b4020

// @f4 0x1407b40a0
namespace f4m_1407b40a0 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

void FUN_141b41ed0(void*, void*);

Object* FUN_1407b40a0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	FUN_141b41ed0(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_1407b40a0

// @f4 0x1407b42a0
namespace f4m_1407b42a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1407b42a0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407b42a0

// @f4 0x1407b42f0
namespace f4m_1407b42f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_1407b42f0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407b42f0

// @f4 0x1407b4340
namespace f4m_1407b4340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407b3d10(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407b4340(void* apArg1, int apArg2)
{
    FUN_1407b3d10(apArg1, apArg2);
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
}   // namespace f4m_1407b4340

// @f4 0x1407b43a0
namespace f4m_1407b43a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
    uint8_t pad21[0x2f];
    unsigned char m50; // +0x50
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1407b3af0(void*);
void* FUN_1407b3bb0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void* FUN_1407b43a0(Object* apArg1, int apArg2)
{
    FUN_1407b3bb0(&apArg1->m50, apArg2);
    FUN_1407b3af0(&apArg1->m20);
    if (apArg1->m0 != 0)
    {
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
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
}   // namespace f4m_1407b43a0

// @f4 0x1407b4430
namespace f4m_1407b4430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_1407b4430(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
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
}   // namespace f4m_1407b4430

// @f4 0x1407b4490
namespace f4m_1407b4490 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_1407b4490(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_141b111f0(&apArg1->m8, apArg2);
        apArg1->m18 = 0;
    }
    FUN_141b10fc0(&apArg1->m18);
    FUN_141b11250(&apArg1->m8);
    if (apArg1->m0 != 0)
    {
        Object2* value4 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value4->vf1();
        }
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
}   // namespace f4m_1407b4490

// @f4 0x1407b4530
namespace f4m_1407b4530 {
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407b4530)(void*);

struct RefCounted_1407b4530 {
    void** vtable;
    volatile long refCount;
};

struct Object_1407b4530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_1407b4530* ptr20;
};

extern "C" Object_1407b4530* FUN_1407b4530(Object_1407b4530* self, uint32_t flags)
{
    RefCounted_1407b4530* obj = self->ptr20;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407b4530 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_1407b4530>(obj->vtable[1]);
            dtor(obj);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1407b4530

// @f4 0x1407b45d0
namespace f4m_1407b45d0 {
// src: reasoned name. Takes a node out of a fixed pool: copies the node's parallel info record (id, value, name) to
// the caller, clears the node's link and returns the node that followed it.

void FUN_141b41ed0(BSFixedString* string, const BSFixedString* other);   // BSFixedString assignment

struct PoolInfo
{
    uint64_t id;          // 00
    uint32_t value;       // 08
    BSFixedString name;   // 10
};

struct PoolNode
{
    char unk00[0x38];
    PoolNode* next;       // 38
};

struct NodePool1407b45d0
{
    PoolNode* Take(PoolNode* node, PoolInfo& out);

    char unk00000[0x4000];
    PoolNode nodes[0x610];        // 04000
    PoolInfo infos[0x610];        // 1c400
};

PoolNode* NodePool1407b45d0::Take(PoolNode* node, PoolInfo& out)
{
    PoolNode* next = node->next;
    uint32_t index = (uint32_t)(node - nodes);
    PoolInfo& info = infos[index];
    out.id = info.id;
    out.value = info.value;
    FUN_141b41ed0(&out.name, &info.name);
    node->next = 0;
    return next;
}
}   // namespace f4m_1407b45d0

// @f4 0x1407b4640
namespace f4m_1407b4640 {
struct _1407b4640_VolInt {
    volatile long v;
    _1407b4640_VolInt() {}
    explicit _1407b4640_VolInt(long x) : v(x) {}
};

static __forceinline long _1407b4640_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407b4640_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407b46f0(_1407b4640_Lock* self, void* arg);
}


struct _1407b4640_Lock {
    _1407b4640_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407b4640_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407b4640_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407b4640(void* arg);
};


void _1407b4640_Lock::WithReadLock_1407b4640(void* arg) {
    LockRead();
    FUN_1407b46f0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407b4640

// @f4 0x1407b46f0
namespace f4m_1407b46f0 {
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

extern Entry DAT_1436d4fcc;

Entry** FUN_1407b7e80(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1407b46f0(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_1407b7e80(a_map, a_key, &DAT_1436d4fcc);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4fcc && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1407b46f0

// @f4 0x1407b4770
namespace f4m_1407b4770 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Atomic compare-exchange on a 32-bit value of any type; returns the previous value.
inline uint32_t AtomicCompareExchange(volatile uint32_t* target, volatile uint32_t value, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)target, value, comparand);
}

// Takes a shared (read) hold on a reader-writer lock word: the high bit marks a writer, the low bits count readers.
// While a writer holds it, yields with Sleep(0) for the first 10000 tries and Sleep(1) after that.
void FUN_1407b4770(volatile uint32_t* lockWord, uint32_t* spinCount)
{
    uint32_t expected = *lockWord & 0x7fffffff;
    uint32_t previous;
    while ((previous = AtomicCompareExchange(lockWord, expected + 1, expected)) != expected)
    {
        if (previous & 0x80000000)
        {
            if (*spinCount < 10000)
            {
                ++*spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            expected = *lockWord & 0x7fffffff;
        }
        else
        {
            expected = previous & 0x7fffffff;
        }
    }
}
}   // namespace f4m_1407b4770

// @f4 0x1407b4800
namespace f4m_1407b4800 {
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

void FUN_1407b4800(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1407b4800

// @f4 0x1407b4880
namespace f4m_1407b4880 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1407b4880(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1407b4880

// @f4 0x1407b48e0
namespace f4m_1407b48e0 {
// BGSDistantTreeBlock::InstanceData
struct BGSDistantTreeBlock_InstanceData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BGSDistantTreeBlock_InstanceData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSDistantTreeBlock_InstanceDataArray::Add(const BGSDistantTreeBlock_InstanceData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDistantTreeBlock_InstanceData));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSDistantTreeBlock_InstanceData*>(data)[index]) BGSDistantTreeBlock_InstanceData(item);
    }
    return index;
}
}   // namespace f4m_1407b48e0

// @f4 0x1407b4960
namespace f4m_1407b4960 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_20;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	Type3_20* p20;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	Type3_20* p20;
};

struct Type3_20
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_1407b4960(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x28);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	v2->u14 = apArg1->u14;
	v2->u18 = apArg1->u18;
	v2->p20 = apArg1->p20;
	Type3_20* v3 = (Type3_20*)apArg1->p20;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p20 = v3;
	}
	}
	return v1;
}
}   // namespace f4m_1407b4960

// @f4 0x1407b4a10
namespace f4m_1407b4a10 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1407b7b70(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1407b4a10(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1407b7b70(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1407b4a10

// @f4 0x1407b4a40
namespace f4m_1407b4a40 {
struct LockFreeQueue_1407b4a40 {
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

    void FUN_1407b4a40(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1407b4a40::FUN_1407b4a40(void* item) {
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
}   // namespace f4m_1407b4a40

// @f4 0x1407b4b50
namespace f4m_1407b4b50 {
struct BGSDistantTreeBlock_TreeGroup;  // BGSDistantTreeBlock::TreeGroup

// BSTArray<BGSDistantTreeBlock::TreeGroup*, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDistantTreeBlock_TreeGroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDistantTreeBlock_TreeGroup*));
}
}   // namespace f4m_1407b4b50

// @f4 0x1407b4b90
namespace f4m_1407b4b90 {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDistantTreeBlock_InstanceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSDistantTreeBlock::InstanceData) */);
}
}   // namespace f4m_1407b4b90

// @f4 0x1407b4bd0
namespace f4m_1407b4bd0 {
struct BGSDistantTreeBlock_TreeType;  // BGSDistantTreeBlock::TreeType

// BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDistantTreeBlock_TreeTypeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSDistantTreeBlock::TreeType) */);
}
}   // namespace f4m_1407b4bd0

// @f4 0x1407b4c20
namespace f4m_1407b4c20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407b4c20(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407b4c20

// @f4 0x1407b4c70
namespace f4m_1407b4c70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407b4c70(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407b4c70

// @f4 0x1407b4cc0
namespace f4m_1407b4cc0 {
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
Cursor* FUN_1407b4cc0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1407b4cc0

// @f4 0x1407b4d30
namespace f4m_1407b4d30 {
// The record whose member at +0x20 is handed on.
struct Recordb4d30
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextb4d30
{
	void* m_value;  // 00

	~Contextb4d30() {}
};

void FUN_1407af600(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void FUN_1407b4d30(Contextb4d30 a_context, void* a_first, void* a_second, void* a_third, Recordb4d30* a_record)
{
	FUN_1407af600(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_1407b4d30

// @f4 0x1407b4d70
namespace f4m_1407b4d70 {
struct EntryNode_1407b4d70 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_1407b4d70* apEntry);
extern "C" void FUN_14010b470(void* apQueue, EntryNode_1407b4d70* apEntry);

struct QueueSlot_1407b4d70 {
    EntryNode_1407b4d70* pHead;
    EntryNode_1407b4d70** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407b4d70* apEntry) {
        FUN_14010b470(this, apEntry);
    }
};

struct BucketQueue_1407b4d70 {
    QueueSlot_1407b4d70 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407b4d70* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1407b4d70 {
    uint64_t aHeader[17600];
    BucketQueue_1407b4d70 CancelQueue;

    void CancelEntry(EntryNode_1407b4d70* apEntry);
};

// src: PC_PDB_2019 0x1407b4d70
void EntryDBBase_1407b4d70::CancelEntry(EntryNode_1407b4d70* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1407b4d70

// @f4 0x1407b4dc0
namespace f4m_1407b4dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_1407b5560(void*);

void FUN_1407b4dc0(Object* apArg1)
{
    FUN_1407b5560(&apArg1->m100);
}
}   // namespace f4m_1407b4dc0

// @f4 0x1407b4dd0
namespace f4m_1407b4dd0 {
struct BGSDistantTreeBlock_TreeGroup;  // BGSDistantTreeBlock::TreeGroup

// BSTArray<BGSDistantTreeBlock::TreeGroup*, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDistantTreeBlock_TreeGroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407b4dd0

// @f4 0x1407b4e00
namespace f4m_1407b4e00 {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDistantTreeBlock_InstanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407b4e00

// @f4 0x1407b4e30
namespace f4m_1407b4e30 {
// The engine's reference-counted base: a vtable, then the count (layout inferred from how this function uses it).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

// A smart pointer that drops its reference when it goes away (layout inferred from how this function uses it).
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

class BGSDistantTreeBlock {
public:
	// One kind of distant tree: 40 bytes, a reference-counted object in its last 8 (size and member inferred from this function).
	// The first 32 bytes are not used by this function and their fields are not known yet.
	struct TreeType {
		uint8_t header[0x20];
		NiPointer<NiRefObject> spObject;
	};
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1407b4e30
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x1407b4e30
template <>
void BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace f4m_1407b4e30

// @f4 0x1407b4ed0
namespace f4m_1407b4ed0 {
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
void FUN_1407b4ed0(ObjectArena* arena, bool release)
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
}   // namespace f4m_1407b4ed0
