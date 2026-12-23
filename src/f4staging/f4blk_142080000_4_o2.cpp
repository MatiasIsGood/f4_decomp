// src/f4staging/f4blk_142080000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142084170
namespace f4m_142084170 {
class HandleManager_142068630;
struct RefTarget_1420813c0;

class MemoryManager_142084170 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};
extern HandleManager_142068630* DAT_146577eb0;

struct RefCounted_142084170 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;   
};

struct Slot_142084170 {
    int64_t key;                    
    RefCounted_142084170* value;    
    uint64_t unk10;
};

struct Table_142084170 {
    uint64_t unk00;
    uint64_t lastIndex;             
    Slot_142084170 slots[1];        
};
void FUN_1421aca00(RefTarget_1420813c0*);

void FUN_142084170(Table_142084170** self)
{
    Table_142084170* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142084170& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefCounted_142084170* value = slot.value;
                if (value) {
                    if (--value->refCount == 0)
                        FUN_1421aca00((RefTarget_1420813c0*)value);
                }
                slot.key = -2;
            }
        }
        ((MemoryManager_142084170*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142084170

// @f4 0x142084200
namespace f4m_142084200 {
class HandleManager_142068630;
struct RefTarget_1420813c0;

class MemoryManager_142084200 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

class HandleManager_142084200;
extern HandleManager_142068630* DAT_146577eb0;

struct RefObject_142084200 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Slot_142084200 {
    int64_t key;
    RefObject_142084200* obj;
    uint64_t unk10;
};

struct Table_142084200 {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot_142084200 slots[1];
};
void FUN_1421aca00(RefTarget_1420813c0*);

void FUN_142084200(Table_142084200** self)
{
    Table_142084200* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142084200& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefObject_142084200* obj = slot.obj;
                if (--obj->refCount == 0)
                    FUN_1421aca00((RefTarget_1420813c0*)obj);
                slot.key = -2;
            }
        }
        ((MemoryManager_142084200*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142084200

// @f4 0x142084290
namespace f4m_142084290 {
// src: PC_PDB_2019 0x142084290
// Scaleform HashSetBase<HashNode<ASString, AS3::Value>>::Clear: destroys all used nodes, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASString
{
public:
    void* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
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

    ~HashNode();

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
struct AllocatorLH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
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

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::ASString, 324> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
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
}   // namespace f4m_142084290

// @f4 0x142084320
namespace f4m_142084320 {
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

extern "C" void FUN_1420c6790(const void* obj);

namespace GFx
{
namespace AS3
{
class RefCountBaseGC328
{
public:
    unsigned char m_pad[0x20];
    unsigned int m_refCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        uintptr_t p = reinterpret_cast<uintptr_t>(m_ptr);
        if (p)
        {
            if (p & 1)
            {
                m_ptr = reinterpret_cast<T*>(p - 1);
            }
            else
            {
                RefCountBaseGC328* obj = reinterpret_cast<RefCountBaseGC328*>(p);
                if (obj->m_refCount & 0x3fffff)
                {
                    --obj->m_refCount;
                    FUN_1420c6790(obj);
                }
            }
        }
    }

private:
    T* m_ptr;
};

namespace InstanceTraits
{
class Traits;
}
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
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

namespace GFx { namespace AS3 { namespace Abc {
struct MbiInd { unsigned char m_pad[8]; };
}}}

typedef GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits> FunctionPtr;
typedef HashNode<GFx::AS3::Abc::MbiInd, FunctionPtr, FixedSizeHash<GFx::AS3::Abc::MbiInd> > FunctionNode;
typedef HashsetCachedNodeEntry<FunctionNode, FunctionNode::NodeHashF> FunctionEntry;

// src: PC_PDB_2019 0x142084320
template <>
void HashSetBase<FunctionNode, FunctionNode::NodeHashF, FunctionNode::NodeAltHashF,
                 AllocatorLH<GFx::AS3::Abc::MbiInd, 340>, FunctionEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<GFx::AS3::Abc::MbiInd, 340>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142084320

// @f4 0x1420843d0
namespace f4m_1420843d0 {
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
struct ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    __declspec(nothrow) void ReleaseNode();

private:
    char stringState[24];
    unsigned int RefCount;
};

namespace AS3
{
class ASStringNodePtrHashFunc;
}
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class Node, class Hash>
class HashsetEntry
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

typedef Ptr<GFx::ASStringNode> StringPtr;
typedef GFx::AS3::ASStringNodePtrHashFunc StringHashFunc;

// src: PC_PDB_2019 0x1420843d0
template <>
void HashSetBase<StringPtr, StringHashFunc, StringHashFunc,
                 AllocatorLH<StringPtr, 340>, HashsetEntry<StringPtr, StringHashFunc> >::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<StringPtr, 340>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1420843d0

// @f4 0x142084460
namespace f4m_142084460 {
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
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
            {
                --bits;
                pObject = reinterpret_cast<T*>(bits);
            }
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <class Key>
class FixedSizeHash;

}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedEntry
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

typedef GFx::AS3::SPtr<GFx::AS3::GASRefCountBase> RefKey;
typedef HashsetCachedEntry<RefKey, GFx::AS3::FixedSizeHash<RefKey> > RefEntry;

// src: PC_PDB_2019 0x142084460
template <>
void HashSetBase<RefKey, GFx::AS3::FixedSizeHash<RefKey>, GFx::AS3::FixedSizeHash<RefKey>,
                 AllocatorLH<RefKey, 2>, RefEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<RefKey, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142084460

// @f4 0x142084510
namespace f4m_142084510 {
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

namespace Instances
{
namespace fl
{
class GlobalObjectScript : public RefCountBaseGC<328>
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
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
            {
                --bits;
                pObject = reinterpret_cast<T*>(bits);
            }
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <class Key>
class FixedSizeHash;

}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedEntry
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

typedef GFx::AS3::SPtr<GFx::AS3::Instances::fl::GlobalObjectScript> RefKey;
typedef HashsetCachedEntry<RefKey, GFx::AS3::FixedSizeHash<RefKey> > RefEntry;

// src: PC_PDB_2019 0x142084510
template <>
void HashSetBase<RefKey, GFx::AS3::FixedSizeHash<RefKey>, GFx::AS3::FixedSizeHash<RefKey>,
                 AllocatorLH<RefKey, 2>, RefEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<RefKey, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142084510

// @f4 0x1420845c0
namespace f4m_1420845c0 {
// src: PC_PDB_2019 0x1420845c0
// Scaleform HashSetBase<ASString>::Clear: releases the strings of all used entries, marks them empty, frees the
// table through the global heap and leaves the set without a table.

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
}

template <class C>
class FixedSizeHash
{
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
class HashsetCachedEntry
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

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef GFx::ASString SetC;
typedef FixedSizeHash<GFx::ASString> SetHashF;
typedef SetHashF SetAltHashF;
typedef AllocatorDH<GFx::ASString, 2> SetAllocator;
typedef HashsetCachedEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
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
}   // namespace f4m_1420845c0

// @f4 0x142084670
namespace f4m_142084670 {
struct RefCounted_142084670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;      
};

struct Handle_142084670
{
    uint64_t value;      
    uint64_t unk08;
    uint64_t ptr;        
};

void FUN_1420c6790(RefCounted_142084670* object);

void FUN_142084670(Handle_142084670* handle)
{
    RefCounted_142084670* object = (RefCounted_142084670*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            FUN_1420c6790(object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace f4m_142084670

// @f4 0x1420846c0
namespace f4m_1420846c0 {
struct RefCounted_142084670;

struct RefCounted_1420846c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;      
};

struct Handle_1420846c0
{
    uint64_t value;      
    uint64_t unk08;
    uint64_t ptr;        
};
void FUN_1420c6790(RefCounted_142084670*);

void FUN_1420846c0(Handle_1420846c0* handle)
{
    RefCounted_1420846c0* object = (RefCounted_1420846c0*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            FUN_1420c6790((RefCounted_142084670*)object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace f4m_1420846c0

// @f4 0x142084710
namespace f4m_142084710 {
// src: PC_PDB_2019 0x142084710
// Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString,
//     Scaleform::FixedSizeHash<Scaleform::GFx::ASString>>::Clear
// Releases the cached string node and marks the chain link empty.

namespace Scaleform
{

template <class T>
class FixedSizeHash
{
};

namespace GFx
{

class ASString
{
};

class ASStringNode
{
public:
	void ReleaseNode();

	char m_prefix[0x18];
	int m_refCount;   // 0x18
};

}   // namespace GFx

template <class K, class H>
class HashsetCachedEntry
{
public:
	void Clear();

	__int64 NextInChain;          // 0x0
	char m_gap[8];                // 0x8
	GFx::ASStringNode* m_pNode;   // 0x10
};

template <class K, class H>
void HashsetCachedEntry<K, H>::Clear()
{
	GFx::ASStringNode* pnode = m_pNode;
	if (--pnode->m_refCount == 0)
	{
		pnode->ReleaseNode();
	}
	NextInChain = -2;
}

}   // namespace Scaleform

template void Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>>::Clear();
}   // namespace f4m_142084710

// @f4 0x142084740
namespace f4m_142084740 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class FixedSizeHash
    {
    };

    template<class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        C First;
        U Second;
    };

    template<class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        // Destroys the value and marks the entry empty.
        // src: PC_PDB_2019 0x142084740
        void Clear()
        {
            Value.~C();
            NextInChain = (UPInt)-2;
        }

        UPInt NextInChain;
        UPInt HashValue;
        C     Value;
    };

    namespace GFx { namespace AS3
    {
        template<int Stat>
        class RefCountBaseGC
        {
        public:
            void Release() const
            {
                if ((RefCount & Mask_RefCount) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

        private:
            enum { Mask_RefCount = 0x3FFFFF };

            void ReleaseInternal() const;

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            mutable unsigned RefCount;
        };

        template<class T>
        class SPtr
        {
        public:
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            T* pObject;
        };
    } }

    namespace GFx { namespace AS3 { namespace InstanceTraits
    {
        class Function : public RefCountBaseGC<328>
        {
        };
    } } }

    typedef HashNode<unsigned long, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function>, FixedSizeHash<unsigned long> > NodeType;
    template void HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>::Clear();
}
}   // namespace f4m_142084740

// @f4 0x1420847a0
namespace f4m_1420847a0 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void FUN_142068ad0(void*);

void FUN_1420847a0(Object* apArg1)
{
    FUN_142068ad0(&apArg1->m10);
    apArg1->m0 = -2;
}
}   // namespace f4m_1420847a0

// @f4 0x1420847c0
namespace f4m_1420847c0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class FixedSizeHash
    {
    };

    template<class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        C First;
        U Second;
    };

    template<class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        // Destroys the value and marks the entry empty.
        // src: PC_PDB_2019 0x1420847c0
        void Clear()
        {
            Value.~C();
            NextInChain = (UPInt)-2;
        }

        UPInt NextInChain;
        UPInt HashValue;
        C     Value;
    };

    namespace GFx { namespace AS3
    {
        template<int Stat>
        class RefCountBaseGC
        {
        public:
            void Release() const
            {
                if ((RefCount & Mask_RefCount) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

        private:
            enum { Mask_RefCount = 0x3FFFFF };

            void ReleaseInternal() const;

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            mutable unsigned RefCount;
        };

        template<class T>
        class SPtr
        {
        public:
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            T* pObject;
        };
    } }

    namespace GFx
    {
        class ASStringNode;

        namespace AS3
        {
            namespace Instances { namespace fl
            {
                class Namespace : public RefCountBaseGC<328>
                {
                };
            } }

            template<class T, int Stat>
            class AbcMultinameHash
            {
            public:
                struct Key
                {
                    ASStringNode* pName;
                    const void*   pNs;
                };
            };
        }
    }

    typedef HashNode<GFx::AS3::AbcMultinameHash<GFx::AS3::SPtr<GFx::AS3::Instances::fl::Namespace>, 340>::Key, GFx::AS3::SPtr<GFx::AS3::Instances::fl::Namespace>, FixedSizeHash<GFx::AS3::AbcMultinameHash<GFx::AS3::SPtr<GFx::AS3::Instances::fl::Namespace>, 340>::Key> > NodeType;
    template void HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>::Clear();
}
}   // namespace f4m_1420847c0

// @f4 0x142084810
namespace f4m_142084810 {
struct RefCounted_142084670;
struct RefTarget_1420813c0;

struct OtherObject_142084810
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    int32_t refCount;               
};

struct TaggedObject_142084810
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint32_t refCount;              
};

struct Context_142084810
{
    int64_t state;                  
    uint64_t unk08;                 
    OtherObject_142084810* other;   
    uintptr_t taggedPtr;            
};
void FUN_1420c6790(RefCounted_142084670*);
void FUN_1421aca00(RefTarget_1420813c0*);

void FUN_142084810(Context_142084810* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject_142084810* object = reinterpret_cast<TaggedObject_142084810*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                FUN_1420c6790((RefCounted_142084670*)object);
            }
        }
    }

    OtherObject_142084810* other = self->other;
    if (--other->refCount == 0)
        FUN_1421aca00((RefTarget_1420813c0*)other);

    self->state = -2;
}
}   // namespace f4m_142084810

// @f4 0x142084860
namespace f4m_142084860 {
struct RefCounted_142084670;
struct RefTarget_1420813c0;

struct OtherObject_142084860
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    int32_t refCount;               
};

struct TaggedObject_142084860
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint32_t refCount;              
};

struct Context_142084860
{
    int64_t state;                  
    uint64_t unk08;                 
    OtherObject_142084860* other;   
    uintptr_t taggedPtr;            
};
void FUN_1420c6790(RefCounted_142084670*);
void FUN_1421aca00(RefTarget_1420813c0*);

void FUN_142084860(Context_142084860* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject_142084860* object = reinterpret_cast<TaggedObject_142084860*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                FUN_1420c6790((RefCounted_142084670*)object);
            }
        }
    }

    OtherObject_142084860* other = self->other;
    if (--other->refCount == 0)
        FUN_1421aca00((RefTarget_1420813c0*)other);

    self->state = -2;
}
}   // namespace f4m_142084860

