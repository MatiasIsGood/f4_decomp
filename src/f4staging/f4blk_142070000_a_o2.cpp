// src/f4staging/f4blk_142070000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14207a010
namespace f4m_14207a010 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
struct Traits {
    char pad[0x1c];
    uint32_t flags : 24;
};
}
}
}
}
typedef Scaleform::GFx::AS3::ClassTraits::Traits Traits;

struct Multiname {
    char pad[0x28];
    int64_t bits : 4;
    char pad2[0x8];
    Traits* traits;
};

struct Key {
    Traits* first;
    Multiname* second;
};

struct NodeRef {
    NodeRef(const Key* k, const void* t) : key(k), traitsRef(t) {}
    const Key* key;
    const void* traitsRef;
};

struct HashSetBase {
    char pad[8];
    void* node;
};

void FUN_142057030(HashSetBase* self, void* node, const NodeRef& ref, uint64_t hash);

void FUN_14207a010(HashSetBase* self, const Key* key, const void* valueRef)
{
    uint64_t hash = (uint32_t)key->second->bits
                  ^ (uint32_t)(key->second->traits->flags << 2)
                  ^ (uint32_t)key->first->flags;
    FUN_142057030(self, self->node, NodeRef(key, valueRef), hash);
}
}   // namespace f4m_14207a010

// @f4 0x14207a070
namespace f4m_14207a070 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

void FUN_142057240(void*, void*, void*, int);

void FUN_14207a070(void* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    Object2* value = apArg2->m0;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_142057240(apArg1, apArg1, &tmp, value->m1c);
}
}   // namespace f4m_14207a070

// @f4 0x14207a0a0
namespace f4m_14207a0a0 {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 4
// src: PC_PDB_2019 0x14207a0a0
struct Key_14207a0a0 { char bytes[4]; };
struct Value_14207a0a0 { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct NodeRef_14207a0a0
{
    const Key_14207a0a0* pFirst;
    const Value_14207a0a0* pSecond;
    NodeRef_14207a0a0(const Key_14207a0a0& f, const Value_14207a0a0& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash_14207a0a0(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet_14207a0a0
{
    void* pTable;
    void FUN_1420577a0(void* pheapAddr, const NodeRef_14207a0a0& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct Hash_14207a0a0
{
    HashSet_14207a0a0 mHash;
    void FUN_14207a0a0(const Key_14207a0a0& key, const Value_14207a0a0& value);
};

void Hash_14207a0a0::FUN_14207a0a0(const Key_14207a0a0& key, const Value_14207a0a0& value)
{
    NodeRef_14207a0a0 e(key, value);
    mHash.FUN_1420577a0(this, e, SDBM_Hash_14207a0a0(&key, sizeof(Key_14207a0a0)));
}
}   // namespace f4m_14207a0a0

// @f4 0x14207a0f0
namespace f4m_14207a0f0 {
namespace Scaleform {
namespace GFx {

class ASStringNode;
class ASString;

namespace AS3 {

class MultinameHashKey;
class HashNodeRef;

namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }

} // AS3
} // GFx
} // Scaleform

void FUN_1421aca00(Scaleform::GFx::ASStringNode* pNode);
void FUN_1420c6790(const Scaleform::GFx::AS3::Instances::fl::Namespace* pObject);
void FUN_142056e20(void* pHashSet, void* pHeap,
                   const Scaleform::GFx::AS3::HashNodeRef& nodeRef,
                   unsigned __int64 hashCode);

namespace Scaleform {
namespace GFx {

// src: PDB 1.10.155
class ASStringNode
{
public:
    char gap0[0x18];
    int RefCount;               // 0x18
    unsigned int HashFlags;     // 0x1c

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) FUN_1421aca00(this); }
};

// src: PDB 1.10.155
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }
};

namespace AS3 {

namespace Instances { namespace fl {

// src: PDB 1.10.155
class Namespace
{
public:
    char gap0[0x20];
    mutable unsigned int RefCount;  // 0x20
    char gap24[4];
    __int64 Kind : 4;               // 0x28
    unsigned __int64 IsInterface : 1;
    char gap30[8];                  // 0x30 VMRef
    ASString Uri;                   // 0x38

    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
    void Release() const
    {
        if (RefCount & 0x3FFFFF)
        {
            RefCount = RefCount - 1;
            FUN_1420c6790(this);
        }
    }
};

} } // Instances::fl

// Held namespace pointer of a multiname key; keeps the namespace alive and drops
// its tag bit again when the key goes away. // src: PDB 1.10.155
class NamespacePtr
{
public:
    const Instances::fl::Namespace* pObject;    // 0x00

    NamespacePtr(const Instances::fl::Namespace* object) : pObject(object)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (const Instances::fl::Namespace*)((const char*)pObject - 1);
            else
                pObject->Release();
        }
    }
};

// Name and namespace of a multiname. // src: PDB 1.10.155
class MultinameHashKey
{
public:
    ASString Name;                      // 0x00
    NamespacePtr pNs;                   // 0x08

