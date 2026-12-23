// src/f4staging/f4blk_142300000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142305030
namespace f4m_142305030 {
struct Resource;
extern void FUN_1421281b0(Resource*);
extern void FUN_142128e20(Resource*);
struct ResourcePtr {
    int kind;
    Resource* resource;
    void Assign(const ResourcePtr& other) {
        if (!other.kind && other.resource) FUN_1421281b0(other.resource);
        if (!kind && resource) FUN_142128e20(resource);
        kind = other.kind;
        resource = other.resource;
    }
};
struct NodeRef { const unsigned* id; const ResourcePtr* value; };
struct Entry { intptr_t next; size_t bucket; unsigned id; ResourcePtr value; };
struct Table { size_t count, mask; Entry entries[1]; };
struct HashSet {
    Table* table;
    intptr_t Find(const NodeRef& key, size_t hash) const {
        if (table) {
            size_t bucket = table->mask & hash;
            intptr_t index = bucket;
            const Entry* entry = &table->entries[index];
            if (entry->next != -2 && entry->bucket == bucket) {
                for (;;) {
                    if (entry->bucket == bucket && entry->id == *key.id) return index;
                    index = entry->next;
                    if (index == -1) break;
                    entry = &table->entries[index];
                }
            }
        }
        return -1;
    }
};
extern void FUN_1423058f0(HashSet*, void*, const NodeRef&, size_t);
// src: PC_PDB_2019 0x142305030
void FUN_142305030(HashSet* set, void* memory, const NodeRef& key) {
    
    size_t size = sizeof(*key.id);
    size_t hash = 5381;
    do {
        hash = hash * 65599 + reinterpret_cast<const unsigned char*>(key.id)[--size];
    } while (size);
    intptr_t index = set->Find(key, hash);
    if (index >= 0) {
        Entry& entry = set->table->entries[index];
        entry.id = *key.id;
        entry.value.Assign(*key.value);
    } else {
        FUN_1423058f0(set, memory, key, hash);
    }
}
}   // namespace f4m_142305030

// @f4 0x142305170
namespace f4m_142305170 {
namespace Scaleform {

template <class T> class IdentityHash {};
template <class T, class U, class H> struct HashNode {
    T first;
    U second;
    HashNode() {}
    HashNode(const HashNode& o) : first(o.first), second(o.second) {}
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class T, int Stat> struct AllocatorLH {};

typedef HashNode<unsigned short, unsigned short, IdentityHash<unsigned short> > FontNode;

template <class C, class HashF> class HashsetNodeEntry {
public:
    __int64 NextInChain;
    C Value;
    HashsetNodeEntry(const C& key, __int64 next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return Value.first & mask; }
};

template <class C, class HF, class AF, class A, class E> class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

    E& entryAt(unsigned __int64 i) const { return reinterpret_cast<E*>(pTable + 1)[i]; }
private:
    void setRawCapacity(void* pheapAddr, unsigned __int64 newSize);
public:
    template <class CRef> void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);
};

typedef HashSetBase<FontNode, FontNode::NodeHashF, FontNode::NodeAltHashF, AllocatorLH<unsigned short, 261>,
                    HashsetNodeEntry<FontNode, FontNode::NodeHashF> >
    FontHashSet;

} // namespace Scaleform

using namespace Scaleform;

// src: PC_PDB_2019 0x142305170
template <>
template <>
void FontHashSet::add<FontNode>(void* pmemAddr, const FontNode& key, unsigned __int64 hashValue)
{
    if (pTable == 0)
        setRawCapacity(pmemAddr, 8);
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);

    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    unsigned __int64 index = hashValue;
    HashsetNodeEntry<FontNode, FontNode::NodeHashF>* natural = &entryAt(index);
    if (natural->IsEmpty()) {
        new (natural) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(key, -1);
    } else {
        unsigned __int64 blank = index;
        do {
            blank = (blank + 1) & pTable->SizeMask;
        } while (!entryAt(blank).IsEmpty());
        HashsetNodeEntry<FontNode, FontNode::NodeHashF>* blankEntry = &entryAt(blank);
        if (natural->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(*natural);
            natural->Value = key;
            natural->NextInChain = blank;
        } else {
            unsigned __int64 collided = natural->GetCachedHash(pTable->SizeMask);
            HashsetNodeEntry<FontNode, FontNode::NodeHashF>* prev = &entryAt(collided);
            while (prev->NextInChain != (__int64)index)
                prev = &entryAt(prev->NextInChain);
            new (blankEntry) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(*natural);
            prev->NextInChain = blank;
            natural->Value = key;
            natural->NextInChain = -1;
        }
    }
}
}   // namespace f4m_142305170