// @f4 0x1420848b0
namespace f4m_1420848b0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class FixedSizeHash
    {
    };

    template<class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        C First;
        U Second;
    };

    template<class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        // Destroys the value and marks the entry empty.
        // src: PC_PDB_2019 0x1420848b0
        void Clear()
        {
            Value.~C();
            NextInChain = (UPInt)-2;
        }

        UPInt NextInChain;
        UPInt HashValue;
        C     Value;
    };

    namespace GFx { namespace AS3
    {
        template<int Stat>
        class RefCountBaseGC
        {
        public:
            void Release() const
            {
                if ((RefCount & Mask_RefCount) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

        private:
            enum { Mask_RefCount = 0x3FFFFF };

            void ReleaseInternal() const;

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            mutable unsigned RefCount;
        };

        template<class T>
        class SPtr
        {
        public:
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            T* pObject;
        };
    } }

    namespace GFx { namespace AS3
    {
        namespace Abc
        {
            class MbiInd
            {
            public:
                int Ind;
            };
        }

        namespace InstanceTraits
        {
            class Traits : public RefCountBaseGC<328>
            {
            };
        }
    } }

    typedef HashNode<GFx::AS3::Abc::MbiInd, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits>, FixedSizeHash<GFx::AS3::Abc::MbiInd> > NodeType;
    template void HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>::Clear();
}
}   // namespace f4m_1420848b0

