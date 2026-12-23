// src/f4staging/f4blk_142060000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420693e0
namespace f4m_1420693e0 {
// src: PC_PDB_2019 0x1420693e0
// Scaleform HashSetBase<HashNode<MultinameHash<ClassTraits::Traits*>::Key, ClassTraits::Traits*>>::~HashSetBase: drops the namespaces and names
// of all used entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

namespace ClassTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
class Namespace : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

template <class T, int SID>
class MultinameHash
{
public:
    struct Key
    {
        struct HashFunctor
        {
        };

        ASString Name;
        SPtr<Instances::fl::Namespace> pNs;
    };
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef GFx::AS3::MultinameHash<GFx::AS3::ClassTraits::Traits*, 329> BoolHash;
typedef HashNode<BoolHash::Key, GFx::AS3::ClassTraits::Traits*, BoolHash::Key::HashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 329> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1420693e0

// @f4 0x1420694a0
namespace f4m_1420694a0 {
// src: PC_PDB_2019 0x1420694a0
// Scaleform HashSetBase<HashNode<MultinameHash<bool>::Key, bool>>::~HashSetBase: drops the namespaces and names
// of all used entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

namespace Instances
{
namespace fl
{
class Namespace : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

template <class T, int SID>
class MultinameHash
{
public:
    struct Key
    {
        struct HashFunctor
        {
        };

        ASString Name;
        SPtr<Instances::fl::Namespace> pNs;
    };
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef GFx::AS3::MultinameHash<bool, 2> BoolHash;
typedef HashNode<BoolHash::Key, bool, BoolHash::Key::HashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 2> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1420694a0
