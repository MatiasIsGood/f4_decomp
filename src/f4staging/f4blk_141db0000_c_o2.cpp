// src/f4staging/f4blk_141db0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dbc050
namespace f4m_141dbc050 {
uint64_t FUN_141b10830(uint64_t, uint64_t, uint32_t);
uint64_t FUN_141dbb190(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_141dbc050(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_141b10830(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1018);
    const uint64_t callResult2 = FUN_141dbb190(arg1, value4, value3, arg2, arg3);
    return callResult2;
}
}   // namespace f4m_141dbc050

// @f4 0x141dbc0b0
namespace f4m_141dbc0b0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_141dbc0b0(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141dbc0b0

// @f4 0x141dbc100
namespace f4m_141dbc100 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_141dbc100(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141dbc100

// @f4 0x141dbc170
namespace f4m_141dbc170 {
extern unsigned char DAT_146544300[];
extern void* DAT_1465442f0;
void* FUN_141dbb7c0(void*);

void FUN_141dbc170()
{
    if (DAT_1465442f0 == 0)
    {
        DAT_1465442f0 = FUN_141dbb7c0(DAT_146544300);
    }
}
}   // namespace f4m_141dbc170

// @f4 0x141dbc1a0
namespace f4m_141dbc1a0 {
extern unsigned char DAT_146544300[];
extern void* DAT_1465442f0;
void* FUN_141dbb7c0(void*);

void FUN_141dbc1a0()
{
    if (DAT_1465442f0 == 0)
    {
        DAT_1465442f0 = FUN_141dbb7c0(DAT_146544300);
    }
}
}   // namespace f4m_141dbc1a0

// @f4 0x141dbc1f0
namespace f4m_141dbc1f0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_1465442f0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141dbc1f0() {
    if (DAT_1465442f0) {
        DAT_1465442f0->Destroy(false);
        DAT_1465442f0 = nullptr;
    }
}
}   // namespace f4m_141dbc1f0

// @f4 0x141dbc220
namespace f4m_141dbc220 {
// `anonymous_namespace'::HavokThreadMemorySink: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_HavokThreadMemorySink {
public:
    virtual ~Anonymous_namespace_HavokThreadMemorySink();
};

extern Anonymous_namespace_HavokThreadMemorySink* g_1465442f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::HavokThreadMemorySink>>>
struct Anonymous_namespace_HavokThreadMemorySinkSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_HavokThreadMemorySinkSDMBase::KillSDM()
{
    if (g_1465442f0) {
        g_1465442f0->~Anonymous_namespace_HavokThreadMemorySink();
        g_1465442f0 = nullptr;
    }
}
}   // namespace f4m_141dbc220

// @f4 0x141dbc250
namespace f4m_141dbc250 {
// Does nothing (an empty override or callback).
void FUN_141dbc250()
{
}
}   // namespace f4m_141dbc250

// @f4 0x141dbc650
namespace f4m_141dbc650 {
struct FUN_141dbc650_Bucket {
    void* key;
    void* unknown8;
    void* unknown10;
    void* used;
};

struct FUN_141dbc650_Table {
    uint32_t unknown0;
    uint32_t capacity;
    uint32_t unknown8;
    uint32_t unknownC;
    char unknown10[8];
    FUN_141dbc650_Bucket inlineBuckets[0x80];
    FUN_141dbc650_Bucket* buckets;