    MultinameHashKey(const ASString& name, const Instances::fl::Namespace& ns)
        : Name(name), pNs(&ns) { }
};

// The key/value pair handed to the hash set. // src: PDB 1.10.155
class HashNodeRef
{
public:
    const MultinameHashKey* pFirst;     // 0x00
    ClassTraits::Traits* const* pSecond; // 0x08

    HashNodeRef(const MultinameHashKey& key, ClassTraits::Traits* const& val) : pFirst(&key), pSecond(&val) { }
};

// src: PDB 1.10.155
class HashTable
{
public:
    char gap0[8];
    void* pHeap;                        // 0x08
};

// src: PDB 1.10.155
class HashDH
{
public:
    HashTable mHash;                    // 0x00
};

// src: PC_PDB_2019 0x14207a0f0
template<class T, int Stat>
class MultinameHash
{
public:
    HashDH Entries;                     // 0x00

    void Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val);
};

template<class T, int Stat>
void MultinameHash<T, Stat>::Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val)
{
    MultinameHashKey key(name, ns);
    void* pHeap = this->Entries.mHash.pHeap;

    unsigned __int64 nsKind = ((unsigned __int64)(unsigned int)key.pNs.pObject->Kind);

    FUN_142056e20(&this->Entries.mHash, pHeap, HashNodeRef(key, val),
                  nsKind ^
                  ((unsigned __int64)((key.pNs.pObject->Uri.pNode->HashFlags & 0xFFFFFFu) << 2)) ^
                  ((unsigned __int64)(key.Name.pNode->HashFlags & 0xFFFFFFu)));

    key.pNs.Release();
    key.Name.Release();
}

template void MultinameHash<ClassTraits::Traits*, 329>::Add(const ASString& name,
                                                            const Instances::fl::Namespace& ns,
                                                            ClassTraits::Traits* const& val);

} // AS3
} // GFx
} // Scaleform
}   // namespace f4m_14207a0f0

// @f4 0x14207a1c0
namespace f4m_14207a1c0 {
namespace Scaleform {
namespace GFx {

class ASStringNode;
class ASString;

namespace AS3 {

class MultinameHashKey;
class HashNodeRef;

namespace Instances { namespace fl { class Namespace; } }

} // AS3
} // GFx
} // Scaleform

void FUN_1421aca00(Scaleform::GFx::ASStringNode* pNode);
void FUN_1420c6790(const Scaleform::GFx::AS3::Instances::fl::Namespace* pObject);
void FUN_142057030(void* pHashSet, void* pHeap,
                   const Scaleform::GFx::AS3::HashNodeRef& nodeRef,
                   unsigned __int64 hashCode);

namespace Scaleform {
namespace GFx {

// src: PDB 1.10.155
class ASStringNode
{
public:
    char gap0[0x18];
    int RefCount;               // 0x18
    unsigned int HashFlags;     // 0x1c

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) FUN_1421aca00(this); }
};

// src: PDB 1.10.155
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }
};

