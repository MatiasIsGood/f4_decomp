// src/f4staging/f4blk_1421f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421f77c0
namespace f4m_1421f77c0 {
// Scaleform::HashSetBase<...>::setRawCapacity
void FUN_1421ff2d0(void* aSet, void* aMem, unsigned __int64 newCapacity);

struct ExpandTable  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;  // 0x00
    unsigned __int64 SizeMask;    // 0x08
};

struct ExpandHashSet  // src: PDB 1.10.155
{
    ExpandTable* pTable;  // 0x00
};

// Scaleform::HashSetBase<...>::CheckExpand  // src: PDB 1.10.155
void FUN_1421f77c0(ExpandHashSet* aSet, void* aMem)
{
    ExpandTable* pTable = aSet->pTable;
    if (pTable == nullptr)
    {
        FUN_1421ff2d0(aSet, aMem, 8);
        return;
    }
    unsigned __int64 sizeMask = pTable->SizeMask;
    if (5 * pTable->EntryCount > 4 * sizeMask + 4)
        FUN_1421ff2d0(aSet, aMem, 2 * sizeMask + 2);
}
}   // namespace f4m_1421f77c0

// @f4 0x1421f7810
namespace f4m_1421f7810 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421ff450(Container* object, void* context, uint64_t size);

void FUN_1421f7810(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421ff450(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421ff450(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7810

// @f4 0x1421f7860
namespace f4m_1421f7860 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421ff5b0(Container* object, void* context, uint64_t size);

void FUN_1421f7860(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421ff5b0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421ff5b0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7860

// @f4 0x1421f78b0
namespace f4m_1421f78b0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421ff730(Container* object, void* context, uint64_t size);

void FUN_1421f78b0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421ff730(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421ff730(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f78b0

// @f4 0x1421f7900
namespace f4m_1421f7900 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421ff8c0(Container* object, void* context, uint64_t size);

void FUN_1421f7900(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421ff8c0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421ff8c0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7900

// @f4 0x1421f7950
namespace f4m_1421f7950 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421ffa50(Container* object, void* context, uint64_t size);

void FUN_1421f7950(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421ffa50(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421ffa50(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7950

// @f4 0x1421f79a0
namespace f4m_1421f79a0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421ffbf0(Container* object, void* context, uint64_t size);

void FUN_1421f79a0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421ffbf0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421ffbf0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f79a0

// @f4 0x1421f79f0
namespace f4m_1421f79f0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

struct GlobalHeap
{
    static MemoryHeap& get() { return *DAT_146577eb0; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};
template <class T> struct FixedSizeHash {};

class RefCountBase
{
public:
    virtual ~RefCountBase();
    virtual void AddRef();
    virtual void Release();
};

namespace Render {

class MeshProviderBase { public: virtual void Slot0(); char pad[8]; };

class ShapeMeshProvider : public MeshProviderBase, public RefCountBase
{
};

}

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }
    T* pObject;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, FixedSizeHash<Render::ShapeMeshProvider*> > ProviderNode_1421f79f0;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    ProviderNode_1421f79f0 value;   // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f79f0
template <>
void HashSetBase<ProviderNode_1421f79f0, ProviderNode_1421f79f0::NodeHashF, ProviderNode_1421f79f0::NodeAltHashF,
                 AllocatorLH<Render::ShapeMeshProvider*, 2>, HashsetCachedNodeEntry<ProviderNode_1421f79f0, ProviderNode_1421f79f0::NodeHashF> >::Clear()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421f79f0

// @f4 0x1421f7a80
namespace f4m_1421f7a80 {
struct MemoryManager_1421f7e50;

class MemoryManager_1421f7a80 {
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

struct Slot_1421f7a80 {
    int64_t key;            
    uint64_t unk08;         
    uint32_t handle;        
    uint32_t unk24;         
    void* object;           
};

struct Table_1421f7a80 {
    uint64_t unk00;         
    uint64_t lastIndex;     
    Slot_1421f7a80 slots[1];    
};

class HandleManager_1421f7a80;
extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_142128e20(void* object);

void FUN_1421f7a80(Table_1421f7a80** self)
{
    Table_1421f7a80* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1421f7a80* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    FUN_142128e20(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager_1421f7a80*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f7a80

// @f4 0x1421f7b10
namespace f4m_1421f7b10 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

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

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7b10
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<GFx::ResourceId, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace f4m_1421f7b10

// @f4 0x1421f7bb0
namespace f4m_1421f7bb0 {
// src: PC_PDB_2019 0x1421f7bb0

namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SPInt;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void Free(void* apMemory);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* apMemory)
        {
            if (apMemory)
                DAT_146577eb0->Free(apMemory);
        }
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        ~String()
        {
            GetData()->Release();
        }

        struct NoCaseHashFunctor
        {
        };

        UPInt HeapTypeData;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;

        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };
    };

    template <class T, int StatId>
    struct AllocatorGH
    {
        static void Free(void* apMemory)
        {
            Memory::Free(apMemory);
        }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;

        bool IsEmpty() const
        {
            return NextInChain == -2;
        }

        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return reinterpret_cast<Entry*>(pTable + 1)[index];
        }

        void Clear();

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = NULL;
        }
    }

    typedef HashNode<String, bool, String::NoCaseHashFunctor> NoCaseBoolNode;
    template class HashSetBase<NoCaseBoolNode, NoCaseBoolNode::NodeHashF, NoCaseBoolNode::NodeAltHashF, AllocatorGH<bool, 2>,
        HashsetCachedNodeEntry<NoCaseBoolNode, NoCaseBoolNode::NodeHashF> >;
}
}   // namespace f4m_1421f7bb0

// @f4 0x1421f7c50
namespace f4m_1421f7c50 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7c50
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<unsigned int, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace f4m_1421f7c50

// @f4 0x1421f7da0
namespace f4m_1421f7da0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

struct GlobalHeap
{
    static MemoryHeap& get() { return *DAT_146577eb0; }
};

struct StrData_1421f7da0
{
    uintptr_t size;
    long refCount;
    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            GlobalHeap::get().Free(this);
    }
};

struct Str_1421f7da0
{
    StrData_1421f7da0* GetData() const { return (StrData_1421f7da0*)(pData & ~(uintptr_t)3); }
    void Destroy() { GetData()->Release(); }
    uintptr_t pData;
};

struct Entry_1421f7da0
{
    bool IsEmpty() const { return nextInChain == (int64_t)-2; }
    void Clear() { value.Destroy(); nextInChain = (int64_t)-2; }
    int64_t nextInChain;
    uint64_t hashValue;
    Str_1421f7da0 value;
};

struct Table_1421f7da0
{
    uint64_t entryCount;
    uint64_t sizeMask;
    Entry_1421f7da0 entries[1];
};

class Set_1421f7da0
{
public:
    void FUN_1421f7da0();
    static void FreeTable(void* p)
    {
        if (p)
            GlobalHeap::get().Free(p);
    }

    Table_1421f7da0* pTable;
};

// src: PC_PDB_2019 0x1421f7da0
void Set_1421f7da0::FUN_1421f7da0()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry_1421f7da0& e = pTable->entries[i];
            if (!e.IsEmpty())
                e.Clear();
        }
        FreeTable(pTable);
        pTable = 0;
    }
}
}   // namespace f4m_1421f7da0

// @f4 0x1421f7e50
namespace f4m_1421f7e50 {
struct MemoryManagerVtbl_1421f7e50;

struct MemoryManager_1421f7e50
{
    MemoryManagerVtbl_1421f7e50* vtbl;
};

struct MemoryManagerVtbl_1421f7e50
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_1421f7e50* self, void* block);
};

struct RefCountedBlock_1421f7e50
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7e50
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f7e50* block;
};

extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_1421f7e50(SharedHandle_1421f7e50* handle)
{
    RefCountedBlock_1421f7e50* block = (RefCountedBlock_1421f7e50*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        DAT_146577eb0->vtbl->unk60(DAT_146577eb0, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7e50

// @f4 0x1421f7e90
namespace f4m_1421f7e90 {
typedef void (*Callback1V)(uint64_t);

void FUN_1421f7e90(uint64_t *argument1)
{
  int64_t value1;

  value1 = argument1[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = 0xfffffffffffffffe;
  return;
}
}   // namespace f4m_1421f7e90

// @f4 0x1421f7ec0
namespace f4m_1421f7ec0 {
struct MemoryManagerVtbl_1421f7ec0;

struct MemoryManager_1421f7ec0
{
    MemoryManagerVtbl_1421f7ec0* vtbl;
};

struct MemoryManagerVtbl_1421f7ec0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_1421f7ec0* self, void* block);
};

struct RefCountedBlock_1421f7ec0
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7ec0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern MemoryManager_1421f7ec0* DAT_146577eb0;

void FUN_1421f7ec0(SharedHandle_1421f7ec0* handle)
{
    RefCountedBlock_1421f7ec0* block = (RefCountedBlock_1421f7ec0*)(handle->unk18 & 0xFFFFFFFFFFFFFFFCull);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        DAT_146577eb0->vtbl->unk60(DAT_146577eb0, block);
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
    else
    {
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
}
}   // namespace f4m_1421f7ec0

// @f4 0x1421f7f00
namespace f4m_1421f7f00 {
struct MemoryManager_1421f7e50;

struct MemoryManagerVtbl_1421f7f00;

struct MemoryManager_1421f7f00
{
    MemoryManagerVtbl_1421f7f00* vtbl;
};

struct MemoryManagerVtbl_1421f7f00
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_1421f7f00* self, void* block);
};

struct RefCountedBlock_1421f7f00
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7f00
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f7f00* block;
};

extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_1421f7f00(SharedHandle_1421f7f00* handle)
{
    RefCountedBlock_1421f7f00* block = (RefCountedBlock_1421f7f00*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        (*reinterpret_cast<MemoryManager_1421f7f00**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<MemoryManager_1421f7f00**>(&DAT_146577eb0)), block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7f00

// @f4 0x1421f7f40
namespace f4m_1421f7f40 {
struct MemoryManagerVtbl_1421f7f40;

struct MemoryManager_1421f7f40
{
    MemoryManagerVtbl_1421f7f40* vtbl;
};

struct MemoryManagerVtbl_1421f7f40
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_1421f7f40* self, void* block);
};

struct RefCountedBlock_1421f7f40
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7f40
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f7f40* block;
};

extern MemoryManager_1421f7f40* DAT_146577eb0;

void FUN_1421f7f40(SharedHandle_1421f7f40* handle)
{
    RefCountedBlock_1421f7f40* block = (RefCountedBlock_1421f7f40*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        DAT_146577eb0->vtbl->unk60(DAT_146577eb0, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7f40

// @f4 0x1421f7f80
namespace f4m_1421f7f80 {
struct MemoryManager_1421f7e50;

struct RefBlock_1421f7f80 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Holder_1421f7f80 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t taggedRef;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_142128e20(void* p);

void FUN_1421f7f80(Holder_1421f7f80* holder)
{
    if (holder->unk18 == 0 && holder->unk20 != 0)
        FUN_142128e20(holder->unk20);

    RefBlock_1421f7f80* block = (RefBlock_1421f7f80*)(holder->taggedRef & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        void* mgr = DAT_146577eb0;
        void** vtable = *(void***)mgr;
        ((void (*)(void*))vtable[12])(mgr);
    }

    holder->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_1421f7f80

// @f4 0x1421f7fd0
namespace f4m_1421f7fd0 {
struct RefCounted_1421f7fd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

void FUN_142128e20(void* ptr);

void FUN_1421f7fd0(RefCounted_1421f7fd0* object)
{
    if (object->unk10 == 0)
    {
        void* ptr = object->unk18;
        if (ptr != 0)
            FUN_142128e20(ptr);
        object->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        object->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7fd0