    void FUN_141dbc650();
};

void FUN_141b10830(uint32_t* hash, void* key, int seed);
void FUN_141dbc880(FUN_141dbc650_Table* table, FUN_141dbc650_Bucket* buckets, uint32_t hash, FUN_141dbc650_Bucket* source);

// Doubles the bucket count (starting at 128, in the inline storage) and reinserts every used entry of the old buckets.
void FUN_141dbc650_Table::FUN_141dbc650()
{
    uint32_t oldCount = capacity;
    FUN_141dbc650_Bucket* old = buckets;
    uint32_t newCount = oldCount ? oldCount * 2 : 0x80;
    FUN_141dbc650_Bucket* fresh = inlineBuckets;
    capacity = newCount;
    unknown8 = newCount;
    buckets = fresh;
    unknownC = newCount;
    if (fresh && newCount) {
        uint32_t remaining = newCount;
        do {
            fresh->used = 0;
            fresh++;
            remaining--;
        } while (remaining);
    }
    if (old && oldCount) {
        uint32_t remaining = oldCount;
        do {
            remaining--;
            if (old->used) {
                uint32_t hash;
                FUN_141b10830(&hash, old->key, 0);
                FUN_141dbc880(this, buckets, hash, old);
            }
            old++;
        } while (remaining);
    }
}
}   // namespace f4m_141dbc650

// @f4 0x141dbc700
namespace f4m_141dbc700 {
class MemoryManager;

struct ReferencedResourceStorag141dbc700 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141dd6350(ReferencedResourceStorag141dbc700* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_141dbc700(ReferencedResourceStorag141dbc700* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_141dd6350(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141dbc700

// @f4 0x141dbc750
namespace f4m_141dbc750 {
struct Sub_141dbc750
{
    char pad00[0x1018];
    void* table;   // 0x1018
};

class Owner_141dbc750
{
public:
    void* FUN_141dbc750(void** key, void* value);

    char pad00[8];
    Sub_141dbc750 sub;   // 0x08
};

void FUN_141b10830(uint32_t* result, void* key, int flag);
void* FUN_141dbb070(Sub_141dbc750* self, void* table, uint32_t hash, void** key, void** value);

void* Owner_141dbc750::FUN_141dbc750(void** key, void* value)
{
    Sub_141dbc750* s = &sub;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    void* v = value;
    return FUN_141dbb070(s, s->table, hash, key, &v);
}
}   // namespace f4m_141dbc750

// @f4 0x141dbc7b0
namespace f4m_141dbc7b0 {
// src: PDB 1.10.155
struct AlwaysMatchExtractValueFunctor {
    void* value;
    AlwaysMatchExtractValueFunctor(void* v) : value(v) {}
};

__int64 FUN_141dbb070(void* self, void* apTable, unsigned int auiHashValue, void* aKey, AlwaysMatchExtractValueFunctor& functor);

// BSTScatterTableKernel<...>::RemoveAt // src: PDB 1.10.155
__int64 FUN_141dbc7b0(void* self, void* apTable, unsigned int auiHashValue, void* aKey, void* aValue)
{
    return FUN_141dbb070(self, apTable, auiHashValue, aKey, AlwaysMatchExtractValueFunctor(aValue));
}
}   // namespace f4m_141dbc7b0

// @f4 0x141dbc7e0
namespace f4m_141dbc7e0 {
void FUN_141b10830(uint64_t, uint64_t, uint64_t);
void FUN_141dbb070(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141dbc7e0(int64_t argument1,uint64_t *argument2,uint64_t argument3)



{

  uint32_t auStackX_8 [2];

  uint64_t uStackX_18;

  

  FUN_141b10830((uint64_t)(auStackX_8),(uint64_t)(*argument2),(uint64_t)(0));

  uStackX_18 = argument3;

  FUN_141dbb070((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x1018)),(uint64_t)(auStackX_8[0]),(uint64_t)(argument2),(uint64_t)(&uStackX_18));

  return;

}
}   // namespace f4m_141dbc7e0

// @f4 0x141dbc840
namespace f4m_141dbc840 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

void FUN_141dbbbf0();

void FUN_141dbc840(Object* apThis, Arg1* apArg1)
{
	FUN_141dbbbf0();
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
}
}   // namespace f4m_141dbc840

// @f4 0x141dbc880
namespace f4m_141dbc880 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141dbc880(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141dbc880

// @f4 0x141dbca20
namespace f4m_141dbca20 {
struct BSThread;
struct bhkThreadMemoryRouter;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
struct BSTSmartPointer
{
    T* ptr;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

struct BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T, class V, class S> struct BSTScatterTableEntry;
template <class T, class V, int N, class H> struct BSTStaticHashMapBase;

struct NoOpPreviousValueFunctor
{
    char unused;
};

struct BSThreadValue
{
    BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount> router;
    uint32_t index;
};

struct ScatterTableTraits
{
    const BSThread* key;
    BSThreadValue value;
    BSTScatterTableDefaultKVStorage* storage;
    BSTScatterTableDefaultHashPolicy<const BSThread*>* hashPolicy;
};

struct ScatterTableAllocator
{
    BSTScatterTableEntry<const BSThread*, BSThreadValue, BSTScatterTableDefaultKVStorage>* entry;
};

struct ScatterTableKernel
{
    char pad00[0x1018];
    void* entries;
};

struct ScatterTableBase
{
    char pad00[0x1018];
    void* entries;
};

extern void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
extern bool FUN_141dbb320(ScatterTableKernel* table, void* entries, uint32_t hash,
                          const BSThread* const* key, const BSThreadValue* value,
                          NoOpPreviousValueFunctor* functor);
extern void FUN_141dbc650(ScatterTableBase* table);

template <class Traits, int Capacity>
struct BSTScatterTableBase
{
    bool SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue);
};

// src: PC_PDB_2019 0x141dbca20
bool BSTScatterTableBase<ScatterTableTraits, 128>::SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue)
{
    uint32_t hashOut;
    FUN_141b10830(&hashOut, aKey, 0);
    uint32_t hash = hashOut;
    NoOpPreviousValueFunctor functor;
    bool inserted = FUN_141dbb320(reinterpret_cast<ScatterTableKernel*>(this),
                                  reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                  hash, &aKey, &aValue, &functor);
    while (!inserted) {
        FUN_141dbc650(reinterpret_cast<ScatterTableBase*>(this));
        inserted = FUN_141dbb320(reinterpret_cast<ScatterTableKernel*>(this),
                                 reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                 hash, &aKey, &aValue, &functor);
    }
    return inserted;
}
}   // namespace f4m_141dbca20

// @f4 0x141dbcac0
namespace f4m_141dbcac0 {
void FUN_141dbbbf0(void* target, const void* source);

// Assigns the source to the object's member at +0x8 (FUN_141dbbbf0 plus its 32-bit value at +0x8), unless it is that
// member already.
void FUN_141dbcac0(char* object, const char* source)
{
    char* member = object + 8;
    if (source != member) {
        FUN_141dbbbf0(member, source);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
}
}   // namespace f4m_141dbcac0

// @f4 0x141dbcaf0
namespace f4m_141dbcaf0 {
void FUN_141dbbbf0(void* target, const void* source);

// Copies the source into the object's member at +0x8 (FUN_141dbbbf0 and the 32-bit value at +0x8), unless it is that
// member already.
void FUN_141dbcaf0(char* object, const char* source)
{
    char* member = object + 8;
    if (source != member) {
        FUN_141dbbbf0(member, source);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
}
}   // namespace f4m_141dbcaf0

// @f4 0x141dbcb40
namespace f4m_141dbcb40 {
class DispatchInterface141dbcb40_9c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1418e7290(uint64_t, uint32_t, uint32_t, uint32_t);

extern uint32_t DAT_145b02960;
extern uint64_t DAT_146544310;
extern uint64_t DAT_146544318;
extern uint64_t DAT_146544320;
extern uint64_t DAT_146544328;
extern uint64_t DAT_146544330;
extern uint64_t DAT_146544338;
extern uint64_t DAT_146544340;
extern uint64_t DAT_146544348;
extern uint64_t DAT_146544350;
extern uint64_t DAT_146544358;
extern uint64_t DAT_146544360;
extern uint64_t DAT_146544368;
extern uint64_t DAT_146544370;
extern uint64_t DAT_146544378;
extern uint64_t DAT_146544380;
extern uint64_t DAT_146544388;
extern uint64_t DAT_146544390;
extern uint64_t DAT_146544398;
extern uint64_t DAT_1465443a0;

void FUN_141dbcb40()
{
    const uint32_t value1 = DAT_145b02960;
    DAT_146544310 = static_cast<uint64_t>(0);
    DAT_146544318 = static_cast<uint64_t>(0);
    DAT_146544320 = static_cast<uint64_t>(0);
    DAT_146544328 = static_cast<uint64_t>(0);
    DAT_146544330 = static_cast<uint64_t>(0);
    DAT_146544338 = static_cast<uint64_t>(0);
    DAT_146544340 = static_cast<uint64_t>(0);
    DAT_146544348 = static_cast<uint64_t>(0);
    DAT_146544350 = static_cast<uint64_t>(0);
    DAT_146544358 = static_cast<uint64_t>(0);
    DAT_146544360 = static_cast<uint64_t>(0);
    DAT_146544368 = static_cast<uint64_t>(0);
    DAT_146544370 = static_cast<uint64_t>(0);
    DAT_146544378 = static_cast<uint64_t>(0);
    DAT_146544380 = static_cast<uint64_t>(0);
    DAT_146544388 = static_cast<uint64_t>(0);
    DAT_146544390 = static_cast<uint64_t>(0);
    DAT_146544398 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141dbcb40_9c*>(value21)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x8));
    if (!(callResult2 == 0)) {
        const uint64_t callResult3 = FUN_1418e7290(callResult2, 0, 0x3e8, 0);
        DAT_1465443a0 = callResult3;
        return;
    }
    DAT_1465443a0 = static_cast<uint64_t>(0);
    return;
}
}   // namespace f4m_141dbcb40

// @f4 0x141dbcc20
namespace f4m_141dbcc20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // the TLS slot of the thread's memory router
extern void* DAT_1465443a0;  // the current instance

struct Allocator_141dbcc20 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void BlockFree(void* block, int size);
};

void FUN_1418e72c0(void* object);

// Destroys the current instance DAT_1465443a0 (FUN_1418e72c0), returns its 8-byte block to the thread's heap and
// clears the pointer.
void FUN_141dbcc20()
{
    void* instance = DAT_1465443a0;
    if (instance) {
        FUN_1418e72c0(instance);
        char* router = static_cast<char*>(TlsGetValue(DAT_145b02960));
        (*reinterpret_cast<Allocator_141dbcc20**>(router + 0x58))->BlockFree(instance, 8);
    }
    DAT_1465443a0 = 0;
}
}   // namespace f4m_141dbcc20

// @f4 0x141dbcc70
namespace f4m_141dbcc70 {
extern unsigned char DAT_1465443b0[];
extern uint64_t DAT_146544310;
extern uint64_t DAT_146544318;
extern uint64_t DAT_146544340;
extern uint64_t DAT_146544348;
extern uint64_t DAT_146544370;
extern uint64_t DAT_146544378;
extern unsigned char DAT_1465443c0[];
extern unsigned char DAT_14654f3c0[];
extern unsigned char DAT_14655a3c0[];
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);
uint64_t* FUN_141dc0ea0(void*, void*);

uint64_t* FUN_141dbcc70(uint64_t* a1, int64_t a2)
{
  uint64_t u1;
  int i3;

  FUN_141b109b0(DAT_1465443b0);
  i3 = 7;
  u1 = 0xffffffffffffffff;
  if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 0) && (DAT_146544318 - DAT_146544310 < 0x100)) {
    FUN_141dc0ea0((uint8_t*)DAT_1465443c0 + (DAT_146544318 & 0xff) * 0x50, (void*)a2);
    u1 = DAT_146544318++;
    i3 = 0;
  }
  else if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 1) && (DAT_146544348 - DAT_146544340 < 0x100)) {
    FUN_141dc0ea0((uint8_t*)DAT_14654f3c0 + (DAT_146544348 & 0xff) * 0x50, (void*)a2);
    u1 = DAT_146544348++;
    i3 = 1;
  }
  else if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 2) && (DAT_146544378 - DAT_146544370 < 0x100)) {
    FUN_141dc0ea0((uint8_t*)DAT_14655a3c0 + (DAT_146544378 & 0xff) * 0x50, (void*)a2);
    u1 = DAT_146544378++;
    i3 = 2;
  }
  *a1 = (int64_t)i3 << 0x3d | u1 & 0x1fffffffffffffff;
  FUN_141b10c00(DAT_1465443b0);
  return a1;
}
}   // namespace f4m_141dbcc70