namespace AS3 {

namespace Instances { namespace fl {

// src: PDB 1.10.155
class Namespace
{
public:
    char gap0[0x20];
    mutable unsigned int RefCount;  // 0x20
    char gap24[4];
    __int64 Kind : 4;               // 0x28
    unsigned __int64 IsInterface : 1;
    char gap30[8];                  // 0x30 VMRef
    ASString Uri;                   // 0x38

    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
    void Release() const
    {
        if (RefCount & 0x3FFFFF)
        {
            RefCount = RefCount - 1;
            FUN_1420c6790(this);
        }
    }
};

} } // Instances::fl

// Held namespace pointer of a multiname key; keeps the namespace alive and drops
// its tag bit again when the key goes away. // src: PDB 1.10.155
class NamespacePtr
{
public:
    const Instances::fl::Namespace* pObject;    // 0x00

    NamespacePtr(const Instances::fl::Namespace* object) : pObject(object)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (const Instances::fl::Namespace*)((const char*)pObject - 1);
            else
                pObject->Release();
        }
    }
};

// Name and namespace of a multiname. // src: PDB 1.10.155
class MultinameHashKey
{
public:
    ASString Name;                      // 0x00
    NamespacePtr pNs;                   // 0x08

    MultinameHashKey(const ASString& name, const Instances::fl::Namespace& ns)
        : Name(name), pNs(&ns) { }
};

// The key/value pair handed to the hash set. // src: PDB 1.10.155
class HashNodeRef
{
public:
    const MultinameHashKey* pFirst;     // 0x00
    const bool* pSecond;                // 0x08

    HashNodeRef(const MultinameHashKey& key, const bool& val) : pFirst(&key), pSecond(&val) { }
};

// src: PDB 1.10.155
class HashTable
{
public:
    char gap0[8];
    void* pHeap;                        // 0x08
};

// src: PDB 1.10.155
class HashDH
{
public:
    HashTable mHash;                    // 0x00
};

// src: PC_PDB_2019 0x14207a1c0
template<class T, int Stat>
class MultinameHash
{
public:
    HashDH Entries;                     // 0x00

    void Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val);
};

template<class T, int Stat>
void MultinameHash<T, Stat>::Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val)
{
    MultinameHashKey key(name, ns);
    void* pHeap = this->Entries.mHash.pHeap;

    unsigned __int64 nsKind = ((unsigned __int64)(unsigned int)key.pNs.pObject->Kind);

    FUN_142057030(&this->Entries.mHash, pHeap, HashNodeRef(key, val),
                  nsKind ^
                  ((unsigned __int64)((key.pNs.pObject->Uri.pNode->HashFlags & 0xFFFFFFu) << 2)) ^
                  ((unsigned __int64)(key.Name.pNode->HashFlags & 0xFFFFFFu)));

    key.pNs.Release();
    key.Name.Release();
}

template void MultinameHash<bool, 2>::Add(const ASString& name,
                                          const Instances::fl::Namespace& ns,
                                          const bool& val);

} // AS3
} // GFx
} // Scaleform
}   // namespace f4m_14207a1c0

// @f4 0x14207a690
namespace f4m_14207a690 {
struct RefCounted_14207a690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
};

struct Object_14207a690
{
    RefCounted_14207a690** items;   
    uint64_t size;                  
};

struct Owner_14207a690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Object_14207a690 array;          
};

void FUN_1420cb640(Object_14207a690* array, Object_14207a690* unused, uint64_t count);
void FUN_1420c6790(RefCounted_14207a690* object);

