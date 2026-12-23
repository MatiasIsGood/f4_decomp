// src/f4staging/f4blk_1421f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421f7cf0
namespace f4m_1421f7cf0 {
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

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
public:
    ~StringLH()
    {
        DataDesc* data = const_cast<DataDesc*>(GetData());
        if (_InterlockedDecrement(&data->RefCount) == 0)
            DAT_146577eb0->Free(data);
    }
};

namespace GFx
{
class Resource
{
public:
    void Release();
};

class ResourceHandle
{
public:
    ~ResourceHandle()
    {
        if (Flags == 0 && pResource)
            pResource->Release();
    }

    unsigned int Flags;
    Resource* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class V, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    V Second;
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

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;
typedef HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;

// src: PC_PDB_2019 0x1421f7cf0
template <>
void HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                 AllocatorLH<GFx::ResourceHandle, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<GFx::ResourceHandle, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1421f7cf0
