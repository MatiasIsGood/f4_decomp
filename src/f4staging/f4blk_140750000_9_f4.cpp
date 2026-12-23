// src/f4staging/f4blk_140750000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x140759170
namespace f4m_140759170 {
class TESObjectREFR;

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& rhs) const { return current != rhs.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator At(uint32_t i) {
        // Q14: handle the empty array first rather than using a conditional pointer expression.
        if (size == 0)
            return iterator(nullptr);
        return iterator(static_cast<T*>(this->data) + i);
    }
    iterator begin() { return At(0); }
    iterator end() { return At(size); }
    iterator RemoveFast(iterator it) {
        T* items = static_cast<T*>(this->data);
        uint32_t index = static_cast<uint32_t>(it.current - items);
        uint32_t remaining = size - index - 1;
        uint32_t count = remaining < 1 ? remaining : 1;
        MoveItems(items, index, size - count, count, sizeof(T));
        --size;
        return At(index);
    }
};

class NavMeshObstacleManager {
    bool singletonStorage;
    bool bUpdateAllObstacles;
    __declspec(align(8)) uint8_t FormIDMap[48];
    BSTArray<TESObjectREFR*> QueuedRefsToAddA;
    void ProcessNewReferences();
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x14075de00 (ProcessNewReferences lambda)
BSContainer::ForEachResult FUN_14075de00(NavMeshObstacleManager* const*, TESObjectREFR*&, bool&);

// src: PC_PDB_2019 0x140759170
void NavMeshObstacleManager::ProcessNewReferences()
{
    NavMeshObstacleManager* manager = this;
    // Q14: initialize the iterator before the loop result.
    BSTArray<TESObjectREFR*>::iterator it = QueuedRefsToAddA.begin();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != QueuedRefsToAddA.end() && result == BSContainer::kContinue) {
        bool remove = false;
        result = FUN_14075de00(&manager, *it, remove);
        if (remove)
            it = QueuedRefsToAddA.RemoveFast(it);
        else
            ++it;
    }
}
}   // namespace f4m_140759170