void FUN_14207a690(Owner_14207a690* owner, RefCounted_14207a690* object)
{
    if (object != 0)
    {
        uint32_t flags = object->flags;
        ++flags;
        flags &= 0x8fbfffff;
        object->flags = flags;
    }

    Object_14207a690* array = &owner->array;
    FUN_1420cb640(array, array, array->size + 1);

    RefCounted_14207a690** slot = &array->items[array->size - 1];
    if (slot != 0)
    {
        *slot = object;
        if (object != 0)
        {
            uint32_t flags = object->flags;
            ++flags;
            flags &= 0x8fbfffff;
            object->flags = flags;
        }
    }

    if (object != 0 && (((uintptr_t)object) & 1) == 0)
    {
        uint32_t flags = object->flags;
        if ((flags & 0x3fffff) != 0)
        {
            --flags;
            object->flags = flags;
            FUN_1420c6790(object);
        }
    }
}
}   // namespace f4m_14207a690

// @f4 0x14207ab70
namespace f4m_14207ab70 {
struct HeapPageLookup_14207ab70;

struct HeapRegion_14207ab70 {
    uint8_t unk00[0x20];
    HeapPageLookup_14207ab70* lookup;  
};

struct HeapPageLookup_14207ab70 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_14207ab70 {
    uint8_t unk00[0x90];
    uintptr_t info;                    
};

struct HeapSlotInfo_14207ab70 {
    uint8_t unk00[0x08];
    void* data;                        
};

struct HeapSlotOwner2_14207ab70 {
    uint8_t unk00[0x98];
    void* field98;                     
};

void FUN_1421ce370(void* block, uint64_t mode, void* arg);

void FUN_14207ab70(void* block, void* arg)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_14207ab70* region = (HeapRegion_14207ab70*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_14207ab70* owner = (HeapSlotOwner_14207ab70*)region->lookup->slots[(uint32_t)index];
    uintptr_t info = owner->info;

    if (info == 0) {
        FUN_1421ce370(block, 0, arg);
        return;
    }

    if ((info & 1) != 0) {
        HeapSlotInfo_14207ab70* slotInfo = (HeapSlotInfo_14207ab70*)(info & ~(uintptr_t)1);
        FUN_1421ce370(block, (uint64_t)slotInfo->data, arg);
        return;
    }

    HeapSlotOwner2_14207ab70* owner2 = (HeapSlotOwner2_14207ab70*)owner;
    uint64_t mode = (owner2->field98 != 0) ? 2 : 1;
    FUN_1421ce370(block, mode, arg);
}
}   // namespace f4m_14207ab70

// @f4 0x14207ac00
namespace f4m_14207ac00 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14207ac00()
{
    return false;
}
}   // namespace f4m_14207ac00

