// src/f4staging/f4blk_142120000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x142127000
namespace f4m_142127000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142eb9d80[];
void FUN_142122aa0(void*, void*);

void* FUN_142127000(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eb9d80;
    FUN_142122aa0(&apArg1->m20, &apArg2->m20);
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_142127000

// @f4 0x142127050
namespace f4m_142127050 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142eb9d80[];
void FUN_142122ec0(void*);

void* FUN_142127050(Object* apArg1)
{
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eb9d80;
    FUN_142122ec0(&apArg1->m20);
    apArg1->m10 = 1;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_142127050

// @f4 0x142127090
namespace f4m_142127090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* FUN_142127090(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2->m8);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142127090

// @f4 0x1421270d0
namespace f4m_1421270d0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*, void*);
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* FUN_1421270d0(Object2* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg3, apArg3);
    }
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421270d0

// @f4 0x142127120
namespace f4m_142127120 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_142127120(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_142127120

// @f4 0x142127130
namespace f4m_142127130 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x142127130 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb9dc8[];
uint8_t* FUN_1421272a0(uint8_t*, uint8_t*);

struct Vol142127130_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol142127130_18_uint64_t
{
    uint8_t pad0[0x18];
    uint64_t volatile f;
};

struct Vol142127130_20_uint8_t
{
    uint8_t pad0[0x20];
    uint8_t volatile f;
};

uint64_t FUN_142127130(uint8_t* a0, uint8_t a1)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol142127130_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eb9dc8;
    ((Vol142127130_18_uint64_t*)(a0))->f = (uint64_t)0;
    ((Vol142127130_20_uint8_t*)(a0))->f = a1;
    t0 = DAT_146577eb0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x50, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        r4 = FUN_1421272a0((uint8_t*)r2, a0);
        *(uint64_t*)(a0 + 0x10) = (uint64_t)r4;
        return (uint64_t)a0;
    } else {
        *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
        return (uint64_t)a0;
    }
}
}   // namespace f4m_142127130

// @f4 0x1421272a0
namespace f4m_1421272a0 {
// src: PC_PDB_2019 0x1421272a0 (Scaleform/GFx/GFx_Resource.cpp)

// Scaleform::GFx::ResourceWeakLib's virtual function table (no name in the shared map).
extern const void* const DAT_142eb9dd0[];
// The name of the image heap: "_ResourceLib_Images".
extern const char DAT_142eb9df0[];

namespace Scaleform {

typedef size_t UPInt;

// src: Scaleform (Lock)
class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// src: Scaleform (MemoryHeap, reduced to the virtual functions used here)
class MemoryHeap
{
public:
    enum HeapFlags
    {
        Heap_FixedGranularity = 0x4,
        Heap_UserDebug = 0x1000
    };

    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 0, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
        {
            Arena = arena;
            Flags = flags;
            MinAlign = minAlign;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            Limit = limit;
            HeapId = heapId;
        }

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

// src: Scaleform (HeapId)
enum HeapId
{
    HeapId_Images = 5
};

extern MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

// src: Scaleform (Ptr<C>, reduced)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}

    // Takes over the reference the object comes with.
    const Ptr<C>& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }

    C* pObject;
};

// src: Scaleform (RefCountImplCore)
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile int RefCount;      // 08
};

namespace GFx {

class ResourceWeakLib;

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLib)
class ResourceLib : public RefCountImplCore
{
public:
    bool IsDebugHeap() const { return DebugFlag; }

    ResourceWeakLib* pWeakLib;  // 10
    void* PinSet;               // 18
    bool DebugFlag;             // 20
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLibBase)
class __declspec(novtable) ResourceLibBase : public RefCountImplCore
{
public:
    // The derived library passes its own vtable.
    ResourceLibBase(const void* const* apVtable) { *reinterpret_cast<const void* const**>(this) = apVtable; }
};

