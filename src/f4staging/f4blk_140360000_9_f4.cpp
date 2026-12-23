// src/f4staging/f4blk_140360000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x140369150
namespace f4m_140369150 {
class NiNode : public NiRefObject {};
class BSFadeNode;
class BSGeometry;

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}

    T* Get() const { return pointer; }

    NiPointer& operator=(T* incoming)
    {
        T* old = pointer;
        if (old != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            pointer = incoming;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

private:
    T* pointer;
};

struct ModelEntry
{
    unsigned char pad00[0x20];
    NiPointer<NiNode> node;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int key, unsigned int initial);
}

extern "C" unsigned int DAT_1436e7aac;

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry { Key key; Value value; BSTScatterTableEntry* next; };

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Alignment>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned int growth;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const void* sentinel;
    unsigned char pad18[8];

    BSTScatterTableKernel() : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_1436e7aac) {}

    void Swap(BSTScatterTableKernel& other)
    {
        SwapValue(capacity, other.capacity);
        SwapValue(freeCount, other.freeCount);
        SwapValue(lastFree, other.lastFree);
        SwapValue(sentinel, other.sentinel);
    }

    template <class T>
    static void SwapValue(T& first, T& second)
    {
        T saved = first;
        first = second;
        second = saved;
    }

public:
    struct NoOpPreviousValueFunctor { void operator()(const Value&) const {} };

    Entry* GetNewEntry(Entry* entries);
    template <class Functor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& previousValue);
};

// @f4-second-body 0x140361a20
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& previousValue)
{
    if (entries) {
        Entry* entry = entries + (hash & (capacity - 1));
        if (!entry->next) {
            entry->key = key;
            entry->value = value;
            entry->next = static_cast<Entry*>(const_cast<void*>(sentinel));
            --freeCount;
            return true;
        }
        Entry* cur = entry;
        do {
            if (cur->key == key) {
                previousValue(cur->value);
                cur->value = value;
                return true;
            }
            cur = cur->next;
        } while (cur != sentinel);
        Entry* fresh = GetNewEntry(entries);
        if (fresh) {
            unsigned int h;
            BSCRC32::GenerateCRC(h, entry->key, 0);
            Entry* home = entries + (h & (capacity - 1));
            if (entry == home) {
                fresh->key = key;
                fresh->value = value;
                fresh->next = entry->next;
                entry->next = fresh;
            } else {
                while (home->next != entry) home = home->next;
                memcpy_s(fresh, sizeof(Entry), entry, sizeof(Entry));
                home->next = fresh;
                entry->key = key;
                entry->value = value;
                entry->next = static_cast<Entry*>(const_cast<void*>(sentinel));
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::entry_type Entry;

    Entry* entries;

    void Rehash();

protected:
    BSTScatterTableBase() : entries(nullptr) {}
    BSTScatterTableBase(unsigned int reserve);

public:
    void Swap(BSTScatterTableBase& other)
    {
        Kernel::Swap(other);
        this->SwapValue(entries, other.entries);
    }

    __forceinline void SetAt(const typename Traits::key_type& key, const ModelEntry* entry)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const unsigned int hash = crc;
        const NiPointer<NiNode>& value = entry->node;
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (!Kernel::SetAt(entries, hash, key, value, previousValue))
        {
            do
            {
                Rehash();
            } while (!Kernel::SetAt(entries, hash, key, value, previousValue));
        }
    }
};

template <class Key, class Value>
class BSTHashMap
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> Traits;

    struct Table : BSTScatterTableBase<Traits>
    {
        Table() {}
        explicit Table(unsigned int reserve) : BSTScatterTableBase<Traits>(reserve) {}
    };

    unsigned char pad00[8];
    Table table;

public:
    BSTHashMap() {}
    explicit BSTHashMap(unsigned int reserve) : table(reserve) {}

    void Swap(BSTHashMap& other) { table.Swap(other.table); }
    __forceinline void SetAt(const Key& key, const ModelEntry* entry) { table.SetAt(key, entry); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(data)[index]; }
};

struct QueuedHandle
{
    ModelEntry* entry;
    unsigned char pad08[0x10];
};

class BGSCombinedCellGeometryDB
{
public:
    class Data;
    class LoadTask;
};

class BGSCombinedCellGeometryDB::Data
{
public:
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    explicit Data(unsigned int count) : KeyToRootNodeMap(count) {}

    BSTHashMap<BSGeometry*, NiPointer<BSFadeNode> > CloneMap;
    BSTHashMap<unsigned int, NiPointer<NiNode> > KeyToRootNodeMap;
    NiPointer<NiNode> PhysicsNode;
};

class BGSCombinedCellGeometryDB::LoadTask
{
public:
    virtual ~LoadTask();
    virtual void TaskSlot01();
    virtual void TaskSlot02();
    virtual void TaskSlot03();
    virtual void TaskSlot04();
    virtual void TaskSlot05();
    virtual void TaskSlot06();
    virtual void TaskSlot07();
    virtual void TaskSlot08();
    virtual void TaskSlot09();
    virtual void TaskSlot10();
    virtual void TaskSlot11();
    virtual void TaskSlot12();
    virtual void TaskSlot13();
    virtual void TaskSlot14();
    virtual void TaskSlot15();
    virtual void TaskSlot16();
    virtual void DoClearHandles();

private:
    Data* CreateData();

    unsigned char pad08[0x80];
    unsigned int handleCapacityAndLocal;
    union HandleBuffer
    {
        QueuedHandle local[2];
        QueuedHandle* heap;

        __forceinline QueuedHandle* Get(unsigned int capacityAndLocal)
        {
            HandleBuffer* storage = this;
            if (capacityAndLocal & 0x80000000u)
                return storage->local;
            return storage->heap;
        }
    } handleBuffer;
    unsigned char padC0[0x10];
    BSTHashMap<BSGeometry*, NiPointer<BSFadeNode> > CloneMap;
    BSTArray<unsigned int> KeyA;
    unsigned char pad118[0x20];
    unsigned int PhysicsHandleIndex;
};

// src: PC_PDB_2019 0x140369150
BGSCombinedCellGeometryDB::Data* BGSCombinedCellGeometryDB::LoadTask::CreateData()
{
    Data* result = new Data(KeyA.GetSize());
    QueuedHandle* handles = (handleCapacityAndLocal & 0x80000000u) ? handleBuffer.local : handleBuffer.heap;
    result->PhysicsNode = handles[PhysicsHandleIndex].entry->node.Get();

    for (unsigned int index = 0; index < KeyA.GetSize(); ++index)
    {
        handles = (handleCapacityAndLocal & 0x80000000u) ? handleBuffer.local : handleBuffer.heap;
        ModelEntry* entry = handles[index].entry;
        result->KeyToRootNodeMap.SetAt(KeyA[index], entry);
    }

    DoClearHandles();
    result->CloneMap.Swap(CloneMap);
    return result;
}
}   // namespace f4m_140369150