// @f4 0x14207ac10
namespace f4m_14207ac10 {
struct Data_14207ac10 {
    uint8_t unk00[0x70];             
    uint8_t flags;                   
    uint8_t unk71[7];                
    uint32_t kind;                   
};

struct Combatant_14207ac10 {
    uint8_t unk00[0x28];             
    Data_14207ac10* data;       
};

struct Resolver_14207ac10;
struct Middle_14207ac10;
struct Result_14207ac10;

struct Resolver_14207ac10 {
    virtual void unk00_14207ac10() = 0;
    virtual void unk08_14207ac10() = 0;
    virtual void unk10_14207ac10() = 0;
    virtual void unk18_14207ac10() = 0;
    virtual void unk20_14207ac10() = 0;
    virtual void unk28_14207ac10() = 0;
    virtual void unk30_14207ac10() = 0;
    virtual void unk38_14207ac10() = 0;
    virtual void unk40_14207ac10() = 0;
    virtual void unk48_14207ac10() = 0;
    virtual void* resolve_14207ac10(uint32_t formId, uint32_t* out) = 0;
};

struct Middle_14207ac10 {
    uint8_t unk00[0x30];             
    Resolver_14207ac10* resolver;    
};

struct Result_14207ac10 {
    uint8_t unk00[0x68];             
    uint32_t formId;                 
    uint8_t unk6c[0x14];             
    Middle_14207ac10* resolverHost;  
};

struct Source_14207ac10 {
    virtual void unk00_14207ac10() = 0;
    virtual void unk08_14207ac10() = 0;
    virtual void unk10_14207ac10() = 0;
    virtual void unk18_14207ac10() = 0;
    virtual void unk20_14207ac10() = 0;
    virtual void unk28_14207ac10() = 0;
    virtual void unk30_14207ac10() = 0;
    virtual void unk38_14207ac10() = 0;
    virtual void unk40_14207ac10() = 0;
    virtual void unk48_14207ac10() = 0;
    virtual void unk50_14207ac10() = 0;
    virtual void unk58_14207ac10() = 0;
    virtual void unk60_14207ac10() = 0;
    virtual Result_14207ac10* getResult_14207ac10() = 0;
};

void* FUN_142168410(void* resolved, Result_14207ac10* result);
void FUN_1420806b0(void* applied, Combatant_14207ac10* actor);
void FUN_142180b90(void* applied, Combatant_14207ac10* actor);
void FUN_1420be0d0(void* target, void* applied);

bool FUN_14207ac10(Source_14207ac10* source, void* target, Combatant_14207ac10* first, Combatant_14207ac10* second)
{
    Data_14207ac10* firstData = first->data;
    uint32_t firstKind = firstData->kind;
    Data_14207ac10* secondData = second->data;
    uint32_t secondKind = secondData->kind;

    if ((uint32_t)(firstKind - 0xd) <= 1 &&
        ((uint8_t)~(firstData->flags >> 5) & 1) != 0 &&
        (uint32_t)(secondKind - 0xd) <= 1 &&
        ((uint8_t)~(secondData->flags >> 5) & 1) != 0)
    {
        Result_14207ac10* result = source->getResult_14207ac10();
        uint32_t formId = 0x151;
        void* resolved = result->resolverHost->resolver->resolve_14207ac10(result->formId, &formId);
        void* applied = resolved ? FUN_142168410(resolved, result) : 0;

        switch (firstKind) {
        case 0xd:
            FUN_1420806b0(applied, first);
            break;
        case 0xe:
            FUN_142180b90(applied, first);
            break;
        }

        switch (secondKind) {
        case 0xd:
            FUN_1420806b0(applied, second);
            break;
        case 0xe:
            FUN_142180b90(applied, second);
            break;
        }

        FUN_1420be0d0(target, applied);
        return true;
    }
    return false;
}
}   // namespace f4m_14207ac10

// @f4 0x14207af10
namespace f4m_14207af10 {
// Scaleform AS3 tracer: the block list the tracer builds while it walks the
// byte code. Only the types this function touches are declared, with the class
// layouts of the tracer's own translation unit.

namespace Scaleform
{
class MemoryHeap;

// Allocator the tracer takes its blocks from. Only the allocation entry this
// function calls is named; the entries before it belong to the heap's own
// interface.
class MemoryHeap
{
public:
    virtual void* Reserved00();
    virtual void* Reserved01();
    virtual void* Reserved02();
    virtual void* Reserved03();
    virtual void* Reserved04();
    virtual void* Reserved05();
    virtual void* Reserved06();
    virtual void* Reserved07();
    virtual void* Reserved08();
    virtual void* Reserved09();
    virtual void* Allocate(unsigned __int64 size, unsigned __int64 align);
};

struct StringDataPtr
{
    const char* pData;
    unsigned __int64 Size;
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GrowSize;
};

// Header of one resizable position table.
template <class T, int SID, class Policy = ArrayDefaultPolicy>
class ArrayDH_POD
{
public:
    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    Policy PolicyValue;
};

// Same header for the tables that hold constructed elements.
template <class T, int SID, class Policy = ArrayDefaultPolicy>
class ArrayDH
{
public:
    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    Policy PolicyValue;
};

// Links of the tracer's intrusive block list.
template <class T>
class ListLinks
{
public:
    T* pNext;
    T** pPrev;
};

template <class T, class S>
class List
{
public:
    ListLinks<S> Root;
};

namespace GFx
{
class CallFrame;
class MethodInfo;

// Interface the tracer reports through.
class FlashUI
{
public:
    virtual void Output(int messageType, const char* pmsg);
    unsigned int Flags;   // 0x08
    bool Enabled;         // 0x0c
};

namespace AS3
{
namespace TR
{
class State;
class Block;
}

namespace InstanceTraits
{
class Catch;
}

template <class T>
class SPtr;

class Tracer : public FlashUI
{
private:
    void AddBlock(unsigned __int64 from);
    TR::Block* GetBlock(unsigned __int64 from);