// src: PC_PDB_2019 (HashSet: a single table pointer)
class ResourceNodeHashSet
{
public:
    ResourceNodeHashSet() : pTable(0) {}

    void* pTable;
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceWeakLib)
class __declspec(novtable) ResourceWeakLib : public ResourceLibBase
{
public:
    ResourceWeakLib(ResourceLib* pstrongLib) throw();

    ResourceLib* pStrongLib;            // 10
    Lock ResourceLock;                  // 18
    ResourceNodeHashSet Resources;      // 40
    Ptr<MemoryHeap> pImageHeap;         // 48
};

ResourceWeakLib::ResourceWeakLib(ResourceLib* pstrongLib) throw()
    : ResourceLibBase(DAT_142eb9dd0)
{
    pStrongLib = pstrongLib;

    unsigned flags = (pstrongLib && pstrongLib->IsDebugHeap()) ? MemoryHeap::Heap_UserDebug : 0;
    MemoryHeap::HeapDesc desc(flags | MemoryHeap::Heap_FixedGranularity, 64, 4096);
    desc.HeapId = HeapId_Images;
    pImageHeap = *DAT_146577eb0->CreateHeap(DAT_142eb9df0, desc);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421272a0

// @f4 0x142127380
namespace f4m_142127380 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142127380(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142127380

// @f4 0x1421273e0
namespace f4m_1421273e0 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class Memory
{
public:
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class C, int Id>
struct AllocatorGH {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

namespace GFx {
class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp {};
        void* pLib;
        void* pResource;
    };
};
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    ~HashSet();
};

typedef GFx::ResourceWeakLib::ResourceNode Node;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp NodeHash;

// src: PC_PDB_2019 0x1421273e0
template <>
HashSet<Node, NodeHash, NodeHash, AllocatorGH<Node, 2>, HashsetCachedEntry<Node, NodeHash> >::~HashSet()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            HashsetCachedEntry<Node, NodeHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Memory::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421273e0

// @f4 0x142127440
namespace f4m_142127440 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142127440(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142127440

// @f4 0x1421274a0
namespace f4m_1421274a0 {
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

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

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
    ~HashSetBase();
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

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x1421274a0
template <>
HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
             AllocatorGH<ResourceNode, 2>, ResourceEntry>::~HashSetBase()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1421274a0

// @f4 0x142127500
namespace f4m_142127500 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142127500(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142127500

// @f4 0x1421275e0
namespace f4m_1421275e0 {
struct RefCountedBlock_1421275e0
{
    uint64_t unk00;
    long refCount;
};

struct Owner_1421275e0
{
    uint8_t unk00[0x20];
    uintptr_t block;
};

struct Object_1421275e0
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
    virtual void unk60(void* block);
};

extern Object_1421275e0* DAT_146577eb0;

void FUN_14210eae0(Owner_1421275e0* owner);

void FUN_1421275e0(Owner_1421275e0* owner)
{
    RefCountedBlock_1421275e0* block = (RefCountedBlock_1421275e0*)(owner->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
        DAT_146577eb0->unk60(block);
    FUN_14210eae0(owner);
}
}   // namespace f4m_1421275e0

// @f4 0x142127620
namespace f4m_142127620 {
struct Object_1421275e0;

class Manager_142127620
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
    virtual void unk60(void* block);
};

extern Object_1421275e0* DAT_146577eb0;

struct TableEntry_142127620
{
    int64_t key;            
    uint64_t unk08;         
};

struct Table_142127620
{
    uint64_t unk00;                      
    uint64_t lastIndex;                  
    TableEntry_142127620 entries[1];     
};

struct TableRef_142127620
{
    Table_142127620* table;              

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry_142127620* entries = table->entries;
                if (entries[index].key != -2)
                    entries[index].key = -2;
            }
            if (table)
                ((Manager_142127620*)(*reinterpret_cast<void**>(&DAT_146577eb0)))->unk60(table);
            table = 0;
        }
    }
};

struct Object_142127620
{
    const void* vtable;                  
    uint64_t unk08;                      
    void* member10;                      
    TableRef_142127620 tableRef;         
};

extern const char DAT_142eb9dc8;

void FUN_1421291f0(void* member);
void FUN_14210ec90(void* member);
void FUN_14210ead0(void* object);

void FUN_142127620(Object_142127620* object)
{
    object->vtable = &DAT_142eb9dc8;

    if (object->member10)
    {
        FUN_1421291f0(object->member10);
        FUN_14210ec90(object->member10);
    }

    object->tableRef.Clear();

    FUN_14210ead0(object);
}
}   // namespace f4m_142127620

// @f4 0x1421276c0
namespace f4m_1421276c0 {
// Scaleform::GFx::ResourceLib::ResourceSlot's virtual table (it has no name in the shared symbol map)
extern const void* const DAT_142eb9dc0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // Scaleform's typed atomic operations (SF_Atomic.h): the raw 4-byte operation behind them
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* p, T val)
        {
            return _InterlockedExchangeAdd(p, val);
        }
    };

    template <int Size>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
    {
    };

    // Q14: the value goes to the raw type and back through a union, as the SDK does it; this spelling of the
    // string data's reference drop is what gives the game's choice of the saved registers
    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(C)> Ops;
        typedef typename Ops::T T;
        typedef volatile T* PT;

        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // Stand-in for Scaleform::MemoryHeap: only the free slot (0x60) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    // Q14: the virtual table pointer is a plain first member, so that ResourceSlot's destructor below can store the
    // table itself; the destructor of the base is called by its address (no name in the shared symbol map)
    class RefCountImplCore
    {
    public:
        void FUN_14210ead0();

        const void* const* vfptr;
        volatile int RefCount;
    };

    class RefCountVImpl
    {
    public:
        // RefCountVImpl::Release (called by its address: no name in the shared symbol map)
        void FUN_14210ec90();

        const void* const* vfptr;
        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            void Unlock() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    class String
    {
    public:
        // Q14: the reference count drops through the typed atomic helper; the result tells whether it reached zero
        struct DataDesc
        {
            bool Release()
            {
                return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
            }

            UPInt Size;
            volatile unsigned long RefCount;
        };

        // The two low bits of the data pointer carry the heap type
        DataDesc* GetData() const { return (DataDesc*)(pData & ~(UPInt)3); }

        UPInt pData;
    };

    // Stand-in for Scaleform::Event: only its destructor is reached here (called by its address)
    class Event
    {
    public:
        void FUN_14203b650();
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        template <class K>
        void RemoveAlt(const K& key);

        void* pTable;
    };

    namespace GFx
    {
        class Resource;

        // Stand-in for the library base of a resource: only the release notification (slot 1) is reached here
        class ResourceLibBase
        {
        public:
            virtual void vf00();
            virtual void RemoveResourceOnRelease(Resource* pres);
        };

        class Resource
        {
        public:
            virtual ~Resource();

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    if (pLib)
                    {
                        pLib->RemoveResourceOnRelease(this);
                        pLib = 0;
                    }
                    delete this;
                }
            }

            volatile long RefCount;
            ResourceLibBase* pLib;
        };

        class ResourceKey
        {
        public:
            typedef void* KeyHandle;

            // Stand-in for the key's interface: only the handle release (slot 2) is reached here
            class KeyInterface
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void Release(KeyHandle hdata);
            };

            KeyInterface* pKeyInterface;
            KeyHandle hKeyData;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        public:
            struct ResourceNode
            {
                struct HashOp
                {
                };
            };

            void* pStrongLib;
            Lock ResourceLock;
            HashSetBase<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };

        class ResourceLib
        {
        public:
            enum ResolveState
            {
                RS_Unbound,
                RS_Waiting,
                RS_Available,
                RS_Error
            };

            class ResourceSlot : public RefCountImplCore
            {
            public:
                ~ResourceSlot();

                Ptr<ResourceWeakLib> pLib;
                volatile ResolveState State;
                Resource* volatile pResource;
                ResourceKey Key;
                String ErrorMessage;
                Event ResolveComplete;
            };
        };

        // src: PC_PDB_2019 0x1421276c0
        // Drops the slot's resource or its table entry under the library's lock, then destroys the members in
        // reverse order (event, error message, key, library pointer) and the base.
        ResourceLib::ResourceSlot::~ResourceSlot()
        {
            // Q14: a virtual destructor begins by storing its own virtual table; the table has no name in the
            // shared symbol map, so the destructor is declared without the compiler's own store and writes it itself
            vfptr = DAT_142eb9dc0;

            {
                Lock::Locker lock(&pLib->ResourceLock);

                if (State == RS_Unbound)
                {
                    pLib->Resources.RemoveAlt(Key);
                }
                else if (pResource)
                {
                    pResource->Release();
                }

                lock.Unlock();
            }

            ResolveComplete.FUN_14203b650();

            String::DataDesc* pdesc = ErrorMessage.GetData();
            if (pdesc->Release())
                DAT_146577eb0->Free(pdesc);

            if (Key.pKeyInterface)
                Key.pKeyInterface->Release(Key.hKeyData);

            if (pLib.pObject)
                pLib.pObject->FUN_14210ec90();

            RefCountImplCore::FUN_14210ead0();
        }
    }
}
}   // namespace f4m_1421276c0

