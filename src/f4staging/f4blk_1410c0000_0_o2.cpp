// src/f4staging/f4blk_1410c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include <atomic>
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x1410c0000
namespace f4m_1410c0000 {
struct Holder_14058ae00 {
    uint8_t unk00[0x30];
    uint64_t* data;
    uint32_t capacity;
    uint32_t unk3C;
    BSTArrayBase base;
};

void FUN_1410c0000(Holder_14058ae00* obj, uint64_t val) {
    uint32_t size = obj->base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (obj->data[i] == val) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        if (size == 1) {
            if (obj->data) {
                obj->base.size = 0;
            }
        } else {
            obj->base.MoveItems(obj->data, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(uint64_t));
            obj->base.size--;
        }
    }
}
}   // namespace f4m_1410c0000

// @f4 0x1410c0090
namespace f4m_1410c0090 {
class CombatBehaviorThread {
public:
    unsigned __int64 unk0;
    unsigned __int64 unk8;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned int Flags;
    unsigned int uiThreadID;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return static_cast<T*>(data); }
    T& operator[](unsigned int index) const { return begin()[index]; }
};

class CombatBehaviorController {
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    void* pCombatController;
    unsigned int uiNextThreadID;
    CombatBehaviorThread* GetThread(unsigned int auiThreadID) const;
};

// src: PC_PDB_2019 0x1410c0090
CombatBehaviorThread* CombatBehaviorController::GetThread(unsigned int auiThreadID) const {
    CombatBehaviorThread* found = 0;
    for (unsigned int index = 0; index < ThreadArray.size; ++index) {
        if (ThreadArray[index]->uiThreadID == auiThreadID) {
            found = ThreadArray[index];
            break;
        }
    }
    return found;
}
}   // namespace f4m_1410c0090

// @f4 0x1410c0210
namespace f4m_1410c0210 {
// src: PC_PDB_2019 0x1410c0210
// Game/AI/Combat/CombatBehaviorController.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
    unsigned int QSize() const { return this->size; }
    bool QEmpty() const { return this->size == 0; }
    T& GetLast() const { return (*this)[this->size - 1]; }
};

class CombatBehaviorThread;
class CombatController;
class CombatBehaviorController;

class CombatBehaviorResource : public NiRefObject
{
public:
    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;
};

class CombatBehaviorController
{
public:
    unsigned int GetResourcePriority(const BSFixedString& arResourceID) const;

    BSTHashMap<BSFixedString, CombatBehaviorResource*, BSTDefaultScatterTable> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    unsigned int uiNextThreadID;
};

unsigned int CombatBehaviorController::GetResourcePriority(const BSFixedString& arResourceID) const
{
    unsigned int uiPriority = 0;
    CombatBehaviorResource* pResource;
    if (ResourceMap.GetValue(arResourceID, pResource) && !pResource->ThreadArray.QEmpty())
        uiPriority = pResource->ThreadArray.GetLast().first;
    return uiPriority;
}
}   // namespace f4m_1410c0210

// @f4 0x1410c02c0
namespace f4m_1410c02c0 {
// Hashes the key.  src: traced callee
extern "C" void FUN_141b10830(uint32_t* puiHash, uint64_t uKey, uint32_t uiSeed);
// Finds the key and stores the value, inserting a node when missing.
// src: traced callee
extern "C" bool FUN_1410c17c0(void* pMap, void* pBuckets, uint32_t uiHash,
                              uint64_t* pKey, void** ppValue, bool* pbInserted);
// Grows the table.  src: traced callee
extern "C" void FUN_1410c2e20(void* pMap);

// The key/value entry the map stores.  src: reasoned name
struct Entry {
    uint8_t m_pad00[0x18];
    uint64_t m_uKey18;   // +0x18
};

// The hash table embedded at +0x08.  src: reasoned name
struct Map {
    uint8_t m_pad00[0x20];
    void* m_pBuckets20;   // +0x20
};

// The owner of the table.  src: reasoned name
struct MapOwner {
    uint8_t m_pad00[0x08];
    Map m_kMap8;   // +0x08
};

// Registers the entry in the table, growing it until the insert succeeds.
// src: reasoned name
void FUN_1410c02c0(MapOwner* self, Entry* pEntry)
{
    Map* pMap = (Map*)((char*)self + 8);
    bool bInserted;
    uint64_t* pKey = &pEntry->m_uKey18;
    uint32_t uiHash;
    FUN_141b10830(&uiHash, *pKey, 0);
    uint32_t uiH = uiHash;

    while (!FUN_1410c17c0(pMap, pMap->m_pBuckets20, uiH, pKey, (void**)&pEntry, &bInserted))
        FUN_1410c2e20(pMap);
}
}   // namespace f4m_1410c02c0