// @f4 0x141dbcde0
namespace f4m_141dbcde0 {
struct Handle_141dbcde0
{
    uint64_t value;  
};

extern uint64_t DAT_146544310;
extern uint64_t DAT_146544318;
extern uint8_t DAT_1465443c0;
extern uint64_t DAT_146544340;
extern uint64_t DAT_146544348;
extern uint8_t DAT_14654f3c0;

void FUN_141dc1060(void* entry);

bool FUN_141dbcde0(Handle_141dbcde0* handle)
{
    uint64_t value = handle->value;
    uint64_t index = value & 0x1fffffffffffffffULL;
    uint8_t type = (uint8_t)((value >> 0x3d) & 7);
    bool result = false;

    if (type == 0 && index >= DAT_146544310 && index <= DAT_146544318)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &DAT_1465443c0 + (uint64_t)low * 0x50;
        FUN_141dc1060(entry);
        result = true;
    }

    uint64_t value2 = handle->value;
    uint8_t type2 = (uint8_t)((value2 >> 0x3d) & 7);
    if (type2 == 1 && index >= DAT_146544340 && index <= DAT_146544348)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &DAT_14654f3c0 + (uint64_t)low * 0x50;
        FUN_141dc1060(entry);
        return true;
    }

    return result;
}
}   // namespace f4m_141dbcde0

