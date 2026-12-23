// src/f4staging/f4blk_1412e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1412e7050
namespace f4m_1412e7050 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    unsigned char mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ac90(void*, void*);
void* FUN_14008b620(void*, void*);
void* FUN_140097c20(void*, void*, void*);

int FUN_1412e7050(Object* apArg1, void* apArg2)
{
    int tmp;
    Object3* tmp2;
    int tmp3;
    void* result = FUN_14008b620(apArg2, &tmp);
    tmp2 = 0;
    FUN_14000ac90(result, &tmp2);
    Object4* value6 = (Object4*)tmp2;
    if (tmp2 != 0 && tmp2->m14 == apArg1->m0->m14)
    {
        tmp3 = 0;
        void* value4 = tmp2;
        FUN_140097c20(apArg2, &apArg1->mc, &tmp3);
        apArg1->m8 = 0;
        value6 = (Object4*)value4;
    }
    int value11 = apArg1->m8;
    if (value6 != 0)
    {
        Object5* sub = (Object5*)&value6->m20;
        int value8 = apArg1->m8;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value8;
    }
    return value11;
}
}   // namespace f4m_1412e7050

// @f4 0x1412e70f0
namespace f4m_1412e70f0 {
uint8_t FUN_1412e5180(char*);
uint8_t FUN_1412e4f60(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412e70f0(char* arg0, char* arg1, uint8_t arg2, char* arg3)
{
    if (arg2 != 0) {
        uint8_t result2 = FUN_1412e4f60(arg1);
        *reinterpret_cast<uint8_t*>(arg3) = result2;
        return 1;
    }
    uint8_t result1 = FUN_1412e5180(arg1);
    *reinterpret_cast<uint8_t*>(arg3) = result1;
    return 1;
}
}   // namespace f4m_1412e70f0

// @f4 0x1412e7130
namespace f4m_1412e7130 {
// GameScript::(anonymous namespace)::MergeHandlePromoteFunctor::operator() (0x1412e7130): merges one handle's
// persistence wish into the promoted-handle map. A handle already there with a different wish is dropped; a new
// handle is added with its wish.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // Copies the key's value out; false if the key is not there.
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pEntry = FindImpl(pEntries, uiHash, kKey);
        bool bFound = pEntry != 0;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    // Removes the key if it is there.
    __forceinline bool Remove(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        if (!pEntries)
            return false;
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return false;
        entry_type* pPrev = 0;
        do
        {
            if (pEntry->kKey == kKey)
                goto found;
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return false;
    found:
        entry_type* pNext = pEntry->pNext;
        if (pNext == pSentinel)
        {
            if (pPrev)
                pPrev->pNext = pSentinel;
            pEntry->pNext = 0;
        }
        else
        {
            pEntry->pNext = 0;
            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
            pNext->pNext = 0;
        }
        ++uiFree;
        return true;
    }

protected:
    entry_type* FindImpl(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

private:
    void Rehash();

    friend class BSTScatterTableKernel<Traits>;

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) const {}
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    // Stores the value under the key; false when the table must grow first.
    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor);