// @f4 0x1410c0360
namespace f4m_1410c0360 {
struct LookupKey { char unk00[0x18]; uint64_t value; };
struct EntryMap {
    char unk00[8];
    struct Buckets { char unk00[0x20]; void* table; } buckets;
};
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t key, uint32_t seed);
bool FUN_1410c1140(void* self, void* table, uint32_t tag, void* key, void* context);
}
bool FUN_1410c0360(EntryMap* map, LookupKey* key) {
    char ctx; uint32_t tag;
    EntryMap::Buckets* buckets = &map->buckets;
    FUN_141b10830(&tag, key->value, 0);
    return FUN_1410c1140(buckets, buckets->table, tag, &key->value, &ctx);
}
}   // namespace f4m_1410c0360

// @f4 0x1410c03c0
namespace f4m_1410c03c0 {
const char* FUN_141b41fe0(const BSFixedString* key);

class BGSSaveFormBuffer;
class CombatBehaviorThread;
class CombatBehaviorResource;

// src: PDB 1.10.155
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = iBufferPosition + sizeof(T);
        if (size > iBufferSize)
            ExpandBuffer(size);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
        iBufferPosition = size;
    }

    template <class T>
    void WriteValueFenced(T value)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        const uint32_t size = iBufferPosition + sizeof(T);
        if (size > iBufferSize)
            ExpandBuffer(size);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
        iBufferPosition = size;
    }

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            if (sizeof(T) > 16)
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            else
                WriteValueFenced(value);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    void* __vftable;         // 00
    char* pBuffer;           // 08
    uint32_t iBufferSize;    // 10
    uint32_t iBufferPosition;// 14
};

// src: PDB 1.10.155
#pragma pack(push, 1)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];      // 00
    uint32_t uiChangeFlags;  // 03
    uint8_t pad07[9];        // 07
};
#pragma pack(pop)

// src: PC_PDB_2019 0x1410c03c0
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header; // 18
    void* pForm;                  // 28
};

// src: PDB 1.10.155
class CombatBehaviorThread
{
public:
    static void Save(BGSSaveFormBuffer* apSaveGameBuffer, CombatBehaviorThread* pThread);

    uint8_t pad00[0x154];
    uint32_t uiThreadID;          // 154
};

// src: PDB 1.10.155
class CombatBehaviorResource
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: reasoned (one slot of the controller's resource map)
struct ResourceMapEntry
{
    BSFixedString Key;                       // 00
    CombatBehaviorResource* Value;           // 08
    ResourceMapEntry* pNext;                 // 10
};

// src: PDB 1.10.155
struct ResourceScatterMap
{
    uint8_t pad00[8];                        // 00
    uint8_t gap08;                           // 08
    uint8_t pad09[3];                        // 09
    uint32_t uiSize;                         // 0c
    uint32_t uiFree;                         // 10
    uint32_t uiLastFree;                     // 14
    ResourceMapEntry* pTerminator;           // 18
    uint8_t pad20[8];                        // 20
    ResourceMapEntry* pTable;                // 28
};

// src: reasoned (a reading position over the map's slot array)
struct ScatterCursor
{
    ResourceMapEntry* entry; // 00
    ResourceMapEntry* stop;  // 08

    ScatterCursor() : entry(nullptr), stop(nullptr) {}

    void seek()
    {
        while (keepSeeking(entry, stop))
            ++entry;
    }

private:
    static bool keepSeeking(ResourceMapEntry* current, ResourceMapEntry* stop)
    {
        return current < stop && current->pNext == nullptr;
    }
};

static ScatterCursor tableBegin(const ResourceScatterMap* table)
{
    ResourceMapEntry* entries = table->pTable;
    ScatterCursor it;
    if (entries != nullptr)
    {
        it.entry = entries;
        it.stop = &entries[table->uiSize];
        it.seek();
    }
    return it;
}

static ScatterCursor tableEnd(const ResourceScatterMap* table)
{
    ResourceMapEntry* entries = table->pTable;
    ScatterCursor it;
    if (entries != nullptr)
    {
        it.entry = &entries[table->uiSize];
        it.stop = it.entry;
    }
    return it;
}

// src: PC_PDB_2019 0x1410c03c0
class CombatBehaviorController
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    ResourceScatterMap ResourceMap;                                   // 00
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;         // 30
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;// 48
    CombatBehaviorThread* pDefaultThread;                             // 60
    void* pCombatController;                                          // 68
    uint32_t uiNextThreadID;                                          // 70
};