// @f4 0x142084900
namespace f4m_142084900 {
struct RefTarget_1420813c0;
void FUN_1421aca00(RefTarget_1420813c0*);

struct Handle_142084900
{
    uint64_t unk00;
    struct Block_142084900* block;
};

struct Block_142084900
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void FUN_142084900(Handle_142084900* handle)
{
    Block_142084900* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        FUN_1421aca00((RefTarget_1420813c0*)block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_142084900

// @f4 0x142084930
namespace f4m_142084930 {
class HandleManager_142068630;
struct Object_142083be0;

struct ScopedHandle_142084930
{
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
    uint8_t owned;
};

class HandleManager_142084930
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* handle);
};

extern HandleManager_142068630* DAT_146577eb0;
void FUN_142067a20(Object_142083be0*);

void FUN_142084930(ScopedHandle_142084930* scoped)
{
    void* handle = scoped->handle;
    if (handle != 0)
    {
        if (scoped->owned != 0)
        {
            scoped->owned = 0;
            FUN_142067a20(reinterpret_cast<Object_142083be0*>(handle));
            (*reinterpret_cast<HandleManager_142084930**>(&DAT_146577eb0))->unk60(handle);
        }
        scoped->handle = 0;
        scoped->owned = 0;
        scoped->unk00 = 0xfffffffffffffffe;
        return;
    }
    scoped->owned = 0;
    scoped->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_142084930

// @f4 0x1420849b0
namespace f4m_1420849b0 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_142128e20(void*);

void FUN_1420849b0(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        FUN_142128e20(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1420849b0

// @f4 0x1420849e0
namespace f4m_1420849e0 {
struct RefTarget_1420813c0;
void FUN_1421aca00(RefTarget_1420813c0*);

struct Handle_1420849e0
{
    uint64_t unk00;
    struct Block_1420849e0* block;
};

struct Block_1420849e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void FUN_1420849e0(Handle_1420849e0* handle)
{
    Block_1420849e0* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        FUN_1421aca00((RefTarget_1420813c0*)block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_1420849e0

// @f4 0x142084a10
namespace f4m_142084a10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void FUN_142084a10(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace f4m_142084a10

// @f4 0x142084a40
namespace f4m_142084a40 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    unsigned char m8; // +0x8
};

void FUN_142068c40(void*);

void FUN_142084a40(Object* apArg1)
{
    FUN_142068c40(&apArg1->m8);
    apArg1->m0 = -2;
}
}   // namespace f4m_142084a40

// @f4 0x142084a90
namespace f4m_142084a90 {
class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Free(void* p);  // 60
};

extern MemoryHeap* DAT_146577eb0;  // Memory::pGlobalHeap

namespace Scaleform
{
	class WeakPtrProxy
	{
	public:
		void Release()
		{
			if (--RefCount == 0)
				DAT_146577eb0->Free(this);
		}
		int RefCount;  // 00
	};

	template <class C> class Ptr
	{
	public:
		void Clear();
		C* pObject;
	};

	// src: PC_PDB_2019 0x142084a90
	template <>
	void Ptr<WeakPtrProxy>::Clear()
	{
		if (pObject)
			pObject->Release();
		pObject = 0;
	}
}
}   // namespace f4m_142084a90

// @f4 0x142084b90
namespace f4m_142084b90 {
struct RefCounted_142084670;

struct CountedObject_142084b90
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint32_t count;                  
};

struct Handle_142084b90
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    CountedObject_142084b90* target; 
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    uint64_t unk58;                  
    uint64_t unk60;                  
    uint32_t unk68;                  
    uint8_t flag6c;                  
};
void FUN_1420c6790(RefCounted_142084670*);

void FUN_142084b90(Handle_142084b90* handle)
{
    handle->flag6c = 0;
    CountedObject_142084b90* target = handle->target;
    if (target == 0)
        return;

    if (((uintptr_t)target & 1) != 0)
    {
        handle->target = (CountedObject_142084b90*)((uintptr_t)target - 1);
    }
    else
    {
        uint32_t value = target->count;
        if ((value & 0x3fffff) != 0)
        {
            target->count = value - 1;
            FUN_1420c6790((RefCounted_142084670*)target);
        }
    }

    handle->target = 0;
}
}   // namespace f4m_142084b90

// @f4 0x142084bf0
namespace f4m_142084bf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1420cb400(void*, void*, int);
void FUN_14210ecb0(void*);

void FUN_142084bf0(Object* apArg1)
{
    FUN_1420cb400(apArg1, apArg1, 0);
    if (apArg1->m18 != 0)
    {
        FUN_14210ecb0(apArg1->m18);
    }
    apArg1->m18 = 0;
}
}   // namespace f4m_142084bf0

// @f4 0x142084c20
namespace f4m_142084c20 {
extern "C" void FUN_1420c7dc0(void* self, const void* buffer, unsigned __int64 count);

// src: PC_PDB_2019 0x142084c20
// Clears the socket buffer's array then tail-calls the base virtual.

struct ArrayDataBase
{
    void* data;
    unsigned __int64 size;
    unsigned __int64 capacityAndFlags;


};

class SocketBuffer
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();

    void Clear();

    char between[8];
    ArrayDataBase Data;
    int readPosition;
};

void SocketBuffer::Clear()
{
    ArrayDataBase* p = &Data;
    if (p->size > 0 && (p->capacityAndFlags & ~1ull) > 0)
        FUN_1420c7dc0(p, p, 0);
    p->size = 0;
    v10();
}
}   // namespace f4m_142084c20

// @f4 0x142084c70
namespace f4m_142084c70 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
    uint8_t pad41[0x17];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    unsigned char m70; // +0x70
    uint8_t pad71[0x1f];
    unsigned char m90; // +0x90
};

void FUN_142083f40(void*);
void FUN_142084320(void*);
void FUN_1420843d0(void*);
void FUN_1420cb580(void*, void*, int);
void FUN_1420cb710(void*, void*, int);

void FUN_142084c70(Object* apArg1)
{
    FUN_142083f40(&apArg1->m38);
    FUN_1420cb710(&apArg1->m40, &apArg1->m40, 0);
    FUN_1420cb580(&apArg1->m58, &apArg1->m58, 0);
    FUN_142084320(&apArg1->m70);
    FUN_1420843d0(&apArg1->m90);
}
}   // namespace f4m_142084c70