    // Stores the value under the key, growing the table until it fits.
    __forceinline void Insert(const key_type& arKey, const value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = arKey;
        pBucket->kValue = arValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == arKey)
        {
            pEntry->kValue = arValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = arKey;
        pFree->kValue = arValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = arKey;
        pBucket->kValue = arValue;
    }
    return true;
}


struct BSTDefaultScatterTable;

template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace GameScript
{
    namespace
    {
        // Merges each handle's persistence wish into the promoted-handle map.
        struct MergeHandlePromoteFunctor
        {
            BSContainer::ForEachResult operator()(unsigned __int64 akHandle, bool abOldWantedPersist);

            BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable>* pPromotedHandles;
        };
    }
}

// src: PC_PDB_2019 0x1412e7130
BSContainer::ForEachResult GameScript::MergeHandlePromoteFunctor::operator()(unsigned __int64 akHandle, bool abOldWantedPersist)
{
    bool bWantedPersist;
    if (pPromotedHandles->GetValue(akHandle, bWantedPersist))
    {
        if (bWantedPersist != abOldWantedPersist)
            pPromotedHandles->Remove(akHandle);
    }
    else
    {
        pPromotedHandles->Insert(akHandle, abOldWantedPersist);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1412e7130

// @f4 0x1412e7320
namespace f4m_1412e7320 {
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

void* FUN_1412e7320(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_1412e7320

// @f4 0x1412e7370
namespace f4m_1412e7370 {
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

void* FUN_1412e7370(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412e7370

// @f4 0x1412e73c0
namespace f4m_1412e73c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426edab0(void*, int);

void* FUN_1412e73c0(void* apArg1, int apArg2)
{
    FUN_1426edab0(apArg1, apArg2);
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
}   // namespace f4m_1412e73c0

// @f4 0x1412e7420
namespace f4m_1412e7420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426edab0(void*, int);

void* FUN_1412e7420(void* apArg1, int apArg2)
{
    FUN_1426edab0(apArg1, apArg2);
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
}   // namespace f4m_1412e7420

// @f4 0x1412e7480
namespace f4m_1412e7480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426edab0(void*, int);

void* FUN_1412e7480(void* apArg1, int apArg2)
{
    FUN_1426edab0(apArg1, apArg2);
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
}   // namespace f4m_1412e7480

// @f4 0x1412e74e0
namespace f4m_1412e74e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426edab0(void*, int);

void* FUN_1412e74e0(void* apArg1, int apArg2)
{
    FUN_1426edab0(apArg1, apArg2);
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
}   // namespace f4m_1412e74e0

// @f4 0x1412e7540
namespace f4m_1412e7540 {
// An object with an intrusive reference count at +4.
struct CountedObject_1412e7540 {
    uint32_t m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct CountedPointer_1412e7540 {
    CountedObject_1412e7540* m_object;

    CountedPointer_1412e7540(const CountedPointer_1412e7540& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A BSTArray of such smart pointers on the heap allocator.
struct CountedPointerArray_1412e7540 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t FUN_1412e7540(const CountedPointer_1412e7540& a_item);
};

// Appends a copy of a_item (taking a reference); returns its index, or -1 when the array could not grow.
uint32_t CountedPointerArray_1412e7540::FUN_1412e7540(const CountedPointer_1412e7540& a_item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer_1412e7540));
    if (index != 0xFFFFFFFF)
        new (static_cast<CountedPointer_1412e7540*>(allocator.data) + index) CountedPointer_1412e7540(a_item);
    return index;
}
}   // namespace f4m_1412e7540

// @f4 0x1412e75b0
namespace f4m_1412e75b0 {
struct BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412e75b0

// @f4 0x1412e75f0
namespace f4m_1412e75f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412e75f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412e75f0

// @f4 0x1412e7640
namespace f4m_1412e7640 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412e7640(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412e7640

// @f4 0x1412e7810
namespace f4m_1412e7810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412e7810(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412e7810

// @f4 0x1412e7850
namespace f4m_1412e7850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412e7850(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412e7850

// @f4 0x1412e7900
namespace f4m_1412e7900 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1412e7900(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1412e7900(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412e7900

// @f4 0x1412e7960
namespace f4m_1412e7960 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1412e7960(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1412e7960(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412e7960

// @f4 0x1412e79c0
namespace f4m_1412e79c0 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_1412e79c0(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1412e79c0

// @f4 0x1412e7a60
namespace f4m_1412e7a60 {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool FUN_1412e7a60(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::FUN_1412e7a60(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1412e7a60

// @f4 0x1412e7b20
namespace f4m_1412e7b20 {
// BSTScatterTableEntry<unsigned___int64, uint>: one slot of the hash table.
struct UInt64UintEntry {
    uint64_t key;
    uint32_t value;
    UInt64UintEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values uint: the counts of a hash table.
struct UInt64UintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64UintEntry* GetNewEntry(UInt64UintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64UintEntry* UInt64UintEntryKernel::GetNewEntry(UInt64UintEntry* entries)
{
    UInt64UintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412e7b20

// @f4 0x1412e7b80
namespace f4m_1412e7b80 {
// BSTScatterTableEntry<unsigned___int64, bool>: one slot of the hash table.
struct UInt64BoolEntry {
    uint64_t key;
    bool value;
    UInt64BoolEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values bool: the counts of a hash table.
struct UInt64BoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BoolEntry* GetNewEntry(UInt64BoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BoolEntry* UInt64BoolEntryKernel::GetNewEntry(UInt64BoolEntry* entries)
{
    UInt64BoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412e7b80

// @f4 0x1412e7cf0
namespace f4m_1412e7cf0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_1412e7cf0(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1412e7cf0

// @f4 0x1412e7d20
namespace f4m_1412e7d20 {
// Does nothing (an empty override or callback).
void FUN_1412e7d20()
{
}
}   // namespace f4m_1412e7d20

// @f4 0x1412e7d30
namespace f4m_1412e7d30 {
// Does nothing (an empty override or callback).
void FUN_1412e7d30()
{
}
}   // namespace f4m_1412e7d30

// @f4 0x1412e7d40
namespace f4m_1412e7d40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1412e7d40(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1412e7d40

// @f4 0x1412e7d50
namespace f4m_1412e7d50 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int FUN_1412e7d50(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_1412e7d50

// @f4 0x1412e7d60
namespace f4m_1412e7d60 {
__int64 FUN_1412e7d60(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1412e7d60

// @f4 0x1412e7d70
namespace f4m_1412e7d70 {
__int64 FUN_1412e7d70(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1412e7d70

// @f4 0x1412e7d80
namespace f4m_1412e7d80 {
void* FUN_1412e7d80(void* value)
{
    return value;
}
}   // namespace f4m_1412e7d80

// @f4 0x1412e7d90
namespace f4m_1412e7d90 {
void* FUN_1412e7d90(void* value)
{
    return value;
}
}   // namespace f4m_1412e7d90

// @f4 0x1412e7da0
namespace f4m_1412e7da0 {
void* FUN_1412e7da0(void* value)
{
    return value;
}
}   // namespace f4m_1412e7da0

// @f4 0x1412e7db0
namespace f4m_1412e7db0 {
void* FUN_1412e7db0(void* value)
{
    return value;
}
}   // namespace f4m_1412e7db0

// @f4 0x1412e7dc0
namespace f4m_1412e7dc0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1412e7dc0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1412e7dc0

// @f4 0x1412e7dd0
namespace f4m_1412e7dd0 {
struct Record_1412e7dd0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1412e7dd0(const Record_1412e7dd0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412e7dd0

// @f4 0x1412e7de0
namespace f4m_1412e7de0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
};

unsigned int FUN_1412e7de0(UnkObject* self) {
    return self->unk26;
}
}   // namespace f4m_1412e7de0

// @f4 0x1412e7df0
namespace f4m_1412e7df0 {
extern char DAT_14380b2ac;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1412e7df0() const;
};

const void* BGSProcedureRangeExecState::FUN_1412e7df0() const
{
    return &DAT_14380b2ac;
}
}   // namespace f4m_1412e7df0

// @f4 0x1412e7e00
namespace f4m_1412e7e00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412e7e00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e00

// @f4 0x1412e7e10
namespace f4m_1412e7e10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412e7e10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e10

// @f4 0x1412e7e20
namespace f4m_1412e7e20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412e7e20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e20

// @f4 0x1412e7e30
namespace f4m_1412e7e30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412e7e30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e30

// @f4 0x1412e7e40
namespace f4m_1412e7e40 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1412e8400(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1412e7e40(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1412e8400(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412e7e40

// @f4 0x1412e7f50
namespace f4m_1412e7f50 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1412e8550(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1412e7f50(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1412e8550(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412e7f50