// @f4 0x1423052d0
namespace f4m_1423052d0 {
// src: PC_PDB_2019 0x1423052d0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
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

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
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

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                unsigned short Char1;
                unsigned short Char2;
            };
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
template <>
void HashSetType::add<NodeType>(void* pmemAddr, const NodeType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1423052d0

// @f4 0x1423055c0
namespace f4m_1423055c0 {
// src: PC_PDB_2019 0x1423055c0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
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

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

typedef Scaleform::HashNode<unsigned short, unsigned short, Scaleform::IdentityHash<unsigned short> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<unsigned short, 261>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType::NodeRef KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1423055c0

// @f4 0x142305760
namespace f4m_142305760 {
// src: PC_PDB_2019 0x142305760
// Scaleform::HashSetBase<HashNode<FontData::KerningPair, float, FixedSizeHash<KerningPair> >, ...>::add<NodeRef>

namespace Scaleform
{
namespace GFx
{
struct KerningPair
{
    uint16_t Char1;
    uint16_t Char2;
};
}

struct KerningNode
{
    GFx::KerningPair First;
    float Second;

    struct NodeRef
    {
        const GFx::KerningPair* pFirst;
        const float* pSecond;
    };

    KerningNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    KerningNode(const KerningNode& src) : First(src.First), Second(src.Second) {}
    KerningNode& operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
        return *this;
    }
};

struct KerningEntry
{
    intptr_t NextInChain;
    size_t HashValue;
    KerningNode Value;

    KerningEntry(const KerningNode::NodeRef& key, intptr_t next) : NextInChain(next), Value(key) {}
    KerningEntry(const KerningEntry& entry)
        : NextInChain(entry.NextInChain), HashValue(entry.HashValue), Value(entry.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    void SetCachedHash(size_t hashValue) { HashValue = hashValue; }
};

struct KerningTable
{
    size_t EntryCount;
    size_t SizeMask;
};

struct KerningHashSet
{
    KerningTable* pTable;

    KerningEntry& E(size_t index)
    {
        return reinterpret_cast<KerningEntry*>(pTable + 1)[index];
    }

    void FUN_142313d50(void* pheapAddr, size_t newSize); // setRawCapacity

    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
            FUN_142313d50(pmemAddr, 8);
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            FUN_142313d50(pmemAddr, (pTable->SizeMask + 1) * 2);
    }

    void FUN_142305760(void* pmemAddr, const KerningNode::NodeRef& key, size_t hashValue);
};

void KerningHashSet::FUN_142305760(void* pmemAddr, const KerningNode::NodeRef& key, size_t hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    intptr_t index = hashValue;
    KerningEntry* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) KerningEntry(key, -1);
    }
    else
    {
        intptr_t blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        KerningEntry* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<size_t>(index))
        {
            ::new (blankEntry) KerningEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            intptr_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                KerningEntry* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) KerningEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace f4m_142305760

// @f4 0x142305b30
namespace f4m_142305b30 {
namespace Scaleform {
inline size_t SDBM_Hash(const void* data_in, size_t size, size_t seed = 5381) {
    const uint8_t* data = (const uint8_t*)data_in;
    size_t h = seed;
    while (size > 0) {
        size--;
        h = (h << 16) + (h << 6) - h + (size_t)data[size];
    }
    return h;
}
template <class C> class FixedSizeHash {
public:
    size_t operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {
        template <class K> size_t operator()(const K& key) const { return HashF()(key); }
    };
    template <class K> bool operator==(const K& key) const { return First == key; }
};
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const {
        size_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (size_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
namespace GFx {
class FontData {
public:
    struct KerningPair {
        uint16_t Char0, Char1;
        bool operator==(const KerningPair& k) const { return Char0 == k.Char0 && Char1 == k.Char1; }
    };
};
}
}

using namespace Scaleform;
typedef GFx::FontData::KerningPair KPair;
typedef HashNode<KPair, float, FixedSizeHash<KPair> > KNode;
typedef HashSetBase<KNode, KNode::NodeHashF, KNode::NodeAltHashF, AllocatorLH<KPair, 261>, HashsetCachedNodeEntry<KNode, KNode::NodeHashF> > KHash;

// src: PC_PDB_2019 0x142305b30
template <>
template <>
intptr_t KHash::findIndexAlt<KPair>(const KPair& key) const {
    if (pTable == 0)
        return -1;
    size_t hashValue = KNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace f4m_142305b30

// @f4 0x142305bd0
namespace f4m_142305bd0 {
uint64_t FUN_142305bd0(int64_t *argument1,uint16_t *argument2,uint64_t argument3)
{
  int64_t value1;
  uint64_t *value2;
  uint64_t value3;

  value1 = *argument1;
  value3 = argument3;
  value2 = (uint64_t *)((argument3 + 1) * 0x10 + value1);
  if ((*value2 != 0xfffffffffffffffe) &&
     (((uint64_t)(uint16_t)value2[1] & *(uint64_t *)(value1 + 8)) == argument3)) {
    while( true ) {
      if ((((uint64_t)(uint16_t)value2[1] & *(uint64_t *)(value1 + 8)) == argument3) &&
         ((uint16_t)value2[1] == *argument2)) {
        return value3;
      }
      value3 = *value2;
      if (value3 == 0xffffffffffffffff) break;
      value2 = (uint64_t *)((value3 + 1) * 0x10 + value1);
    }
  }
  return 0xffffffffffffffff;
}
}   // namespace f4m_142305bd0