// @f4 0x142084cc0
namespace f4m_142084cc0 {
struct ActionEntry;
struct Object2;
struct Object3;
struct Object4;

struct ActionEntry
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x4];
    void* m10;
    Object2* m18;
    uint8_t pad20[0x18];
    int m38;
    uint8_t pad3c[0x4];
    Object3* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* DAT_146577eb0;
void FUN_1420c6790(void*);
void FUN_1420c6890(void*);
void FUN_14210ec90(void*);
void FUN_14210ecb0(void*);

void FUN_142084cc0(ActionEntry* apThis)
{
    apThis->m8 = 0;
    if (apThis->m10 != 0)
    {
        FUN_14210ecb0(apThis->m10);
    }
    (&apThis->m10)[0] = 0;
    if (apThis->m18 != 0)
    {
        if ((((unsigned __int64)apThis->m18) & 1) != 0)
        {
            apThis->m18 = (Object2*)((uint8_t*)apThis->m18 - 1);
        }
        else
        {
            if ((apThis->m18->m20 & 0x3fffff) != 0)
            {
                void* value3 = apThis->m18;
                apThis->m18->m20 = apThis->m18->m20 - 1;
                FUN_1420c6790(value3);
            }
        }
        (&apThis->m18)[0] = 0;
    }
    (&apThis->m58)[0] = 0;
    unsigned int value = apThis->m38;
    int low = value & 0x1f;
    if (low > 9)
    {
        uint8_t bit = (uint8_t)(value >> 9);
        if ((bit & 1) != 0)
        {
            void* value7 = apThis->m40;
            if (--apThis->m40->m0 == 0)
            {
                DAT_146577eb0->vf12(value7);
            }
            (&apThis->m38)[0] &= -0x220;
            apThis->m40 = 0;
            apThis->m48 = 0;
            apThis->m50 = 0;
        }
        else
        {
            FUN_1420c6890(&apThis->m38);
        }
    }
    (&apThis->m38)[0] &= -0x20;
    if (apThis->m60 != 0)
    {
        FUN_14210ec90(apThis->m60);
    }
    apThis->m60 = 0;
}
}   // namespace f4m_142084cc0

