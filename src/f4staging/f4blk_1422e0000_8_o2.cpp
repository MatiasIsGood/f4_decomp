// src/f4staging/f4blk_1422e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1422e8240
namespace f4m_1422e8240 {
namespace Scaleform
{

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

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return HashF()(node.First); }
    };

    struct NodeAltHashF;

    C First;
    U Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<String, String, String::NoCaseHashFunctor> StringNode;
typedef HashsetCachedNodeEntry<StringNode, StringNode::NodeHashF> StringEntry;
typedef HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
                    AllocatorGH<String, 2>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x1422e8240
template <>
template <>
intptr_t StringHashSet::findIndexCore<StringNode::NodeRef>(const StringNode::NodeRef& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const StringEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == *key.pFirst)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
}
}   // namespace f4m_1422e8240

// @f4 0x1422e8330
namespace f4m_1422e8330 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142122aa0(void*, void*);

void* FUN_1422e8330(Object2* apArg1, Object* apArg2)
{
    FUN_142122aa0(apArg1, apArg2);
    FUN_142122aa0(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1422e8330

// @f4 0x1422e8360
namespace f4m_1422e8360 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142122aa0(void*, void*);

void* FUN_1422e8360(Object2* apArg1, Object* apArg2)
{
    FUN_142122aa0(apArg1, apArg2->m0);
    FUN_142122aa0(&apArg1->m8, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1422e8360

// @f4 0x1422e83b0
namespace f4m_1422e83b0 {
namespace Scaleform {

class String
{
public:
    struct NoCaseHashFunctor {};
    String(const String& src);
    void* pData;
};

template <class C, class T, class HashF>
struct HashNode
{
    struct NodeHashF {};
    C First;
    T Second;
};

template <class C, class HashF>
struct HashsetCachedNodeEntry
{
    intptr_t NextInChain;
    uintptr_t HashValue;
    C Value;
    HashsetCachedNodeEntry(const C& key, intptr_t next);
};

typedef HashNode<String, String, String::NoCaseHashFunctor> Node_1422e83b0;

// src: PC_PDB_2019 0x1422e83b0
template <>
HashsetCachedNodeEntry<Node_1422e83b0, Node_1422e83b0::NodeHashF>::HashsetCachedNodeEntry(const Node_1422e83b0& key, intptr_t next)
    : NextInChain(next), Value(key)
{
}

}
}   // namespace f4m_1422e83b0

// @f4 0x1422e8400
namespace f4m_1422e8400 {
// src: PC_PDB_2019 0x1422e8400
// Scaleform hash-set cached entry for a case-insensitive String -> String node, built from a node reference: stores
// the chain link and copies the referenced key and value (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, String, String::NoCaseHashFunctor> StringStringNoCaseNode;

template <>
HashsetCachedNodeEntry<StringStringNoCaseNode, StringStringNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringStringNoCaseNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace f4m_1422e8400

// @f4 0x1422e8450
namespace f4m_1422e8450 {
// src: PC_PDB_2019 0x1422e8450
// Scaleform hash-set cached entry for a case-insensitive String -> String node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, String, String::NoCaseHashFunctor> StringStringNoCaseNode;

template <>
HashsetCachedNodeEntry<StringStringNoCaseNode, StringStringNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1422e8450

// @f4 0x1422e84c0
namespace f4m_1422e84c0 {
void FUN_1421281b0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422e84c0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_1421281b0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422e84c0

// @f4 0x1422e8500
namespace f4m_1422e8500 {
extern uint8_t DAT_142d274a0;
extern uint8_t DAT_142ee8510;

struct Child_1422e8500 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1422e8500 {
    void* vptr;
    volatile uint32_t refCount;
    uint32_t unk0c;
    uint32_t statId;
    uint32_t unk14;
    Child_1422e8500 child;
};

void FUN_1421236f0(Child_1422e8500* child);

Object_1422e8500* FUN_1422e8500(Object_1422e8500* self)
{
    self->vptr = &DAT_142d274a0;
    self->refCount = 1;
    self->statId = 0x15;
    self->vptr = &DAT_142ee8510;
    FUN_1421236f0(&self->child);
    return self;
}
}   // namespace f4m_1422e8500

// @f4 0x1422e85d0
namespace f4m_1422e85d0 {
// src: PC_PDB_2019 0x1422e85d0
struct StringStub
{
    unsigned char pad[8];
};

extern "C" void FUN_142122ec0(StringStub* self);

struct FontLibStub
{
    uint64_t data;
    uint64_t sizeAndCapacity;
    uint64_t spare;
    StringStub file;
};

FontLibStub* FUN_1422e85d0(FontLibStub* self)
{
    self->data = 0;
    self->sizeAndCapacity = 0;
    self->spare = 0;
    FUN_142122ec0(&self->file);
    return self;
}
}   // namespace f4m_1422e85d0

// @f4 0x1422e8610
namespace f4m_1422e8610 {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

extern Allocator* DAT_146577eb0;

struct FontMapNode
{
    void* entry;
    void* hashLink;
};

void FUN_1422e8610(FontMapNode* object)
{
    void* hashLink = object->hashLink;
    uintptr_t alignedBits = (uintptr_t)hashLink & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        DAT_146577eb0->unknown060((void*)alignedBits);
    void* entry = object->entry;
    uintptr_t entryBits = (uintptr_t)entry & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(entryBits + 8)) == 0)
        DAT_146577eb0->unknown060((void*)entryBits);
}
}   // namespace f4m_1422e8610

// @f4 0x1422e8660
namespace f4m_1422e8660 {
class MemoryManager_1422e8660 {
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

extern void* DAT_146577eb0;

struct RefBlock_1422e8660 {
    uint64_t unk00;
    long refCount;      
};

struct Slot_1422e8660 {
    int64_t key;            
    uint64_t unk08;         
    uint64_t refA;          
    uint64_t refB;          
};

struct Table_1422e8660 {
    uint64_t unk00;
    uint64_t lastIndex;     
    Slot_1422e8660 slots[1];    
};

void FUN_1422e8660(Table_1422e8660** self)
{
    Table_1422e8660* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1422e8660& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefBlock_1422e8660* refB = (RefBlock_1422e8660*)(slot.refB & ~(uint64_t)3);
                if (_InterlockedDecrement(&refB->refCount) == 0)
                    ((MemoryManager_1422e8660*)DAT_146577eb0)->unk60(refB);

                RefBlock_1422e8660* refA = (RefBlock_1422e8660*)(slot.refA & ~(uint64_t)3);
                if (_InterlockedDecrement(&refA->refCount) == 0)
                    ((MemoryManager_1422e8660*)DAT_146577eb0)->unk60(refA);

                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager_1422e8660*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1422e8660

// @f4 0x1422e8730
namespace f4m_1422e8730 {
extern void* DAT_142ee8510;
extern void* DAT_142eb8ff8;
extern void* DAT_146577eb0;

void FUN_14210ead0(void* self);

struct State_1422e8730
{
    void* vtable;      
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;    
};

void FUN_1422e8730(State_1422e8730* self)
{
    uint64_t* ref = (uint64_t*)((uintptr_t)self->unk18 & ~(uintptr_t)3);
    self->vtable = &DAT_142ee8510;

    if (_InterlockedDecrement((long*)((char*)ref + 8)) == 0)
    {
        void* mgr = DAT_146577eb0;
        void** vtbl = *(void***)mgr;
        ((void(__fastcall*)(void*))vtbl[12])(mgr);
    }

    self->vtable = &DAT_142eb8ff8;
    FUN_14210ead0(self);
}
}   // namespace f4m_1422e8730

// @f4 0x1422e8780
namespace f4m_1422e8780 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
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

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee8500[];
void FUN_14210ead0(Object*);
void FUN_1422e87e0(void*);

void FUN_1422e8780(Object* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142ee8500;
    if (value != 0)
    {
        FUN_1422e87e0(value);
        DAT_146577eb0->vf12(value);
    }
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1422e8780

// @f4 0x1422e87e0
namespace f4m_1422e87e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void vf12(void*);
};

struct Object4
{
    void* m0; // +0x0
};


extern Object3* DAT_146577eb0;
void FUN_142128e20(void*);

void FUN_1422e87e0(Object* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    unsigned __int64 value2 = apArg1->m8;
    void* value4 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object4* cur = (Object4*)value4;
    unsigned __int64 cur2 = value2;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            FUN_142128e20(cur->m0);
        }
        cur = (Object4*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    if (apArg1->m0 != 0)
    {
        DAT_146577eb0->vf12(apArg1->m0);
    }
}
}   // namespace f4m_1422e87e0

// @f4 0x1422e8860
namespace f4m_1422e8860 {
void FUN_142128e20(void* ptr);

struct Object_1422e8860
{
    void* first;   
    void* second;  
};

void FUN_1422e8860(Object_1422e8860* self)
{
    if (self->first)
        FUN_142128e20(self->first);
    if (self->second)
        FUN_142128e20(self->second);
}
}   // namespace f4m_1422e8860

// @f4 0x1422e8890
namespace f4m_1422e8890 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142123730(void*, void*);

void* FUN_1422e8890(Object2* apArg1, Object* apArg2)
{
    FUN_142123730(apArg1, apArg2);
    FUN_142123730(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1422e8890

// @f4 0x1422e88c0
namespace f4m_1422e88c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142123730(void*, void*);

void FUN_1422e88c0(Object2* apArg1, Object* apArg2)
{
    FUN_142123730(apArg1, apArg2->m0);
    FUN_142123730(&apArg1->m8, apArg2->m8);
}
}   // namespace f4m_1422e88c0

// @f4 0x1422e8940
namespace f4m_1422e8940 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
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
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };
}

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        struct NoCaseHashFunctor
        {
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        void* FUN_1422e8940(unsigned int flags);

        String First;   // 00
        String Second;  // 08
    };

    // Q14: the compiler-generated scalar deleting destructor, written by hand.
    // src: PC_PDB_2019 0x1422e8940
    template <class C, class U, class HashF>
    void* HashNode<C, U, HashF>::FUN_1422e8940(unsigned int flags)
    {
        Second.~String();
        First.~String();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template struct HashNode<String, String, String::NoCaseHashFunctor>;
}
}   // namespace f4m_1422e8940

// @f4 0x1422e89b0
namespace f4m_1422e89b0 {
struct RefCountedBlock_1422e89b0
{
    uint64_t unk00;
    long refCount;             
};

struct State_1422e89b0
{
    void* vtable;              
    uint64_t unk08;
    uint64_t unk10;
    RefCountedBlock_1422e89b0* block;  
};

struct Allocator_1422e89b0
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
    virtual void unk60(void* p);
};

extern void* DAT_142ee8510;
extern void* DAT_146577eb0;
extern void* DAT_142eb8ff8;
void FUN_14210ead0(void*);

State_1422e89b0* FUN_1422e89b0(State_1422e89b0* state, int flags)
{
    RefCountedBlock_1422e89b0* block = state->block;
    block = reinterpret_cast<RefCountedBlock_1422e89b0*>(reinterpret_cast<uintptr_t>(block) & ~(uintptr_t)3);
    state->vtable = &DAT_142ee8510;

    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Allocator_1422e89b0* allocator = *reinterpret_cast<Allocator_1422e89b0**>(&DAT_146577eb0);
        allocator->unk60(block);
    }

    state->vtable = &DAT_142eb8ff8;
    FUN_14210ead0((void*)state);

    if (flags & 1)
    {
        Allocator_1422e89b0* allocator = *reinterpret_cast<Allocator_1422e89b0**>(&DAT_146577eb0);
        allocator->unk60(state);
    }

    return state;
}
}   // namespace f4m_1422e89b0

// @f4 0x1422e8a20
namespace f4m_1422e8a20 {
extern void* DAT_142ee8500;
extern void* DAT_142eb8ff8;
extern void* DAT_146577eb0;

void FUN_1422e87e0(void* state);
void FUN_14210ead0(void* state);

struct State_1422e8a20
{
    void* vtable;              
    uint64_t unk08;
    uint64_t unk10;
    void* child;               
};

State_1422e8a20* FUN_1422e8a20(State_1422e8a20* state, int flags)
{
    void* child = state->child;
    state->vtable = &DAT_142ee8500;
    if (child != 0)
    {
        FUN_1422e87e0(child);
        void* manager = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, child);
    }
    state->vtable = &DAT_142eb8ff8;
    FUN_14210ead0(state);
    if (flags & 1)
    {
        void* manager = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, state);
    }
    return state;
}
}   // namespace f4m_1422e8a20

// @f4 0x1422e8aa0
namespace f4m_1422e8aa0 {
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
void FUN_1422e87e0(void*, int);

void* FUN_1422e8aa0(void* apArg1, int apArg2)
{
    FUN_1422e87e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e8aa0

// @f4 0x1422e8ae0
namespace f4m_1422e8ae0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1421281b0(uint64_t);
extern void FUN_142128e20(uint64_t);
extern void FUN_1422e96f0(uint64_t, uint64_t, uint64_t);

void FUN_1422e8ae0(int64_t argument1,int64_t argument2,char argument3)
{
  int64_t value1;
  int64_t *value2;

  if ((*(int64_t *)(argument1 + 0x18) != 0) && (argument2 != 0)) {
    value1 = *(int64_t *)(*(int64_t *)(argument2 + 0x38) + 0x18);
    if (value1 != 0) {
      FUN_1421281b0((uint64_t)(value1));
    }
    value2 = *(int64_t **)(argument1 + 0x18);
    FUN_1422e96f0((uint64_t)(value2), (uint64_t)(value2), (uint64_t)(value2[1] + 1));
    value2 = (int64_t *)(*value2 + (value2[1] + -1) * 8);
    if (value2 != (int64_t *)0x0) {
      if (value1 != 0) {
        FUN_1421281b0((uint64_t)(value1));
      }
      *value2 = value1;
    }
    if (value1 != 0) {
      FUN_142128e20((uint64_t)(value1));
    }
    if ((argument3 != '\0') && (value2 = *(int64_t **)(argument2 + 0x10), value2 != (int64_t *)0x0)) {
      ((Callback2V)(*(uint64_t *)(*value2 + 0x10)))((uint64_t)(value2), (uint64_t)(argument2));
    }
  }
  return;
}
}   // namespace f4m_1422e8ae0

// @f4 0x1422e8bf0
namespace f4m_1422e8bf0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1422e9900(Container* object, void* context, uint64_t size);

void FUN_1422e8bf0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1422e9900(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1422e9900(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1422e8bf0

// @f4 0x1422e8c40
namespace f4m_1422e8c40 {
class MemoryManager_1422e8c40 {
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

extern void* DAT_146577eb0;

struct RefBlock_1422e8c40 {
    uint64_t unk00;
    long refCount;      
};

struct Slot_1422e8c40 {
    int64_t key;            
    uint64_t unk08;         
    uint64_t refA;          
    uint64_t refB;          
};

struct Table_1422e8c40 {
    uint64_t unk00;
    uint64_t lastIndex;     
    Slot_1422e8c40 slots[1];    
};

void FUN_1422e8c40(Table_1422e8c40** self)
{
    Table_1422e8c40* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1422e8c40& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefBlock_1422e8c40* refB = (RefBlock_1422e8c40*)(slot.refB & ~(uint64_t)3);
                if (_InterlockedDecrement(&refB->refCount) == 0)
                    ((MemoryManager_1422e8c40*)DAT_146577eb0)->unk60(refB);

                RefBlock_1422e8c40* refA = (RefBlock_1422e8c40*)(slot.refA & ~(uint64_t)3);
                if (_InterlockedDecrement(&refA->refCount) == 0)
                    ((MemoryManager_1422e8c40*)DAT_146577eb0)->unk60(refA);

                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager_1422e8c40*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1422e8c40

// @f4 0x1422e8d00
namespace f4m_1422e8d00 {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
    void* unknown018;
};

extern Allocator* DAT_146577eb0;

void FUN_1422e8d00(Entry* object)
{
    void* node = object->unknown018;
    uintptr_t nodeBits = (uintptr_t)node & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(nodeBits + 8)) == 0)
        DAT_146577eb0->unknown060((void*)nodeBits);

    void* otherNode = object->unknown010;
    uintptr_t otherBits = (uintptr_t)otherNode & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(otherBits + 8)) == 0)
        DAT_146577eb0->unknown060((void*)otherBits);

    object->unknown000 = (uint64_t)-2;
}
}   // namespace f4m_1422e8d00

// @f4 0x1422e8d60
namespace f4m_1422e8d60 {
void FUN_1421281b0(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void FUN_1422e8d60(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        FUN_1421281b0(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_1422e8d60
