// src/f4staging/f4blk_1402e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1402e2320
namespace f4m_1402e2320 {
extern unsigned char DAT_1436e12f8[];
extern unsigned char DAT_1436e1318[];
extern unsigned char DAT_1458e2e90[];
extern unsigned char DAT_1458e2e94[];
void FUN_1400244d0(__int64, int);
void FUN_1402e28b0(__int64, __int64, int, __int64, __int64);
void FUN_141ac8110(__int64);
void FUN_141b10830(__int64, __int64, int);

void FUN_1402e2320(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1032;
    unsigned int v1033;
    __int64 v1034;
    unsigned int v1048;
    __declspec(align(16)) int v_lh2;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1066;
    unsigned int v1067;
    __int64 v_lh1;
    __int64 t13;
    int v_w_rax;
    __int64 t17;
    int t19;
    v1002 = (__int64)((__int64)(a0));
    v1003 = (__int64)((__int64)(a0) + (__int64)24);
    FUN_141ac8110((__int64)(v1003));
    v1017 = (__int64)((__int64)DAT_1458e2e90);
    v1018 = (unsigned int)((unsigned int)0);
    FUN_1400244d0((__int64)(v1017), (int)((int)(v1018)));
    v1032 = (__int64)((__int64)&v_lh2);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (__int64)(v1002);
    FUN_141b10830((__int64)(v1032), (__int64)(v1034), (int)((int)(v1033)));
    v1048 = (unsigned int)(v_lh2);
    v1049 = (__int64)((__int64)(*(__int64*)DAT_1436e1318));
    v1050 = (__int64)((__int64)&v_lh1);
    v1051 = (__int64)((__int64)&a0);
    v1052 = (__int64)((__int64)DAT_1436e12f8);
    FUN_1402e28b0((__int64)(v1052), (__int64)(v1049), (int)((int)(v1048)), (__int64)(v1051), (__int64)(v1050));
    v1066 = (unsigned int)((int)(*(int*)DAT_1458e2e94));
    v1067 = (unsigned int)(v1066 + (unsigned int)(-1));
    if (v1067 == (unsigned int)0) {
        *(int*)DAT_1458e2e90 = (int)(v1067);
        _mm_mfence();
        t13 = (__int64)((__int64)DAT_1458e2e94);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t13), (long)((int)(v1067)), (long)((int)(v1066)));
        (int)((int)(v1066)); return;
    }
    t17 = (__int64)((__int64)DAT_1458e2e94);
    t19 = (int)_InterlockedDecrement((long*)(t17));
    (int)((int)(v1066));
}
}   // namespace f4m_1402e2320

// @f4 0x1402e23e0
namespace f4m_1402e23e0 {
struct ScoredEntry
{
    uint32_t unk00, unk04, unk08;
    float score;   // 0x0c
};

// src: reasoned name (sorts the array of ScoredEntry in BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds)
// Orders the entries by rising score.
int CompareScoredEntries(const ScoredEntry& left, const ScoredEntry& right)
{
    int result = 0;
    if (left.score > right.score)
        result = 1;
    else if (left.score < right.score)
        result = -1;
    return result;
}
}   // namespace f4m_1402e23e0

// @f4 0x1402e2430
namespace f4m_1402e2430 {
// addr: 0x1402e2430
// src: reasoned from disassembly; PC_PDB_2019 0x1402e2430
// BGSAddonNode lambda call operator

class BSScrapArrayAllocator;

struct NiPoint3_1402e2430 {
    float x;
    float y;
    float z;
};

struct BSAudioManager_1402e2430;

// BSAudioManager::GetSingleton
BSAudioManager_1402e2430* FUN_141ac9a70();

// BSAudioManager::GetListenerDistanceSq
float FUN_141accf70(const BSAudioManager_1402e2430* self, const NiPoint3_1402e2430& point);

extern float DAT_142c48d60;

struct AddonRef_1402e2430;

struct AddonNode_1402e2430 {
    char pad00[0x08];
    AddonRef_1402e2430* pRef;
    char pad10[0x10];
    float fRadius;
};

struct AddonRef_1402e2430 {
    char pad00[0xa0];
    NiPoint3_1402e2430 position;
};

struct NearItem_1402e2430 {
    AddonNode_1402e2430* pNode;
    float fDistanceSq;
    float fRatio;
};

struct NearArray_1402e2430 {
    void* allocator;
    NearItem_1402e2430* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct FarArray_1402e2430 {
    void* allocator;
    AddonNode_1402e2430** data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct Lambda_1402e2430 {
    NearArray_1402e2430* pNear;
    FarArray_1402e2430* pFar;
};

int FUN_1402e2430(Lambda_1402e2430* self, void* __formal, AddonNode_1402e2430* const& arEntry)
{
    AddonRef_1402e2430* ref = arEntry->pRef;
    float distSq = FUN_141accf70(FUN_141ac9a70(), ref->position);
    AddonNode_1402e2430* node = arEntry;
    float ratio = distSq / node->fRadius;
    if (!(ratio > DAT_142c48d60)) {
        NearArray_1402e2430* arr = self->pNear;
        NearItem_1402e2430 item;
        item.pNode = node;
        item.fDistanceSq = distSq;
        item.fRatio = ratio;
        uint32_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(arr)), arr->capacity, 0x10);
        if (index != 0xffffffff) {
            NearItem_1402e2430* slot = &arr->data[index];
            if (slot != NULL) {
                *slot = item;
            }
        }
    } else {
        FarArray_1402e2430* arr = self->pFar;
        uint32_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(arr)), arr->capacity, 8);
        AddonNode_1402e2430** slot = &arr->data[index];
        if (slot != NULL) {
            *slot = node;
        }
    }
    return 1;
}
}   // namespace f4m_1402e2430