// @f4 0x142084d90
namespace f4m_142084d90 {
class HandleManager_142068630;

struct Allocator_142084d90
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* memory);
};

extern HandleManager_142068630* DAT_146577eb0;

struct PoolElement_142084d90
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
    uint64_t unk48;     
    uint64_t unk50;     
    uint64_t unk58;     
    uint64_t unk60;     
    uint64_t unk68;     
    uint64_t unk70;     
    uint64_t unk78;     
    uint64_t unk80;     
};

void FUN_14206bb00(PoolElement_142084d90* element);

struct PoolState_142084d90
{
    uint64_t unk00;                     
    uint64_t mask;                      
    uint64_t count;                     
    uint64_t unk18;                     
    PoolElement_142084d90** chunks;     
};

void FUN_142084d90(PoolState_142084d90* self)
{
    uint64_t chunkCount = (&self->count)[0];
    if (chunkCount != 0)
    {
        PoolElement_142084d90** chunk = &self->chunks[chunkCount - 1];
        uint64_t mask = self->mask;
        uint64_t fullChunks = mask != 0 ? (mask >> 6) : 0;

        do
        {
            --self->count;
            uint64_t remaining = self->count;
            uint64_t toDestroy;
            if (remaining < fullChunks)
                toDestroy = 64;
            else if (remaining == fullChunks)
                toDestroy = (uint32_t)self->mask & 0x3f;
            else
                toDestroy = 0;

            PoolElement_142084d90* element = *chunk - 1 + toDestroy;
            while (toDestroy != 0)
            {
                FUN_14206bb00(element);
                --element;
                --toDestroy;
            }

            (*reinterpret_cast<Allocator_142084d90**>(&DAT_146577eb0))->unk60(*chunk);
            --chunk;
        } while (self->count != 0);

        --self->count;
        (*reinterpret_cast<Allocator_142084d90**>(&DAT_146577eb0))->unk60(self->chunks);
    }

    self->unk18 = 0;
    self->count = 0;
    self->mask = 0;
    self->chunks = 0;
}
}   // namespace f4m_142084d90

