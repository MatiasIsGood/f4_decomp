// src/f4staging/f4blk_142060000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420690a0
namespace f4m_1420690a0 {
// src: reasoned name unknown; kept as the placeholder (Scaleform::HashSetBase<HashNode<UInt32, SPtr<Function>>...>'s
// destructor): releases every stored function pointer and frees the table.

namespace Scaleform
{
namespace GFx
{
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
}
}
}

typedef Scaleform::GFx::AS3::RefCountBaseGC<328> Traits1420690a0;

class MemoryHeap1420690a0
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
    virtual void Free(void* p);
};

extern MemoryHeap1420690a0* DAT_146577eb0;   // Scaleform's global heap

// SPtr: bit 0 set marks a pointer that holds no reference.
struct FunctionPtr1420690a0
{
    ~FunctionPtr1420690a0()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (Traits1420690a0*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    Traits1420690a0* pObject;
};

struct Entry1420690a0
{
    bool IsEmpty() const { return NextInChain == -2; }
    void Free()
    {
        Value.~FunctionPtr1420690a0();
        NextInChain = -2;
    }

    intptr_t NextInChain;
    size_t HashValue;
    uint32_t Key;
    FunctionPtr1420690a0 Value;
};

struct Table1420690a0
{
    size_t EntryCount;
    size_t SizeMask;
    Entry1420690a0 Entries[1];
};

struct HashSet1420690a0
{
    void FUN_1420690a0();

    Table1420690a0* pTable;
};

void HashSet1420690a0::FUN_1420690a0()
{
    if (pTable)
    {
        size_t n = pTable->SizeMask;
        for (size_t i = 0; i <= n; i++)
        {
            Entry1420690a0* e = &pTable->Entries[i];
            if (!e->IsEmpty())
                e->Free();
        }
        DAT_146577eb0->Free(pTable);
        pTable = 0;
    }
}
}   // namespace f4m_1420690a0

// @f4 0x142069150
namespace f4m_142069150 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142069150
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142069150* data;
};

void FUN_142069150(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142069150

// @f4 0x1420691b0
namespace f4m_1420691b0 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct WideTableEntry
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry entries[1];
};

struct WideTableOwner
{
    TableData_1420691b0* data;
};

