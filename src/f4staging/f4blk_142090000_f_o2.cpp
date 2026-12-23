// src/f4staging/f4blk_142090000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14209fe00
namespace f4m_14209fe00 {
// Empty stub: returns immediately without touching any state.
void FUN_14209fe00() {
}
}   // namespace f4m_14209fe00

// @f4 0x14209fe10
namespace f4m_14209fe10 {
struct AbcMultiname {
    long Ind;
    long NextIndex;
    long NameIndex;
    unsigned long Kind;
};

struct HashContext;

extern "C" void* FUN_14209fe30(HashContext* self, unsigned long long key, long index);

struct AbcMultinameHash {
    void* FUN_14209fe10(const AbcMultiname& mn);
};

// src: PC_PDB_2019 0x14209fe10
void* AbcMultinameHash::FUN_14209fe10(const AbcMultiname& mn)
{
    switch (mn.Kind & 3u) {
    case 0:
    case 1:
        return FUN_14209fe30((HashContext*)this, (unsigned long long)(long long)mn.Ind, mn.NextIndex);
    }
    return 0;
}
}   // namespace f4m_14209fe10

// @f4 0x14209fe30
namespace f4m_14209fe30 {
// src: PC_PDB_2019 0x14209fe30

namespace Scaleform {

template <class K>
class FixedSizeHash {
public:
    size_t operator()(const K& data) const {
        size_t i = sizeof(K);
        size_t hash = 0x1505;
        const unsigned char* bytes = (const unsigned char*)&data;
        do {
            --i;
            size_t product = hash * 0x1003f;
            hash = bytes[i] + product;
        } while (i);
        return hash;
    }
};

template <class C, class U, class H>
struct HashNode {
    C First;
    U Second;
    template <class K>
    bool operator==(const K& src) const { return First == src; }
    template <class K>
    static size_t CalcHash(const K& data) { return H()(data); }
    size_t GetHash() const { return H()(First); }
    struct NodeHashF {
        template <class K>
        size_t operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF {
        template <class K>
        size_t operator()(const K& data) const { return HashNode::CalcHash(data); }
    };
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    size_t CachedHash;
    C Value;
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return CachedHash; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    TableType* pTable;
    Entry& E(size_t index) { return *(((Entry*)(pTable + 1)) + index); }
    const Entry& E(size_t index) const { return *(((const Entry*)(pTable + 1)) + index); }

    template <class K>
    __int64 findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hashValue = AltHashF()(key) & pTable->SizeMask;
        __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty())
            return -1;
        if (e->GetCachedHash(pTable->SizeMask) != (size_t)index)
            return -1;
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == -1)
                break;
            e = &E(index);
        }
        return -1;
    }

    template <class K>
    C* GetAlt(const K& key) {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
public:
    template <class K>
    C* Get(const K& key) { return this->GetAlt(key); }
};

template <class K, int SID>
struct AllocatorLH {};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    Container mHash;
    U* Get(const C& key) {
        HashNodeT* p = mHash.Get(key);
        return p ? &p->Second : 0;
    }
};

template <class C, class U, class HashF, int SID, class HashNodeT, class Entry>
class HashLH : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNodeT, Entry,
    HashSet<HashNodeT, typename HashNodeT::NodeHashF, typename HashNodeT::NodeAltHashF, AllocatorLH<C, SID>, Entry> > {
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}

template <class T>
class SPtr {
public:
    T* pObject;
};

template <class T, int SID>
class AbcMultinameHash {
public:
    struct Key {
        unsigned __int64 Ind;
        __int64 NextInd;
        Key(unsigned __int64 ind, long next_ind) : Ind(ind), NextInd(next_ind) {}
        bool operator==(const Key& other) const {
            return Ind == other.Ind && NextInd == other.NextInd;
        }
    };

    typedef HashNode<Key, T, FixedSizeHash<Key> > Node_t;
    typedef HashsetCachedNodeEntry<Node_t, typename Node_t::NodeHashF> Entry_t;
    HashLH<Key, T, FixedSizeHash<Key>, SID, Node_t, Entry_t> Entries;

    T* Get(unsigned __int64 ind, long next_ind);
};

template <class T, int SID>
T* AbcMultinameHash<T, SID>::Get(unsigned __int64 ind, long next_ind) {
    Key k(ind, next_ind);
    return Entries.Get(k);
}

template SPtr<Instances::fl::Namespace>* AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340>::Get(unsigned __int64, long);

}
}
}
}   // namespace f4m_14209fe30

// @f4 0x14209ff00
namespace f4m_14209ff00 {
// src: PC_PDB_2019 0x14209ff00
// Scaleform Hash<int, AutoPtr<ArrayLH<WeakPtr<DisplayObject>>>>::Get: looks the id up (identity hash) and
// returns a pointer to its display-object list, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class DisplayObject;
}

template <class C>
class WeakPtr
{
public:
    void* pProxy;
};

struct ArrayDefaultPolicy
{
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
};

template <class C>
class AutoPtr
{
public:
    C* pObject;
    bool Owner;
};

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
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
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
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

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef int MovieDefKey;
typedef AutoPtr<ArrayLH<WeakPtr<GFx::DisplayObject>, 2, ArrayDefaultPolicy> > LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorLH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace f4m_14209ff00

// @f4 0x14209ff50
namespace f4m_14209ff50 {
// src: PC_PDB_2019 0x14209ff50
// Scaleform Hash<int, AutoPtr<ArrayLH<WeakPtr<DisplayObject>>>>::Get (const): looks the id up (identity hash)
// and returns a pointer to its display-object list, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class DisplayObject;
}

template <class C>
class WeakPtr
{
public:
    void* pProxy;
};

struct ArrayDefaultPolicy
{
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
};

template <class C>
class AutoPtr
{
public:
    C* pObject;
    bool Owner;
};

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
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
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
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

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    const U* Get(const C& key) const;

    Container mHash;
};

typedef int MovieDefKey;
typedef AutoPtr<ArrayLH<WeakPtr<GFx::DisplayObject>, 2, ArrayDefaultPolicy> > LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
const LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorLH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key) const
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return &p->Second;
    return 0;
}
}
}   // namespace f4m_14209ff50

// @f4 0x14209ffa0
namespace f4m_14209ffa0 {
struct TArrayData_14209ffa0
{
    void* data;
    uint32_t capacity;
};

struct Container_14209ffa0
{
    TArrayData_14209ffa0 array;
};

int64_t FUN_142058030(Container_14209ffa0* container);

void* FUN_14209ffa0(Container_14209ffa0* container)
{
    int64_t index = FUN_142058030(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace f4m_14209ffa0

// @f4 0x14209ffe0
namespace f4m_14209ffe0 {
extern "C" __int64 FUN_142058500(void*, void*, unsigned __int64);

struct Key { char pad[0x1c]; unsigned int hash; };
struct Hash
{
    void* m_table;
    const __int64* Get(Key* const& key) const;
};

// src: PC_PDB_2019 0x14209ffe0
const __int64* Hash::Get(Key* const& key) const
{
    void* tbl = m_table;
    if (tbl)
    {
        unsigned int h = (*key).hash;
        unsigned __int64 mask = *(unsigned __int64*)((char*)tbl + 8);
        __int64 idx = FUN_142058500((void*)this, (void*)&key, h & mask);
        if (idx >= 0)
        {
            void* p = (char*)tbl + (idx * 3 + 3) * 8;
            if (p)
                return (const __int64*)((char*)p + 8);
        }
    }
    return 0;
}
}   // namespace f4m_14209ffe0