    struct Recalculate;
    bool Done;                                                                // 0x10
    Scaleform::MemoryHeap* Heap;                                              // 0x18
    const CallFrame& CF;                                                      // 0x20
    MethodInfo& MI;                                                           // 0x28
    unsigned __int64 CurrOffset;                                              // 0x30
    const Scaleform::StringDataPtr BCode;                                     // 0x38
    const unsigned char* pCode;                                               // 0x48
    const unsigned __int64 CodeEnd;                                           // 0x50
    unsigned __int64 PrintOffset;                                             // 0x58
    TR::Block* CurrBlock;                                                     // 0x60
    Scaleform::ArrayDH_POD<unsigned __int64, 328> OrigOpcodePos;              // 0x68
    Scaleform::ArrayDH_POD<unsigned __int64, 328> NewOpcodePos;               // 0x88
    Scaleform::ArrayDH_POD<Recalculate, 328> PosToRecalculate;                // 0xa8
    Scaleform::ArrayDH_POD<unsigned __int64, 328> Orig2newPosMap;             // 0xc8
    Scaleform::ArrayDH<TR::State*, 328> States;                               // 0xe8
    Scaleform::List<TR::Block, TR::Block> Blocks;                             // 0x108
    Scaleform::ArrayDH<SPtr<InstanceTraits::Catch>, 2> CatchTraits;           // 0x118
};

namespace TR
{
// One basic block of the traced byte code.
class Block : public Scaleform::ListLinks<Block>
{
public:
    Block(unsigned __int64 from)
        : Initialized(1), Type(0), pState(0), Offset(from), CurOpStackSize(0)
    {
    }

    // Links pNode into the list directly before this block.
    void InsertNodeBefore(Block* pNode)
    {
        pNode->pNext = *pPrev;
        pNode->pPrev = pPrev;
        *pPrev = pNode;
        pPrev = &pNode->pNext;
    }

    unsigned __int64 GetFrom() const
    {
        return Offset;
    }

    unsigned Initialized : 1;         // 0x10
    int Type;                         // 0x14
    State* pState;                    // 0x18
    unsigned __int64 Offset;          // 0x20
    unsigned __int64 CurOpStackSize;  // 0x28
};
}

// src: PC_PDB_2019 0x14207af10
void Tracer::AddBlock(unsigned __int64 from)
{
    TR::Block* block = GetBlock(from);
    if (block && from == block->GetFrom())
        return;

    TR::Block* newNode = new (Heap->Allocate(sizeof(TR::Block), 0)) TR::Block(from);
    block->InsertNodeBefore(newNode);

    if (CurrBlock)
        newNode->CurOpStackSize = CurrBlock->CurOpStackSize;
}

inline TR::Block* Tracer::GetBlock(unsigned __int64 from)
{
    TR::Block* block = Blocks.Root.pNext;
    while (block && from < block->GetFrom())
        block = block->pNext;
    return block;
}
}
}
}
}   // namespace f4m_14207af10