void FUN_1420691b0(WideTableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            DAT_146577eb0->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_1420691b0

// @f4 0x142069210
namespace f4m_142069210 {
class HandleManager_142068630;

class MemoryManager_142069210 {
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

struct Object_142069210;

struct Slot_142069210 {
    int64_t key;                     
    uint64_t unk08;                  
    Object_142069210* obj;           
    uint64_t unk18;                  
};

struct Table_142069210 {
    uint64_t unk00;                  
    uint64_t lastIndex;              
    Slot_142069210 slots[1];         
};

class HandleManager_142069210;

extern HandleManager_142068630* DAT_146577eb0;

void FUN_142128e20(Object_142069210* obj);

void FUN_142069210(Table_142069210** self)
{
    Table_142069210* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142069210& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object_142069210* obj = slot.obj;
                if (obj)
                    FUN_142128e20(obj);
                slot.key = -2;
            }
        }
        ((MemoryManager_142069210*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142069210

// @f4 0x1420692a0
namespace f4m_1420692a0 {
// src: PC_PDB_2019 0x1420692a0
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, AS3::Value>>::~HashSetBase: destroys all used nodes, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
// The dynamic-attribute node record (destructor at 0x142068ad0).
struct Record142068ad0
{
    ~Record142068ad0();

    uint8_t data[0x30];
};

class Value
{
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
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

    GFx::AS3::Record142068ad0 kRecord;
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

    void Clear()
    {
        if (pTable)
        {
            unsigned __int64 i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Object::DynAttrsKey, GFx::AS3::Value, GFx::AS3::Object::DynAttrsKey::HashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::AS3::Object::DynAttrsKey, 2> SetAllocator;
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
}   // namespace f4m_1420692a0

// @f4 0x142069330
namespace f4m_142069330 {
class HandleManager_142068630;

class MemoryManager_142069330 {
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

void FUN_1420c6790(void* obj);

struct Slot_142069330 {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t ref;
};

struct Table_142069330 {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot_142069330 slots[1];
};

void FUN_142069330(Table_142069330** self)
{
    Table_142069330* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142069330& slot = (*self)->slots[index];
            if (slot.key != -2) {
                uint64_t ref = slot.ref;
                if (ref) {
                    if (ref & 1) {
                        --ref;
                        slot.ref = ref;
                    } else {
                        uint32_t count = *(uint32_t*)(ref + 0x20);
                        if (count & 0x3fffff) {
                            --count;
                            *(uint32_t*)(ref + 0x20) = count;
                            FUN_1420c6790((void*)ref);
                        }
                    }
                }
                slot.key = -2;
            }
        }
        (*reinterpret_cast<MemoryManager_142069330**>(&DAT_146577eb0))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142069330

// @f4 0x142069560
namespace f4m_142069560 {
class HandleManager_142068630;
struct RefObject_1420695f0;

class MemoryManager_142069560 {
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

struct RefCounted_142069560 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;   
};

struct Slot_142069560 {
    int64_t key;                    
    RefCounted_142069560* value;    
    uint64_t unk10;
};

struct Table_142069560 {
    uint64_t unk00;
    uint64_t lastIndex;             
    Slot_142069560 slots[1];        
};
void FUN_1421aca00(RefObject_1420695f0*);

void FUN_142069560(Table_142069560** self)
{
    Table_142069560* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142069560& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefCounted_142069560* value = slot.value;
                if (value) {
                    if (--value->refCount == 0)
                        FUN_1421aca00((RefObject_1420695f0*)value);
                }
                slot.key = -2;
            }
        }
        ((MemoryManager_142069560*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142069560

// @f4 0x1420695f0
namespace f4m_1420695f0 {
class HandleManager_142068630;

class MemoryManager_1420695f0 {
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

class HandleManager_1420695f0;

extern HandleManager_142068630* DAT_146577eb0;

struct RefObject_1420695f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Slot_1420695f0 {
    int64_t key;
    RefObject_1420695f0* obj;
    uint64_t unk10;
};

struct Table_1420695f0 {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot_1420695f0 slots[1];
};

void FUN_1421aca00(RefObject_1420695f0* obj);

void FUN_1420695f0(Table_1420695f0** self)
{
    Table_1420695f0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1420695f0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefObject_1420695f0* obj = slot.obj;
                if (--obj->refCount == 0)
                    FUN_1421aca00(obj);
                slot.key = -2;
            }
        }
        ((MemoryManager_1420695f0*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1420695f0

// @f4 0x142069680
namespace f4m_142069680 {
class Allocator_142069680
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
    virtual void Free(void* block);     // 0x60
};

extern Allocator_142069680* DAT_146577eb0;

struct Value_142069680
{
    char data[0x18];
};

struct Entry_142069680
{
    uint64_t key;                       // 0x00
    uint64_t mask;                      // 0x08 (header of the first entry)
    int64_t next;                       // 0x10
    Value_142069680 value;              // 0x18
};

struct Table_142069680
{
    Entry_142069680* entries;
};

void FUN_142068c40(Value_142069680* value);

void FUN_142069680(Table_142069680* table)
{
    if (table->entries)
    {
        uint64_t mask = table->entries->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry_142069680* entry = &table->entries[i];
            if (entry->next != -2)
            {
                FUN_142068c40(&entry->value);
                entry->next = -2;
            }
        }
        DAT_146577eb0->Free(table->entries);
        table->entries = 0;
    }
}
}   // namespace f4m_142069680

// @f4 0x142069710
namespace f4m_142069710 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void Pad00() = 0;
    virtual void Pad08() = 0;
    virtual void Pad10() = 0;
    virtual void Pad18() = 0;
    virtual void Pad20() = 0;
    virtual void Pad28() = 0;
    virtual void Pad30() = 0;
    virtual void Pad38() = 0;
    virtual void Pad40() = 0;
    virtual void Pad48() = 0;
    virtual void Pad50() = 0;
    virtual void Pad58() = 0;
    virtual void Free(void* ptr) = 0;
};

} // namespace Scaleform

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

namespace GFx {
namespace AS3 {

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFF) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint8_t pad00[0x20];
    mutable uint32_t RefCount;
};

namespace Abc {
    class MbiInd {
    public:
        int32_t Value;
    };
}

namespace InstanceTraits {
    class Traits : public RefCountBaseGC<328> {};
}

template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

} // namespace AS3
} // namespace GFx

template <class T>
class FixedSizeHash {};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorLH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() {
        Value.~T();
        NextInChain = -2;
    }

    ptrdiff_t NextInChain;
    size_t HashValue;
    T Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    ~HashSetBase();

    TableType* pTable;
};

// src: PC_PDB_2019 0x142069710
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
HashSetBase<C, HashF, AltHashF, Allocator, Entry>::~HashSetBase() {
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry& e = E(i);
            if (!e.IsEmpty()) {
                e.Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
        pTable = 0;
    }
}

typedef HashNode<GFx::AS3::Abc::MbiInd, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits>, FixedSizeHash<GFx::AS3::Abc::MbiInd> > TargetNode;
template HashSetBase<
    TargetNode,
    TargetNode::NodeHashF,
    TargetNode::NodeAltHashF,
    AllocatorLH<GFx::AS3::Abc::MbiInd, 340>,
    HashsetCachedNodeEntry<TargetNode, TargetNode::NodeHashF>
>::~HashSetBase();

} // namespace Scaleform
}   // namespace f4m_142069710

// @f4 0x1420697c0
namespace f4m_1420697c0 {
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
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetEntry {};

namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();     // 0x1421aca00
    char pad00[0x18];
    int32_t RefCount;               // 0x18
    uint32_t HashFlags;             // 0x1c
};

namespace AS3 { class ASStringNodePtrHashFunc {}; }

}

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        T* p = pObject;
        if (p && --p->RefCount == 0)
            p->ReleaseNode();
    }
    T* pObject;
};

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    Ptr<GFx::ASStringNode> value;   // 0x08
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
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1420697c0
template <>
HashSetBase<Ptr<GFx::ASStringNode>, GFx::AS3::ASStringNodePtrHashFunc, GFx::AS3::ASStringNodePtrHashFunc,
            AllocatorLH<Ptr<GFx::ASStringNode>, 340>, HashsetEntry<Ptr<GFx::ASStringNode>, GFx::AS3::ASStringNodePtrHashFunc> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetTable* table = pTable;
            if (table->entries[i].nextInChain != -2)
            {
                table->entries[i].value.~Ptr();
                table->entries[i].nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1420697c0

// @f4 0x142069850
namespace f4m_142069850 {
struct Allocator_142069850
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_142069850* DAT_146577eb0;

// An object counted in the low 22 bits of its flags word.
struct Counted_142069850
{
    void FUN_1420c6790(); // called after a reference is dropped

    uint8_t  unk00[0x20];
    uint32_t flags; // 0x20
};

struct Slot_142069850
{
    uint64_t key; // 0xFFFFFFFFFFFFFFFE when the slot is empty
    uint64_t unk08;
    uint64_t value; // 0x10, a counted object, or an odd number
};

struct Table_142069850
{
    uint64_t       unk00;
    uint64_t       mask;  // 0x08, slot count minus one
    Slot_142069850 slots[1]; // 0x10
};

struct Map_142069850
{
    void FUN_142069850();

    Table_142069850* table; // 0x00
};

// Releases every slot's value, empties the slots and frees the table.
void Map_142069850::FUN_142069850()
{
    if (table)
    {
        uint64_t last = table->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            Slot_142069850& slot = table->slots[i];
            if (slot.key != 0xFFFFFFFFFFFFFFFE)
            {
                if (slot.value)
                {
                    if (slot.value & 1)
                    {
                        slot.value -= 1;
                    }
                    else
                    {
                        Counted_142069850* object = reinterpret_cast<Counted_142069850*>(slot.value);
                        if (object->flags & 0x3FFFFF)
                        {
                            object->flags -= 1;
                            object->FUN_1420c6790();
                        }
                    }
                }
                slot.key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        DAT_146577eb0->Free(table);
        table = NULL;
    }
}
}   // namespace f4m_142069850

// @f4 0x142069900
namespace f4m_142069900 {
struct Allocator_142069900
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_142069900* DAT_146577eb0;

// An object counted in the low 22 bits of its flags word.
struct Counted_142069900
{
    void FUN_1420c6790(); // called after a reference is dropped

    uint8_t  unk00[0x20];
    uint32_t flags; // 0x20
};

struct Slot_142069900
{
    uint64_t key; // 0xFFFFFFFFFFFFFFFE when the slot is empty
    uint64_t unk08;
    uint64_t value; // 0x10, a counted object, or an odd number
};

struct Table_142069900
{
    uint64_t       unk00;
    uint64_t       mask;  // 0x08, slot count minus one
    Slot_142069900 slots[1]; // 0x10
};

struct Map_142069900
{
    void FUN_142069900();

    Table_142069900* table; // 0x00
};

// Releases every slot's value, empties the slots and frees the table.
void Map_142069900::FUN_142069900()
{
    if (table)
    {
        uint64_t last = table->mask;
        for (uint64_t i = 0; i <= last; ++i)
        {
            Slot_142069900& slot = table->slots[i];
            if (slot.key != 0xFFFFFFFFFFFFFFFE)
            {
                if (slot.value)
                {
                    if (slot.value & 1)
                    {
                        slot.value -= 1;
                    }
                    else
                    {
                        Counted_142069900* object = reinterpret_cast<Counted_142069900*>(slot.value);
                        if (object->flags & 0x3FFFFF)
                        {
                            object->flags -= 1;
                            object->FUN_1420c6790();
                        }
                    }
                }
                slot.key = 0xFFFFFFFFFFFFFFFE;
            }
        }
        DAT_146577eb0->Free(table);
        table = NULL;
    }
}
}   // namespace f4m_142069900

// @f4 0x1420699b0
namespace f4m_1420699b0 {
struct Counted_1420699b0
{
    char pad00[0x18];
    int32_t refCount;   // 0x18
};

struct Slot_1420699b0
{
    int64_t key;                  // 0x00: -2 marks a free slot
    void* data;                   // 0x08
    Counted_1420699b0* value;     // 0x10
};

struct SlotBlock_1420699b0
{
    uint64_t header;              // 0x00
    uint64_t mask;                // 0x08: slot count - 1
    Slot_1420699b0 slots[1];      // 0x10
};

struct SlotTable_1420699b0
{
    SlotBlock_1420699b0* block;
};

struct Heap_1420699b0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap_1420699b0* DAT_146577eb0;

void FUN_1421aca00(Counted_1420699b0* object);

// Releases every used slot's value, marks the slots free, then frees the block.
void FUN_1420699b0(SlotTable_1420699b0* table)
{
    if (table->block)
    {
        uint64_t mask = table->block->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Slot_1420699b0* slot = &table->block->slots[i];
            if (slot->key != -2)
            {
                Counted_1420699b0* value = slot->value;
                if (--value->refCount == 0)
                    FUN_1421aca00(value);
                slot->key = -2;
            }
        }
        DAT_146577eb0->Free(table->block);
        table->block = 0;
    }
}
}   // namespace f4m_1420699b0

// @f4 0x142069a70
namespace f4m_142069a70 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142069a70
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142069a70* data;
};

void FUN_142069a70(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142069a70

// @f4 0x142069ad0
namespace f4m_142069ad0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142069ad0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142069ad0* data;
};

void FUN_142069ad0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142069ad0

// @f4 0x142069b70
namespace f4m_142069b70 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142069b70
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142069b70* data;
};

void FUN_142069b70(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142069b70

// @f4 0x142069c00
namespace f4m_142069c00 {
void FUN_1420693e0(void*);
void FUN_142083ff0(void*);

void FUN_142069c00(void* apArg1)
{
    FUN_142083ff0(apArg1);
    FUN_1420693e0(apArg1);
}
}   // namespace f4m_142069c00

// @f4 0x142069c20
namespace f4m_142069c20 {
void FUN_1420694a0(void*);
void FUN_1420840b0(void*);

void FUN_142069c20(void* apArg1)
{
    FUN_1420840b0(apArg1);
    FUN_1420694a0(apArg1);
}
}   // namespace f4m_142069c20
