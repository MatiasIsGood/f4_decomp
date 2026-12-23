// src/f4staging/f4blk_142080000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420840b0
namespace f4m_1420840b0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{
class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();

private:
    char stringState[24];
    unsigned int RefCount;
};
}

namespace GFx
{
namespace AS3
{

template <int N>
class RefCountBaseGC
{
public:
    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    char pad[0x20];
    unsigned int RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <class T>
class Ptr
{
public:
    ~Ptr() { pObject->Release(); }

    T* pObject;
};

template <class T, int N>
struct MultinameHash
{
    struct Key
    {
        struct HashFunctor
        {
            size_t operator()(const Key& key) const { return 0; }
        };

        Ptr<GFx::ASStringNode> pName;
        SPtr<GASRefCountBase> Traits;
    };
};

}
}

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::MultinameHash<bool, 2>::Key MultinameKey;
typedef HashNode<MultinameKey, bool, MultinameKey::HashFunctor> MultinameNode;
typedef HashsetCachedNodeEntry<MultinameNode, MultinameNode::NodeHashF> MultinameEntry;

// src: PC_PDB_2019 0x1420840b0
template <>
void HashSetBase<MultinameNode, MultinameNode::NodeHashF, MultinameNode::NodeAltHashF,
                 AllocatorDH<MultinameNode, 2>, MultinameEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorDH<MultinameNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1420840b0

// @f4 0x142084af0
namespace f4m_142084af0 {
// src: PC_PDB_2019 0x142084af0

namespace Scaleform {

class MemoryHeap;

namespace GFx {
namespace AS3 {

class MovieRoot {
public:
    struct ActionEntry;

    enum ActionLevel {
        AL_Manual = 0,
        AL_Count_ = 7
    };

    struct ActionQueueEntry {
        ActionEntry* pActionRoot;
        ActionEntry* pInsertEntry;
        ActionEntry* pLastEntry;
    };

    struct ActionQueueType {
        ActionQueueEntry Entries[AL_Count_];
        int ModId;
        ActionEntry* pFreeEntry;
        unsigned int FreeEntriesCount;
        MemoryHeap* pHeap;

        void AddToFreeList(ActionEntry* pentry);
        void Clear();
    };

    class ActionQueueIterator {
    public:
        int ModId;
        ActionQueueType* pActionQueue;
        ActionEntry* pCurEntry;
        ActionEntry* pNextEntry;
        ActionEntry* pLastEntry;
        ActionLevel Level;

        ActionQueueIterator(ActionLevel level, ActionQueueType* pqueue)
            : pActionQueue(pqueue),
              Level(level) {
            Reset();
        }

        ~ActionQueueIterator() {
            if (pLastEntry) {
                pActionQueue->AddToFreeList(pLastEntry);
            }
        }

        void Reset() {
            ModId = 0;
            pLastEntry = 0;
            pCurEntry = pActionQueue->Entries[Level].pActionRoot;
            pNextEntry = 0;
        }

        const ActionEntry* getNext();
    };
};

void MovieRoot::ActionQueueType::Clear() {
    for (unsigned int i = 0; i < AL_Count_; ++i) {
        ActionQueueIterator iter(static_cast<ActionLevel>(i), this);
        while (iter.getNext() != 0) {
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142084af0