// src: PC_PDB_2019 0x1410c03c0
void CombatBehaviorController::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    uint32_t uithreadID;
    apSaveGameBuffer->WriteValue(uiNextThreadID);

    bool bhasDefaultThread = pDefaultThread != nullptr;
    apSaveGameBuffer->Write(bhasDefaultThread);

    if (pDefaultThread != nullptr)
        CombatBehaviorThread::Save(apSaveGameBuffer, pDefaultThread);

    const BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>* pArray = &ThreadArray;
    uint32_t iSize = pArray ? ThreadArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(iSize);

    for (uint32_t i = 0; i < iSize; ++i)
    {
        uithreadID = static_cast<CombatBehaviorThread**>(ThreadArray.data)[i]->uiThreadID;
        apSaveGameBuffer->Write(uithreadID);
    }

    apSaveGameBuffer->SaveVariableSizedValue(ResourceMap.uiSize - ResourceMap.uiFree);

    ScatterCursor current = tableBegin(&ResourceMap);
    ScatterCursor last = tableEnd(&ResourceMap);

    for (;;)
    {
        if (current.entry == last.entry)
            break;
        apSaveGameBuffer->SaveString(FUN_141b41fe0(&current.entry->Key), 0);
        current.entry->Value->SaveGame(apSaveGameBuffer);
        do
        {
            ++current.entry;
        } while (current.entry < current.stop && current.entry->pNext == nullptr);
    }
}
}   // namespace f4m_1410c03c0

// @f4 0x1410c0a50
namespace f4m_1410c0a50 {
// src: PC_PDB_2019 0x1410c0a50

class CombatBehaviorTreeNode;

// The storage of a small array: the elements live in the inline buffer until they outgrow it.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;                      // 0x00 bit 31: the elements are in the inline buffer
    uint32_t pad;                           // 0x04
};

template <uint32_t Size>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    enum
    {
        InlineFlag = 0x80000000u
    };

    void* GetData()
    {
        return (capacity & InlineFlag) ? (void*)m_storage.buffer : m_storage.data;
    }

private:
    union Storage
    {
        void*   data;                       // 0x08 the heap block
        uint8_t buffer[Size];               // 0x08 the inline elements
    } m_storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T operator[](uint32_t index)
    {
        return *(static_cast<T*>(static_cast<Allocator*>(this)->GetData()) + index);
    }
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> >
{
};

// The allocator of a scratch array: the block comes from the thread's scratch heap.
class BSScrapArrayAllocator
{
public:
    uint32_t GetCapacity() const { return m_capacity; }
    void* GetData() const { return m_data; }

private:
    void*    m_heap;                        // 0x00
    void*    m_data;                        // 0x08
    uint32_t m_capacity;                    // 0x10
    uint32_t pad;                           // 0x14
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t Add(T aValue)
    {
        BSScrapArrayAllocator* allocator = static_cast<BSScrapArrayAllocator*>(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(allocator);
        uint32_t index = this->AddUninitialized(functor, allocator->GetCapacity(), static_cast<uint32_t>(sizeof(T)));

        if (index != 0xFFFFFFFFu)
        {
            T* pItem = static_cast<T*>(allocator->GetData()) + index;
            if (pItem)
                *pItem = aValue;
        }

        return index;
    }
};

// One thread of a behavior tree: the nodes it executes and the threads it drives.
class CombatBehaviorThread
{
public:
    bool ContainsNode(CombatBehaviorTreeNode const* apNode) const;

    uint32_t GetChildCount() { return m_children.size; }
    CombatBehaviorThread* GetChild(uint32_t index) { return m_children[index]; }

private:
    uint8_t m_reserved[0x168];
    BSTSmallArray<CombatBehaviorThread*, 4> m_children;     // 0x168
};

class CombatBehaviorController
{
protected:
    void FindThreads(CombatBehaviorThread* apThread, CombatBehaviorTreeNode const* apNode,
                     BSScrapArray<CombatBehaviorThread*>& arThreadArray) const;
};

void CombatBehaviorController::FindThreads(CombatBehaviorThread* apThread, CombatBehaviorTreeNode const* apNode,
                                           BSScrapArray<CombatBehaviorThread*>& arThreadArray) const
{
    if (apThread->ContainsNode(apNode))
    {
        arThreadArray.Add(apThread);
        return;
    }

    for (uint32_t i = 0; i < apThread->GetChildCount(); ++i)
        FindThreads(apThread->GetChild(i), apNode, arThreadArray);
}
}   // namespace f4m_1410c0a50

