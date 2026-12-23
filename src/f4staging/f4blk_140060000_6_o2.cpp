// src/f4staging/f4blk_140060000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1400661b0
namespace f4m_1400661b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400661b0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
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
}   // namespace f4m_1400661b0

// @f4 0x140066200
namespace f4m_140066200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140066200(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140066200

// @f4 0x140066250
namespace f4m_140066250 {
// addr: 0x140066250
// src: RTTI, PC_PDB_2019 0x140066250


// hknpAllHitsCollector scalar deleting destructor: resets the early out fraction, releases the hit array,
// restores the base vtable, then optionally frees the object from the thread's Havok heap.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;     // hkMemoryRouter TLS index
extern void* DAT_142c4cec8[];      // hknpAllHitsCollector vftable
extern void* DAT_142c4a7c0[];      // hkBaseObject vftable
extern __m128 DAT_143828670;       // early out fraction reset value

struct hkMemoryAllocator_140066250
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void blockFree(void* p, int numBytes);
    virtual void Unk03();
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter_140066250
{
    uint8_t unk00[0x58];
    hkMemoryAllocator_140066250* heap;
};

extern uint8_t DAT_14382a4d0[];   // hkContainerHeapAllocator allocator

struct hknpCollisionResult_140066250
{
    uint8_t unk00[0x60];
};

struct hkArray_140066250
{
    hknpCollisionResult_140066250* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        for (int i = size - 1; i >= 0; --i)
            data[i].~hknpCollisionResult_140066250();
        size = 0;
    }

    void releaseMemory()
    {
        if (capacityAndFlags >= 0)
            ((hkMemoryAllocator_140066250*)DAT_14382a4d0)->bufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(hknpCollisionResult_140066250));
    }
};

struct hknpAllHitsCollector_140066250
{
    void* vftable;
    uint8_t unk08[0x10 - 0x08];
    __m128 earlyOutHitFraction;
    hkArray_140066250 hits;
    uint8_t unk30[0x3f0 - 0x30];

    void reset()
    {
        earlyOutHitFraction = DAT_143828670;
        hits.clear();
    }

    hknpAllHitsCollector_140066250* FUN_140066250(uint32_t flags);
};

hknpAllHitsCollector_140066250* hknpAllHitsCollector_140066250::FUN_140066250(uint32_t flags)
{
    vftable = DAT_142c4cec8;
    reset();
    hits.releaseMemory();
    hits.data = 0;
    hits.capacityAndFlags = (int32_t)0x80000000;
    vftable = DAT_142c4a7c0;

    if (flags & 1)
    {
        hkMemoryRouter_140066250* router = (hkMemoryRouter_140066250*)TlsGetValue(DAT_145b02960);
        router->heap->blockFree(this, 0x3f0);
    }

    return this;
}
}   // namespace f4m_140066250

// @f4 0x1400662f0
namespace f4m_1400662f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

// src: PC_PDB_2019 0x1400662f0
hkObj* target_1400662f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1400662f0

// @f4 0x140066350
namespace f4m_140066350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_140066350(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_140066350

// @f4 0x1400663b0
namespace f4m_1400663b0 {
// addr: 0x1400663b0
// src: RTTI


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;
extern void* DAT_142c4a7c0[];

struct MemoryAllocator_1400663b0
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void BlockFree(void* p, int numBytes);
};

struct MemoryRouter_1400663b0
{
    uint8_t unk00[0x58];
    MemoryAllocator_1400663b0* heap;
};

struct BaseObject_1400663b0
{
    void* vftable;
};

BaseObject_1400663b0* FUN_1400663b0(BaseObject_1400663b0* object, uint32_t flags)
{
    object->vftable = DAT_142c4a7c0;

    if (flags & 1)
    {
        MemoryRouter_1400663b0* router = (MemoryRouter_1400663b0*)TlsGetValue(DAT_145b02960);
        router->heap->BlockFree(object, 0x30);
    }

    return object;
}
}   // namespace f4m_1400663b0

// @f4 0x140066410
namespace f4m_140066410 {
void FUN_140066410(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  memcpy_s((void *)(argument1), (size_t)(8), (const void *)(argument2 + (uint64_t)argument3 * 8), (size_t)(8));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 0x30 + (uint64_t)(argument3 + 1) * 8);
  return;
}
}   // namespace f4m_140066410