// @f4 0x142127940
namespace f4m_142127940 {
struct RefCounted_142127940 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
};

struct Holder_142127940 {
    RefCounted_142127940* ptr;
};

Holder_142127940* FUN_142127940(Holder_142127940* holder, RefCounted_142127940* value)
{
    RefCounted_142127940* current = holder->ptr;
    if (current)
        current->unk40();
    holder->ptr = value;
    return holder;
}
}   // namespace f4m_142127940

// @f4 0x142127980
namespace f4m_142127980 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};


void* FUN_142127980(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2->m8);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142127980

// @f4 0x142127aa0
namespace f4m_142127aa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    Object2* m8;
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(void*);
    uint8_t pad8[0x20];
    Object7* m28;
    void* m30;
};

struct Object3
{
    Object5* m0;
    void* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual bool vf5(void*, void*);
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual bool vf5(void*, void*);
};

struct StackObj20
{
    Object6* m0;
    void* m8;
};

bool FUN_142127aa0(Object* node, Object4* key)
{
    if (node->m0 == 0)
    {
        StackObj20 tmp;
        Object3* r = (Object3*)node->m8->vf1(&tmp);
        bool result;
        if (r->m0 != 0 && key->m0 != 0)
            result = r->m0->vf5(r->m8, key);
        else
            result = false;
        if (tmp.m0 != 0)
            tmp.m0->vf2(tmp.m8);
        return result;
    }
    else
    {
        Object7* res = node->m8->m28;
        if (res != 0 && key->m0 != 0)
            return res->vf5(node->m8->m30, key);
        return false;
    }
}
}   // namespace f4m_142127aa0

// @f4 0x142127ea0
namespace f4m_142127ea0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
    uint8_t padc[0x4];
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*);
};


void FUN_140003110(Object*);

Object* FUN_142127ea0(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            if (value->m10 != 0)
            {
                value->m10->vf1(value);
                value->m10 = 0;
            }
            value->vf0(1);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127ea0

// @f4 0x142127f10
namespace f4m_142127f10 {
struct Object;

struct Object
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

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142127f10(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127f10

// @f4 0x142127f50
namespace f4m_142127f50 {
struct Object;

struct Object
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

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142127f50(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127f50

// @f4 0x142127f90
namespace f4m_142127f90 {
struct Object;

struct Object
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

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142127f90(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127f90

// @f4 0x142127fd0
namespace f4m_142127fd0 {
struct Object;

struct Object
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

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142127fd0(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127fd0