// @f4 0x142084ef0
namespace f4m_142084ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_1421e84a0(void*);
void FUN_1422054c0(void*, void*);

void FUN_142084ef0(Object* apArg1)
{
    FUN_1422054c0(&apArg1->md8, apArg1);
    FUN_1421e84a0(apArg1);
}
}   // namespace f4m_142084ef0

// @f4 0x142084f20
namespace f4m_142084f20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    Object3* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    uint8_t pad8[0xd0];
    unsigned char md8; // +0xd8
};

void FUN_1420caf10(void*, void*, int);
void FUN_1421e84a0(void*);
void FUN_1422054c0(void*, void*);

void FUN_142084f20(Object* apArg1)
{
    void* value = apArg1->m10->m50;
    FUN_1422054c0(&apArg1->m10->m50->md8, apArg1->m10->m50);
    FUN_1421e84a0(value);
    apArg1->m10->m50->vf75();
    apArg1->m10->m50->vf60();
    FUN_1420caf10(&apArg1->m10->m58, &apArg1->m10->m58, 0);
}
}   // namespace f4m_142084f20

// @f4 0x142084fb0
namespace f4m_142084fb0 {
namespace Scaleform { namespace GFx {

class MovieDefImpl;

namespace AS3 {

struct DefImplHolder
{
    char pad00[0x170];
    MovieDefImpl* pDefImpl;                 // 0x170
};

struct TraitsOwner
{
    char pad00[0x98];
    DefImplHolder* pHolder;                 // 0x98