// @f4 0x140066460
namespace f4m_140066460 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_140066460(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0efd0((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_140066460

// @f4 0x1400664b0
namespace f4m_1400664b0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_1400664b0(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0efd0((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 << 4), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_1400664b0

// @f4 0x140066540
namespace f4m_140066540 {
// addr: 0x140066540
// src: reasoned; PC_PDB_2019 0x140066540 (BSTBTreePolicy ClearImpl, param abFreeMemory, local functor)

struct Node_140066540
{
    char pad[0x30];
    Node_140066540* pNext;               // +0x30
};

struct NoOpFunctor_140066540
{
};

struct Policy_140066540
{
    void* pad0;                // +0x00
    unsigned int uiSize;       // +0x08
    Node_140066540* pRoot;               // +0x10
    Node_140066540* pFreeList;           // +0x18
};

extern "C" void FUN_140063590(Policy_140066540* self, Node_140066540** appNode, NoOpFunctor_140066540& arFunctor, bool abFreeMemory);
extern "C" void FUN_141b138c0(const Policy_140066540* self, void* apMem);

void FUN_140066540(Policy_140066540* self, bool abFreeMemory)
{
    NoOpFunctor_140066540 functor;
    FUN_140063590(self, &self->pRoot, functor, abFreeMemory);
    if (abFreeMemory) {
        Node_140066540* pNode = self->pFreeList;
        while (pNode) {
            Node_140066540* pDead = pNode;
            pNode = pNode->pNext;
            FUN_141b138c0(self, pDead);
        }
    }
    self->uiSize = 0;
}
}   // namespace f4m_140066540

// @f4 0x140066600
namespace f4m_140066600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140066600(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140066600

// @f4 0x140066640
namespace f4m_140066640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140066640(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140066640

// @f4 0x140066680
namespace f4m_140066680 {
extern "C" void FUN_141b138c0(void*, void*);
void FUN_140066680(void* self, void* other, bool freeMem) {

    if (freeMem) {
        FUN_141b138c0(self, other);
        *(int*)((char*)self + 0xc) -= 6;
        return;
    }
    void* n = *(void**)((char*)self + 0x18);
    *(unsigned int*)((char*)other + 0x68) = 0;
    *(void**)((char*)other + 0x30) = n;
    *(void**)((char*)self + 0x18) = other;
}
}   // namespace f4m_140066680

// @f4 0x140066750
namespace f4m_140066750 {
// src: PC_PDB_2019 0x140066750
// Shared/Havok/HeightFieldCaster.cpp
// Bucket-chain lookup in the scatter-table kernel.

class TESObjectCELL;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int Size>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, Key const& aKey) const;

    unsigned int m_unk00;      // +0x00
    unsigned int m_uiMask;     // +0x04
    unsigned int m_unk08;      // +0x08
    unsigned int m_unk0C;      // +0x0C
    const Entry* m_pSentinel;  // +0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> HeightFieldEntry;

typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<int>,
                              BSTScatterTableHeapAllocator<HeightFieldEntry>, 8>
    HeightFieldTraits;

typedef BSTScatterTableKernel<HeightFieldTraits> HeightFieldKernel;

template <>
const HeightFieldKernel::Entry* HeightFieldKernel::GetAt(
    const Entry* apTable, unsigned int aHashValue, int const& aKey) const
{
    const Entry* pResult = nullptr;
    const Entry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
    if (pEntry && pEntry->next)
    {
        do
        {
            if (pEntry->key == aKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != m_pSentinel);
    }
    return pResult;
}
}   // namespace f4m_140066750

// @f4 0x140066800
namespace f4m_140066800 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140066800(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140066800

// @f4 0x140066890
namespace f4m_140066890 {
// src: PC_PDB_2019 0x140066890

class TESObjectCELL;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    const TESObjectCELL* key;   // +0x00
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, const TESObjectCELL* const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->key;
    return result;
}
}   // namespace f4m_140066890

// @f4 0x140066950
namespace f4m_140066950 {
// addr: 0x140066950
// src: PC_PDB_2019 0x140066950
// src: public symbol name, PC_PDB_2019 0x140066950

// TESWorldSpace::GetCellFromKey

// per-thread flag at .tls + 0x6f9
extern __declspec(thread) unsigned char DAT_146a8c6f9;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned int auiKey, unsigned int auiSeed);
}

// TESObjectCELL
struct TESObjectCELL_140066950
{
    unsigned char pad00[0x10];
    unsigned int iFormFlags;  // +0x10
};

struct CellMapEntry_140066950
{
    int iKey;                               // +0x00
    unsigned char pad04[4];                 // +0x04
    TESObjectCELL_140066950* pValue;        // +0x08
    CellMapEntry_140066950* pNext;          // +0x10
};

struct CellMap_140066950
{
    unsigned char pad00[0x0c];
    unsigned int uiCapacity;                // +0x0c
    unsigned char pad10[0x08];
    CellMapEntry_140066950* pSentinel;      // +0x18
    unsigned char pad20[0x08];
    CellMapEntry_140066950* pEntries;       // +0x28
};

struct CellMapIterator_140066950
{
    CellMapEntry_140066950* pEntry;
};

// TESWorldSpace
struct TESWorldSpace_140066950
{
    unsigned char pad00[0x40];
    CellMap_140066950 kCellMap;  // +0x40

    TESObjectCELL_140066950* FUN_140066950(unsigned int auiKey) const;
};

inline bool TestBit_140066950(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

inline CellMapIterator_140066950 MakeIterator_140066950(CellMapEntry_140066950* apEntry)
{
    CellMapIterator_140066950 kIt = { apEntry };
    return kIt;
}

inline CellMapIterator_140066950 Find_140066950(const CellMap_140066950& arMap, const unsigned int& auiKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    CellMapEntry_140066950* pEntry = arMap.pEntries;
    if (pEntry == nullptr)
        return MakeIterator_140066950(nullptr);
    pEntry = &pEntry[uiHash & (arMap.uiCapacity - 1)];
    if (pEntry == nullptr || pEntry->pNext == nullptr)
        return MakeIterator_140066950(nullptr);
    do
    {
        if (pEntry->iKey == static_cast<int>(auiKey))
            return MakeIterator_140066950(pEntry);
        pEntry = pEntry->pNext;
    } while (pEntry != nullptr && pEntry != arMap.pSentinel);
    return MakeIterator_140066950(nullptr);
}

inline bool GetAt_140066950(const CellMap_140066950& arMap, unsigned int auiKey, TESObjectCELL_140066950*& arpValue)
{
    CellMapIterator_140066950 kIt = Find_140066950(arMap, auiKey);
    if (kIt.pEntry == nullptr)
        return false;
    arpValue = kIt.pEntry->pValue;
    return true;
}

TESObjectCELL_140066950* TESWorldSpace_140066950::FUN_140066950(unsigned int auiKey) const
{
    TESObjectCELL_140066950* pCell = nullptr;
    GetAt_140066950(kCellMap, auiKey, pCell);
    if (pCell != nullptr && !TestBit_140066950(pCell->iFormFlags, 3) && DAT_146a8c6f9 == 0)
        pCell = nullptr;
    return pCell;
}
}   // namespace f4m_140066950

// @f4 0x140066a30
namespace f4m_140066a30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140076fb0 { uint64_t key; ScatterEntry_140076fb0* next; };

struct ScatterTable_140076fb0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140076fb0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140076fb0* entries;

    __forceinline ScatterEntry_140076fb0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140076fb0* result = 0;
        if (entries) {
            ScatterEntry_140076fb0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140076fb0 {
    uint8_t pad0[0x8];
    ScatterTable_140076fb0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140076fb0_140066a30(Owner_140076fb0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140066a30

// @f4 0x140066ae0
namespace f4m_140066ae0 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* FUN_140066ae0(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_140066ae0(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140066ae0

// @f4 0x140066b40
namespace f4m_140066b40 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* FUN_140066b40(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_140066b40(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140066b40

// @f4 0x140066b90
namespace f4m_140066b90 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_140066b90(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_140066b90

// @f4 0x140066ba0
namespace f4m_140066ba0 {
// src: PC_PDB_2019 0x140066ba0

// The CRC helper the hash policies use is not part of the shared headers.
namespace BSCRC32
{

// Folds one value into a running CRC.
void GenerateCRC(unsigned int& auiResult, unsigned int auiData, unsigned int auiSeed);

}  // namespace BSCRC32

// The default hash policy of the scatter table: it hashes a key with the game's CRC.
template <class T>
class BSTScatterTableDefaultHashPolicy
{
public:
    unsigned int Hash(const T& aKey) const;
};

template <class T>
unsigned int BSTScatterTableDefaultHashPolicy<T>::Hash(const T& aKey) const
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    return uiHash;
}

template class BSTScatterTableDefaultHashPolicy<int>;
}   // namespace f4m_140066ba0

// @f4 0x140066bc0
namespace f4m_140066bc0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_140066bc0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140066bc0

// @f4 0x140066be0
namespace f4m_140066be0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_140066be0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140066be0

// @f4 0x140066cf0
namespace f4m_140066cf0 {
void FUN_140066cf0(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)
{
  int64_t value1;

  if (argument5 != 0) {
    value1 = (uint64_t)argument5 << 3;
    memcpy_s((void *)(argument1 + (uint64_t)argument2 * 8), (size_t)(value1), (const void *)(argument3 + (argument4 & 0xffffffff) * 8), (size_t)(value1));
    memcpy_s((void *)(argument1 + ((uint64_t)argument2 + 7) * 8), (size_t)(value1), (const void *)(argument3 + ((argument4 & 0xffffffff) + 7) * 8), (size_t)(value1));
  }
  return;
}
}   // namespace f4m_140066cf0

// @f4 0x140066d70
namespace f4m_140066d70 {
struct BSTObjectArenaScrapAlloc {
    void* Allocate(uint32_t auiSize) const;
    uint64_t unk00;
};
class TESObjectREFR;
template <class T> class BSTScrapSet { public: struct Entry { T key; }; };
template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy : public A {
public:
    struct Node {
        uint64_t keys[6];
        Node* pChildren[7];   // 30
        uint32_t uiCount;     // 68
        uint32_t pad6c;
        uint64_t unk70, unk78;
    };
private:
    Node* NewNode();
public:
    uint32_t unk08;
    uint32_t uiAllocatedQwords;   // 0c
    uint64_t unk10;
    Node* pFreeNodes;             // 18
};
typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> RefTreePolicy;

// src: PC_PDB_2019 0x140066d70
template <>
RefTreePolicy::Node* RefTreePolicy::NewNode() {
    Node* pNode = pFreeNodes;
    if (pNode) {
        pFreeNodes = pNode->pChildren[0];
    } else {
        pNode = static_cast<Node*>(Allocate(sizeof(Node)));
        uiAllocatedQwords += 6;
    }
    pNode->pChildren[0] = 0;
    pNode->uiCount = 0;
    return pNode;
}
}   // namespace f4m_140066d70

// @f4 0x140066dc0
namespace f4m_140066dc0 {
class TESObjectCELL;

struct CellSetKernel
{
    static void FUN_140066dc0(const TESObjectCELL* const& __formal, const TESObjectCELL* const& __formal2);
};

void CellSetKernel::FUN_140066dc0(const TESObjectCELL* const&, const TESObjectCELL* const&)
{
}
}   // namespace f4m_140066dc0

// @f4 0x140066dd0
namespace f4m_140066dd0 {
struct Obj_140066dd0
{
    char pad[64];
    float f;
    float FUN_140066dd0();
};

float Obj_140066dd0::FUN_140066dd0()
{
    return f;
}
}   // namespace f4m_140066dd0

// @f4 0x140066de0
namespace f4m_140066de0 {
extern "C" void FUN_140066df0(void* self);
// src: PC_PDB_2019 0x140066de0
void FUN_140066de0(void* self) { FUN_140066df0(self); }
}   // namespace f4m_140066de0

// @f4 0x140066df0
namespace f4m_140066df0 {
// addr: 0x140066df0
// src: reasoned PC_PDB_2019 0x140066df0
bool FUN_140066df0(const uint8_t* self, const uint64_t* key)
{
    const uint8_t* node = *(const uint8_t* const*)(self + 0x10);
    bool result = false;
    if (node) {
        bool found = false;
        do {
        uint32_t n = *(const uint32_t*)(node + 0x68);
        uint32_t lo = 0, hi = n;
        while (lo < hi) {
            uint32_t mid = (lo + hi) >> 1;
            if (*key <= ((const uint64_t*)node)[mid]) hi = mid;
            else lo = mid + 1;
        }
        if (hi < n && ((const uint64_t*)node)[hi] == *key) { found = true; break; }
        node = *(const uint8_t* const*)(node + 0x30 + (uint64_t)hi * 8);
        } while (node);
        result = found;
    }
    return result;
}
}   // namespace f4m_140066df0

// @f4 0x140066fa0
namespace f4m_140066fa0 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectREFR;

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    T* object;
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage> RefrEntry;
typedef BSTScatterTableTraits<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESObjectREFR*>, BSTScatterTableHeapAllocator<RefrEntry>, 8> RefrTraits;

// src: PC_PDB_2019 0x140066fa0
template void BSTScatterTableBase<RefrTraits>::Rehash();
}   // namespace f4m_140066fa0