// @f4 0x140759280
namespace f4m_140759280 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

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
struct BSTScatterTableHeapAllocator {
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

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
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
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshObstacleData : public NiRefObject {
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class TESObjectREFR;

class NavMeshObstacleManager {
public:
    void ProcessRemovedReferences();

private:
    void ReallyRemoveObstaclesForReference(unsigned int auiFormID);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
};

// src: PC_PDB_2019 0x140759280
void NavMeshObstacleManager::ProcessRemovedReferences()
{
    unsigned int* it = QueuedRefsToRemoveA.begin();
    unsigned int* itEnd = QueuedRefsToRemoveA.end();
    unsigned int*& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        unsigned int uiFormID = *iter;
        NiPointer<BSNavmeshReferenceObstacleArray> spArray;
        if (FormIDMap.GetAt(uiFormID, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it2 = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator itEnd2 = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& iter2 = it2;   // Q14: the walk goes through a reference
            for (; iter2 != itEnd2; ++iter2)
                RemoveFirstEqualFast(ObstaclesUpdateA, *iter2);
        }
        ReallyRemoveObstaclesForReference(uiFormID);
    }
    QueuedRefsToRemoveA.Clear();
}
}   // namespace f4m_140759280

// @f4 0x1407594e0
namespace f4m_1407594e0 {
class bhkNPCollisionObject;
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() { long count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
template<class T> struct NiPointer {
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer& rhs) : ptr(rhs.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
        ptr = rhs.ptr;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void Set(T *next) {
        if (ptr != next) {
            T *old = ptr;
            ptr = next;
            if (next) _InterlockedIncrement(&next->refCount);
            if (old) old->DecRefCount();
        }
    }
};
typedef NiPointer<BSNavmeshObstacleData> ObstaclePtr;
extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
struct ObstacleMap {
    struct Entry { const bhkNPCollisionObject *key; ObstaclePtr value; Entry *next; };
    char policy[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    bool GetAt(const bhkNPCollisionObject *const &key, ObstaclePtr &out) {
        unsigned crc;
        FUN_141b10830(crc, reinterpret_cast<size_t>(key), 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool success = found != 0;
        if (success) out.Set(found->value.ptr);
        return success;
    }
};
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
struct HeapFunctor {
    const void **vtable;
    BSTArrayHeapAllocator *allocator;
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    void AddUnique(const T& item) {
        unsigned index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if ((*this)[i].ptr == item.ptr) index = i;
        if (index == -1) {
            HeapFunctor functor = {DAT_142c4a948, this};
            index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
            functor.vtable = DAT_142c496c8;
            if (index != -1)
                new (&(*this)[index]) T(item);
        }
    }
};
extern BSSpinLock DAT_145a06040;
class NavMeshObstacleManager {
    char managerData[0x68];
    BSTArray<ObstaclePtr> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*> ObstaclesToAddToUpdateA, ObstaclesToRemoveFromUpdateA;
    ObstacleMap ColObjToObstacleMap;
    void ProcessActivatedObstacles();
};
// src: PC_PDB_2019 0x1407594e0
void NavMeshObstacleManager::ProcessActivatedObstacles()
{
    BSAutoLock<BSSpinLock> lock(DAT_145a06040);
    unsigned count = ObstaclesToAddToUpdateA.size;
    for (unsigned i = 0; i < count; ++i) {
        ObstaclePtr spObstacle;
        if (ColObjToObstacleMap.GetAt(ObstaclesToAddToUpdateA[i], spObstacle))
            ObstaclesUpdateA.AddUnique(spObstacle);
    }
    if (ObstaclesToAddToUpdateA.data)
        ObstaclesToAddToUpdateA.size = 0;
}
}   // namespace f4m_1407594e0

// @f4 0x1407596e0
namespace f4m_1407596e0 {
class bhkNPCollisionObject;
class TESObjectREFR;
class BSNavmeshReferenceObstacleArray;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject
{
public:
    bool CheckMoved() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            NiPointer kTemp(arPointer.m_pObject);
            m_pObject = kTemp.m_pObject;
            kTemp.m_pObject = pOld;
        }
        return *this;
    }
    bool operator==(const NiPointer& arPointer) const { return m_pObject == arPointer.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }

    // Destroys the entries and fills their place with the ones from the end.
    void RemoveFast(uint32_t auiIndex, uint32_t auiNum)
    {
        uint32_t uiAfter = size - auiIndex - auiNum;
        uint32_t uiCount = uiAfter < auiNum ? uiAfter : auiNum;
        DestructItems(auiIndex, auiNum);
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        size -= auiNum;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// Compares an array entry with the searched value.
template <class T, class Value>
struct ArrayEqualFunctor
{
    bool operator()(const T& arItem, const Value& arValue) const { return arItem == arValue; }
};

// Index of the first entry from auiStart on that the functor accepts, or -1.
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t auiStart, const Functor& arFunctor)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    for (uint32_t i = auiStart; i < arArray.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray.GetData()[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

extern BSSpinLock DAT_145a06048;   // RemoveObstaclesLock

class NavMeshObstacleManager
{
private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& spObstacle);
    void ProcessDeactivatedObstacles();

public:
    uint8_t uiUnknown00;   // meaning unknown (the BSTSingletonSDM base)
    bool bUpdateAllObstacles;
    BSTHashMap<uint32_t, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<uint32_t, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData> > ColObjToObstacleMap;
};

// src: PC_PDB_2019 0x1407596e0
void NavMeshObstacleManager::ProcessDeactivatedObstacles()
{
    DAT_145a06048.Lock();
    const uint32_t uiCount = ObstaclesToRemoveFromUpdateA.size;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        const bhkNPCollisionObject* pCollisionObject = ObstaclesToRemoveFromUpdateA.GetData()[i];
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (ColObjToObstacleMap.GetAtImpl(pCollisionObject, spObstacle))
        {
            if (spObstacle->CheckMoved())
                UpdateObstacle(spObstacle);
            uint32_t uiIndex = Find(ObstaclesUpdateA, spObstacle, 0,
                ArrayEqualFunctor<NiPointer<BSNavmeshObstacleData>, NiPointer<BSNavmeshObstacleData> >());
            if (uiIndex != 0xFFFFFFFF)
                ObstaclesUpdateA.RemoveFast(uiIndex, 1);
        }
    }
    ObstaclesToRemoveFromUpdateA.Clear(false);
    DAT_145a06048.Unlock();
}
}   // namespace f4m_1407596e0

// @f4 0x140759930
namespace f4m_140759930 {
class BSNavmeshObstacleData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArray {
public:
    T& operator[](uint32_t i) { return data[i]; }
    uint32_t GetSize() const { return size; }

    T* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData> > ObstacleA;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return !next; }
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apEntry, E* apLast) : entry(apEntry), last(apLast) {}

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static bool IsValidEntry(const Entry* e, const Entry* l) { return e >= l || !e->IsEmpty(); }
    iterator begin() const
    {
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            entry = entries;
            last = entries + size;
            while (!IsValidEntry(entry, last))
                ++entry;
        }
        return iterator(entry, last);
    }
    iterator end() const { Entry* e = entries ? entries + size : 0; return iterator(e, e); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};


class NavMeshObstacleManager {
public:
    void ProcessAllObstacles();

private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& apObstacle);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
};

// src: PC_PDB_2019 0x140759930
void NavMeshObstacleManager::ProcessAllObstacles()
{
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator itEnd = FormIDMap.end();
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator it = FormIDMap.begin();
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        FormIDMap.GetAt(iter, spArray);
        BSTArray<NiPointer<BSNavmeshObstacleData> >& obstacles = spArray->ObstacleA;
        for (uint32_t i = 0; i < obstacles.GetSize(); ++i)
            UpdateObstacle(obstacles[i]);
    }
}
}   // namespace f4m_140759930