// @f4 0x1410c0b30
namespace f4m_1410c0b30 {
// src: reasoned name
struct Leaf {
    char unknown000[0x48];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

// The current thread's leaf value.
void* FUN_1410c0b30()
{
    return DAT_146a8c8f0->branch->leaf->value;
}
}   // namespace f4m_1410c0b30

// @f4 0x1410c0b70
namespace f4m_1410c0b70 {
// src: reasoned name
struct Leaf {
    char unknown000[0x50];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

// The current thread's leaf value.
void* FUN_1410c0b70()
{
    return DAT_146a8c8f0->branch->leaf->value;
}
}   // namespace f4m_1410c0b70

// @f4 0x1410c0bb0
namespace f4m_1410c0bb0 {
// src: reasoned name
struct Leaf {
    char unknown000[0x40];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

// The current thread's leaf value.
void* FUN_1410c0bb0()
{
    return DAT_146a8c8f0->branch->leaf->value;
}
}   // namespace f4m_1410c0bb0

// @f4 0x1410c0bf0
namespace f4m_1410c0bf0 {
// src: reasoned name
struct Leaf {
    char unknown000[0x80];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

// The current thread's leaf value.
void* FUN_1410c0bf0()
{
    return DAT_146a8c8f0->branch->leaf->value;
}
}   // namespace f4m_1410c0bf0

// @f4 0x1410c0c30
namespace f4m_1410c0c30 {
extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint64_t FUN_1410c0c30()
{
    const uint64_t value241 = DAT_146a8c8f0;
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value241 + 0x158);
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value281 + 0x68);
    return value351;
}
}   // namespace f4m_1410c0c30

// @f4 0x1410c0c60
namespace f4m_1410c0c60 {
// src: reasoned name
struct Leaf {
    char unknown000[0x58];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

// The current thread's leaf value.
void* FUN_1410c0c60()
{
    return DAT_146a8c8f0->branch->leaf->value;
}
}   // namespace f4m_1410c0c60

// @f4 0x1410c0d60
namespace f4m_1410c0d60 {
struct UnkStruct_14006b1f0 {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk300;
};

extern "C" UnkStruct_14006b1f0* FUN_1410c0ca0();

extern "C" uint64_t FUN_1410c0d60()
{
    UnkStruct_14006b1f0* ptr = FUN_1410c0ca0();
    return ptr->unk300;
}
}   // namespace f4m_1410c0d60

// @f4 0x1410c0d90
namespace f4m_1410c0d90 {
extern "C" void* FUN_141b41fe0(void* value);
extern "C" void FUN_140d09b30(void* owner, void* value, uint32_t flags);
extern "C" void FUN_1410c5f10(void* owner, void* value);

// A small holder whose first field points at a pointer slot.
// src: reasoned name
struct Holder {
    void** slot;  // +0x00
};

// Publishes the converted value to two owners and reports success.
// src: reasoned name
int PublishValue(Holder* self, void* value, Holder* target)
{
    void* converted = FUN_141b41fe0(value);
    FUN_140d09b30(*self->slot, converted, 0);
    FUN_1410c5f10(target->slot, *self->slot);
    return 1;
}
}   // namespace f4m_1410c0d90

// @f4 0x1410c0de0
namespace f4m_1410c0de0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1410c1650
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CombatBehaviorThread;

template <class T, uint32_t InlineCount>
class BSTSmallArrayHeapAllocator {
public:
    const T* GetData() const
    {
        return (capacity & 0x80000000u) ? reinterpret_cast<const T*>(inlineBuffer) : data;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        T* data;
        uint8_t inlineBuffer[sizeof(T) * InlineCount];
    };
};

template <class T, uint32_t InlineCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, InlineCount>, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return this->GetData()[index]; }
};

class CombatBehaviorThread {
public:
    uint64_t unk000[42];
    uint32_t unk150;
    uint32_t uiThreadID;
    CombatBehaviorThread* pController;
    CombatBehaviorThread* pParentThread;
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
public:
    void SetAt(K key, const V& value) { this->table.SetAt(key, value); }
};

// src: PC_PDB_2019 0x1410c0de0
void BuildThreadMap(BSTScrapHashMap<unsigned int, CombatBehaviorThread*>& arMap, CombatBehaviorThread* apThread)
{
    arMap.SetAt(apThread->uiThreadID, apThread);
    for (uint32_t i = 0; i < apThread->ChildThreadArray.size; ++i)
        BuildThreadMap(arMap, apThread->ChildThreadArray[i]);
}
}   // namespace f4m_1410c0de0

// @f4 0x1410c0ed0
namespace f4m_1410c0ed0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1410c0ed0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410c0ed0

// @f4 0x1410c0f50
namespace f4m_1410c0f50 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c0f50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c0f50

// @f4 0x1410c0fe0
namespace f4m_1410c0fe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410c0fe0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410c0fe0