    bool IsFor(MovieDefImpl* defimpl) const { return pHolder->pDefImpl == defimpl; }
};

class Traits
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual TraitsOwner* GetOwner();        // 0x38
};

class Value
{
public:
    enum Kind { kObject = 10, kClass = 12, kFunction = 13, kThunk = 14, kThunkFunction = 15 };

    unsigned Flags;
    char pad04[0x0c];
    void* pObject;                          // 0x10
    char pad18[0x20 - 0x18];

    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        unsigned kind = GetKind();
        return (kind - kClass <= 3 || kind == kObject) && pObject == 0;
    }
};

class VM
{
public:
    Traits& GetValueTraits(const Value& v) const;
};

struct ASMovieRoot
{
    char pad00[0x48];
    VM* pVM;                                // 0x48
};

namespace Instances { namespace fl_utils {
class Timer
{
public:
    char pad00[0x28];
    Traits* pTraits;                        // 0x28
};
}}

}

class MovieImpl
{
public:
    char pad00[0x18];
    AS3::ASMovieRoot* pASMovieRoot;         // 0x18
};

class ASIntervalTimerIntf
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Clear();                   // 0x20
};

namespace AS3 {

// src: RTTI
class IntervalTimer : public ASIntervalTimerIntf
{
public:
    virtual bool ClearFor(MovieImpl* proot, MovieDefImpl* defimpl);

    char pad08[0x10 - 0x8];
    Value Function;                         // 0x10
    Instances::fl_utils::Timer* TimerObj;   // 0x30
};

// src: PC_PDB_2019 0x142084fb0
bool IntervalTimer::ClearFor(MovieImpl* proot, MovieDefImpl* defimpl)
{
    if (!Function.IsNullObject())
    {
        Traits& traits = proot->pASMovieRoot->pVM->GetValueTraits(Function);
        TraitsOwner* owner = traits.GetOwner();
        if (owner && owner->IsFor(defimpl))
        {
            Clear();
            return true;
        }
    }
    if (TimerObj)
    {
        TraitsOwner* owner = TimerObj->pTraits->GetOwner();
        if (owner && owner->IsFor(defimpl))
        {
            Clear();
            return true;
        }
    }
    return false;
}

}}}
}   // namespace f4m_142084fb0