// @f4 0x141dbcea0
namespace f4m_141dbcea0 {
struct hknpShape;
struct hknpCollisionResult
{
    uint8_t unk00[0x60];
};

struct bhkCollisionQueryResultHandle
{
    unsigned __int64 ullData;
};

enum bhkCollisionQueryType : uint32_t
{
    BHK_QUERY_TYPE_RAYCAST = 0,
    BHK_QUERY_TYPE_SHAPECAST = 1,
    BHK_QUERY_TYPE_CLOSEST = 2
};

struct bhkCollisionQueryResult
{
    const hknpCollisionResult* pCollisionResultA;
    uint32_t uiResultSize;
    bhkCollisionQueryType eQueryType;
};

class bhkCollisionQueryRequest
{
public:
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    uint32_t uiFilter;
    uint8_t ucUnknown44;
    uint8_t ucResultSize;
    uint16_t usUnknown46;
    uint32_t uiResultIdx;
    uint32_t uiUnknown4c;

    bhkCollisionQueryRequest& operator=(const bhkCollisionQueryRequest& arOther);
};

struct BSReadWriteLock
{
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock DAT_1465443b0;

extern unsigned __int64 DAT_146544310;
extern unsigned __int64 DAT_146544318;
extern unsigned __int64 DAT_146544320;
extern unsigned __int64 DAT_146544328;
extern unsigned __int64 DAT_146544340;
extern unsigned __int64 DAT_146544348;
extern unsigned __int64 DAT_146544350;
extern unsigned __int64 DAT_146544358;
extern unsigned __int64 DAT_146544370;
extern unsigned __int64 DAT_146544378;
extern unsigned __int64 DAT_146544380;
extern unsigned __int64 DAT_146544388;

extern bhkCollisionQueryRequest DAT_1465443c0[];
extern hknpCollisionResult DAT_1465493c0[];
extern bhkCollisionQueryRequest DAT_14654f3c0[];
extern hknpCollisionResult DAT_1465543c0[];
extern bhkCollisionQueryRequest DAT_14655a3c0[];
extern hknpCollisionResult DAT_14655f3c0[];

namespace bhkCollisionQuery
{
    enum ResultsState : uint32_t
    {
        RESULTS_NONE = 0,
        RESULTS_READY = 1,
        RESULTS_PENDING = 2,
        RESULTS_INVALID = 3
    };