// @f4 0x1402e2520
namespace f4m_1402e2520 {
uint64_t FUN_141ac8110(uint64_t);

uint32_t FUN_1402e2520(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x24);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    FUN_141ac8110((value2 + 0x18));
    *reinterpret_cast<uint8_t*>(arg2 + 0x24) = 0;
    return 1;
}
}   // namespace f4m_1402e2520

// @f4 0x1402e2560
namespace f4m_1402e2560 {
uint64_t FUN_141ac8110(uint64_t);

uint32_t FUN_1402e2560(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x24);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_141ac8110((value2 + 0x18));
    *reinterpret_cast<uint8_t*>(arg1 + 0x24) = 0;
    return 1;
}
}   // namespace f4m_1402e2560

// @f4 0x1402e2610
namespace f4m_1402e2610 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e2610(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e2610

// @f4 0x1402e26a0
namespace f4m_1402e26a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402e26a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402e26a0

// @f4 0x1402e26c0
namespace f4m_1402e26c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402e26c0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402e26c0

// @f4 0x1402e26f0
namespace f4m_1402e26f0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

struct ScoredEntry {
    unsigned char storage[16];
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, F&, unsigned, unsigned);

typedef int ScoredOrder(const ScoredEntry&, const ScoredEntry&);

template <>
// src: PC_PDB_2019 0x1402e26f0
unsigned ArrayPartitionRecursive(BSTArray<ScoredEntry, BSScrapArrayAllocator>& arArray,
                                 ScoredOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ScoredEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ScoredEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1402e26f0

// @f4 0x1402e27e0
namespace f4m_1402e27e0 {
struct SortEntry
{
    const void* key;
    void* value;
};

struct ArrayStorage
{
    void* allocator;
    SortEntry* entries;
    uint32_t capacity;
};

struct SortableArray
{
    ArrayStorage storage;
    uint32_t size;
};

typedef int32_t (*EntryComparison)(const SortEntry* left, const SortEntry* right);

uint32_t FUN_1402e26f0(SortableArray* array, EntryComparison compare, uint32_t first, uint32_t last);

void FUN_1402e27e0(SortableArray* array, EntryComparison compare, uint32_t first, uint32_t last)
{
    while (first < last)
    {
        const uint32_t pivot = FUN_1402e26f0(array, compare, first, last);
        if (pivot > 0)
        {
            FUN_1402e27e0(array, compare, first, pivot - 1);
        }

        if (pivot >= array->size - 1)
        {
            break;
        }
        first = pivot + 1;
    }
}
}   // namespace f4m_1402e27e0

// @f4 0x1402e2870
namespace f4m_1402e2870 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1402e2870: hash a 64-bit value with the supplied seed.
uint32_t FUN_1402e2870(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402e2870

// @f4 0x1402e2890
namespace f4m_1402e2890 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1402e2890(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1402e2890

// @f4 0x1402e28b0
namespace f4m_1402e28b0 {
struct ScatterTableEntry1402e28b0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1402e28b0* next;
};

extern void FUN_1402e3700(ScatterTableEntry1402e28b0* entry);   // entry destructor

struct ScatterTable1402e28b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1402e28b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1402e28b0(ScatterTable1402e28b0* table, ScatterTableEntry1402e28b0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1402e28b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1402e28b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1402e28b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        FUN_1402e3700(entry);
                    } else {
                        FUN_1402e3700(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402e28b0

// @f4 0x1402e29f0
namespace f4m_1402e29f0 {
// addr: 0x1402e29f0
// src: reasoned names from call pattern

extern "C" void FUN_141ac8110(void* soundHandle);

struct SoundNode_1402e29f0 {
    unsigned char pad00[0x18];
    unsigned char soundHandle[0x10];
};

struct LoopingSoundEntry_1402e29f0 {
    unsigned char pad00[0x10];
    SoundNode_1402e29f0* node;
    unsigned char pad18[0x0C];
    bool playing;
};

struct EntryArray_1402e29f0 {
    void* heap;
    LoopingSoundEntry_1402e29f0** data;
    unsigned int capacity;
    unsigned int pad14;
    unsigned int size;
};

// Stops every looping sound that is still flagged as playing.
int FUN_1402e29f0(EntryArray_1402e29f0* arr) {
    LoopingSoundEntry_1402e29f0** it = arr->size == 0 ? 0 : arr->data;
    LoopingSoundEntry_1402e29f0** last = arr->size == 0 ? 0 : arr->data + arr->size;
    for (; it != last; ++it) {
        LoopingSoundEntry_1402e29f0* entry = *it;
        if (entry->playing) {
            FUN_141ac8110(entry->node->soundHandle);
            entry->playing = false;
        }
    }
    return 1;
}
}   // namespace f4m_1402e29f0

// @f4 0x1402e2ab0
namespace f4m_1402e2ab0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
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

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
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

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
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
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class BGSAddonNodeSoundHandleExtra;
namespace
{
    // src: reasoned names (only the flag at +0x24 is used here)
    struct AddonLoopingSoundEntry
    {
        char cEntryData[0x24];
        bool bActive;
    };

    // The lambda passed to ForEach: clear every entry's flag.
    struct ClearActiveFunctor
    {
        BSContainer::ForEachResult operator()(BGSAddonNodeSoundHandleExtra* const&, const BSTSmartPointer<AddonLoopingSoundEntry>& arspEntry) const
        {
            arspEntry->bActive = false;
            return BSContainer::kContinue;
        }
    };
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<AddonLoopingSoundEntry>, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<BGSAddonNodeSoundHandleExtra*>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<AddonLoopingSoundEntry>, BSTScatterTableDefaultKVStorage> >,
                                                  8> >
    LoopingSoundTable;

// BSTScatterTableBase<...>::ForEachImpl<lambda>; a lambda type cannot be named in a matching symbol,
// so the instantiation is written out here.
// src: PC_PDB_2019 0x1402e2ab0
void FUN_1402e2ab0(const LoopingSoundTable* apTable, const ClearActiveFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1402e2ab0

// @f4 0x1402e2b30
namespace f4m_1402e2b30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// The extra data that holds an addon node's sound.  src: RTTI
class BGSAddonNodeSoundHandleExtra;

namespace {
// A looping addon node sound.  src: modding community (Buffout 4 PDB, name)
struct AddonLoopingSoundEntry;
}

// A hash table: addon node sounds to looping sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AddonSoundTable {
public:
    struct Entry {
        BGSAddonNodeSoundHandleExtra* key;
        BSTSmartPointer<AddonLoopingSoundEntry> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a2bb76b9116bcde59ee56021df29dd47_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1402e2b30(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a2bb76b9116bcde59ee56021df29dd47_: the work done on each entry (its type has no name in C++).
struct Worka2bb76b9 {
    // _lambda_a2bb76b9116bcde59ee56021df29dd47_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_1402e2430(BGSAddonNodeSoundHandleExtra* key, BSTSmartPointer<AddonLoopingSoundEntry>& value);

    BSContainer::ForEachResult operator()(BGSAddonNodeSoundHandleExtra*& key, BSTSmartPointer<AddonLoopingSoundEntry>& value) { return FUN_1402e2430(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void AddonSoundTable::FUN_1402e2b30<Worka2bb76b9>(Worka2bb76b9& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402e2b30

// @f4 0x1402e2bd0
namespace f4m_1402e2bd0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1402e2bd0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1402e2bd0(HashTableHeader_1402e2bd0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402e2bd0

// @f4 0x1402e2c40
namespace f4m_1402e2c40 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void FUN_1402e2c40(int64_t a1,vfunc_t *a2,char a3);
class MemoryManager {
    friend void FUN_1402e2c40(int64_t a1,vfunc_t *a2,char a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline uint32_t decref_21(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void FUN_1402e2c40(int64_t a1,vfunc_t *a2,char a3)
{
    int64_t *v1;
    int *v2;
    int64_t *v3;
    uint8_t *v4;
    int v5;
    int64_t v6;

    v6 = *(int64_t *)(a1 + 0x20);
    if (v6 != 0) {
        v5 = *(int *)(a1 + 4);
        while (v5 != 0) {
            v5 = v5 + -1;
            if (*(int64_t *)(v6 + 0x10) != 0) {
                ((void (*)(int64_t, int64_t))(a2))(v6,v6 + 8);
                v2 = *(int **)(v6 + 8);
                *(uint64_t *)(v6 + 0x10) = 0;
                if (v2 != (int *)0x0) {
                    if (_InterlockedDecrement((long *)&*v2) == 0) {
                        v3 = *(int64_t **)(v2 + 2);
                        if (v3 != (int64_t *)0x0) {
                            v1 = v3 + 1;
                            decref_21(v1, v3);
                        }
                        if (DAT_1438cce00 != 2) {
                            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                        }
                        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)(v2)), false);
                    }
                }
            }
            v6 = v6 + 0x18;
        }
        if (a3 != '\0') {
            v4 = *(uint8_t **)(a1 + 0x20);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v4), false);
            *(uint32_t *)(a1 + 4) = 0;
            *(uint64_t *)(a1 + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(a1 + 4) = 0;
    }
    *(uint32_t *)(a1 + 8) = *(uint32_t *)(a1 + 4);
    *(uint32_t *)(a1 + 0xc) = *(uint32_t *)(a1 + 4);
    return;
}
}   // namespace f4m_1402e2c40

// @f4 0x1402e2d50
namespace f4m_1402e2d50 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1402e26f0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1402e27e0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1402e2d50(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1402e26f0(list, context, 0, last);
            if (pivot != 0)
                FUN_1402e27e0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1402e27e0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1402e2d50

// @f4 0x1402e2dd0
namespace f4m_1402e2dd0 {
struct InnerNi_1402e2dd0 {
    virtual ~InnerNi_1402e2dd0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct RefObj_1402e2dd0 {
    volatile long refCount;
    uint32_t unk04;
    InnerNi_1402e2dd0* inner;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
}

struct SmartPtr_1402e2dd0 {
    RefObj_1402e2dd0* ptr;

    __forceinline SmartPtr_1402e2dd0& operator=(const SmartPtr_1402e2dd0& other) {
        RefObj_1402e2dd0* old = ptr;
        RefObj_1402e2dd0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                InnerNi_1402e2dd0* in = old->inner;
                if (in && _InterlockedDecrement(&in->refCount) == 0) {
                    in->DeleteThis();
                }
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1402e2dd0(const SmartPtr_1402e2dd0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1402e2dd0 {
    uint64_t key;
    SmartPtr_1402e2dd0 value;
    ScatterEntry_1402e2dd0* next;
    ScatterEntry_1402e2dd0(const uint64_t& newKey, const SmartPtr_1402e2dd0& newValue, ScatterEntry_1402e2dd0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402e2dd0;
extern ScatterEntry_1402e2dd0* FUN_1402e4070(ScatterTable_1402e2dd0* table, ScatterEntry_1402e2dd0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402e2dd0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402e2dd0* sentinel;
    bool SetAt(ScatterEntry_1402e2dd0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1402e2dd0* value);
};

// src: PC_PDB_2019 0x1402e2dd0
bool ScatterTable_1402e2dd0::SetAt(ScatterEntry_1402e2dd0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1402e2dd0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402e2dd0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402e2dd0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402e2dd0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1402e2dd0* freeEntry = FUN_1402e4070(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1402e2dd0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402e2dd0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402e2dd0), entry, sizeof(ScatterEntry_1402e2dd0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402e2dd0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402e2dd0

// @f4 0x1402e2fd0
namespace f4m_1402e2fd0 {
struct SharedValue;

struct ValuePointer
{
    SharedValue* value;
};

struct Bucket
{
    uint64_t key;
    ValuePointer value;
    Bucket* next;
};

struct ValueMap
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    Bucket* chainEnd;
    void* allocator;
    Bucket* buckets;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1402e2dd0(ValueMap* map, Bucket* buckets, uint32_t hash, const uint64_t& key,
                   const ValuePointer& value, bool* inserted);
void FUN_1402e43f0(ValueMap* map);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

void FUN_1402e2fd0(ValueMap* map, const uint64_t& key, const ValuePointer& value, bool* inserted)
{
    const uint32_t hash = HashKey(key);
    while (!FUN_1402e2dd0(map, map->buckets, hash, key, value, inserted))
        FUN_1402e43f0(map);
}
}   // namespace f4m_1402e2fd0