    ResultsState GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                            bhkCollisionQueryResult& arResults,
                            bhkCollisionQueryRequest* apOriginalRequest);
}

typedef unsigned __int64 u64;

// src: PC_PDB_2019 0x141dbcea0
bhkCollisionQuery::ResultsState bhkCollisionQuery::GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                                                             bhkCollisionQueryResult& arResults,
                                                             bhkCollisionQueryRequest* apOriginalRequest)
{
    if (arRequestHandle.ullData != 0xFFFFFFFFFFFFFFFFui64)
    {
        ResultsState eState = RESULTS_INVALID;

        DAT_1465443b0.LockForRead();

        const u64 ullHandle = arRequestHandle.ullData;
        const u64 ullIndex = ullHandle & 0x1FFFFFFFFFFFFFFFui64;
        const int iType = static_cast<int>((ullHandle >> 61) & 7);

        u64 ullLower;
        u64 ullUpper;
        u64 ullPendingLower;
        u64 ullPendingUpper;
        const hknpCollisionResult* pResults;
        const bhkCollisionQueryRequest* pSlots;

        switch (iType)
        {
        case 0:
            ullLower = DAT_146544320;
            ullUpper = DAT_146544328;
            ullPendingLower = DAT_146544310;
            ullPendingUpper = DAT_146544318;
            pResults = DAT_1465493c0;
            pSlots = DAT_1465443c0;
            break;
        case 1:
            ullLower = DAT_146544350;
            ullUpper = DAT_146544358;
            ullPendingLower = DAT_146544340;
            ullPendingUpper = DAT_146544348;
            pResults = DAT_1465543c0;
            pSlots = DAT_14654f3c0;
            break;
        case 2:
            ullLower = DAT_146544380;
            ullUpper = DAT_146544388;
            ullPendingLower = DAT_146544370;
            ullPendingUpper = DAT_146544378;
            pResults = DAT_14655f3c0;
            pSlots = DAT_14655a3c0;
            break;
        default:
            goto done;
        }

        if (ullIndex >= ullLower && ullIndex < ullUpper)
        {
            const bhkCollisionQueryRequest& kSlot = pSlots[static_cast<uint8_t>(ullIndex)];
            if (kSlot.uiResultIdx != 0xFFFFFFFFu)
            {
                arResults.pCollisionResultA = &pResults[kSlot.uiResultIdx];
                eState = RESULTS_READY;
                arResults.uiResultSize = kSlot.ucResultSize;
                arResults.eQueryType = static_cast<bhkCollisionQueryType>(iType);
                if (apOriginalRequest)
                    *apOriginalRequest = kSlot;
            }
        }
        else if (ullIndex >= ullPendingLower && ullIndex <= ullPendingUpper)
        {
            eState = RESULTS_PENDING;
        }

    done:
        DAT_1465443b0.UnlockRead();
        return eState;
    }

    return RESULTS_NONE;
}
}   // namespace f4m_141dbcea0
