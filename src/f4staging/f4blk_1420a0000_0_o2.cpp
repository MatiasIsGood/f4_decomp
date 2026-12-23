// src/f4staging/f4blk_1420a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420a0030
namespace f4m_1420a0030 {
namespace Scaleform {
namespace GFx { namespace AS3 { class GASRefCountBase; class WeakProxy; } }
template <class T> class FixedSizeHash {};
template <class C, int SID> struct AllocatorGH {};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    template <class K> const C* Get(const K& key) const {
        intptr_t index = FUN_1420580e0(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    intptr_t FUN_1420580e0(GFx::AS3::GASRefCountBase* const& key) const;   // findIndex (folded)
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    bool Get(const C& key, U* pvalue) const;
    Container mHash;
};
}

using namespace Scaleform;
typedef GFx::AS3::GASRefCountBase* GKey;
typedef GFx::AS3::WeakProxy* GVal;
typedef HashNode<GKey, GVal, FixedSizeHash<GKey> > GNode;
typedef HashsetCachedNodeEntry<GNode, GNode::NodeHashF> GEntry;
typedef HashSet<GNode, GNode::NodeHashF, GNode::NodeAltHashF, AllocatorGH<GKey, 2>, GEntry> GSet;
typedef Hash<GKey, GVal, FixedSizeHash<GKey>, AllocatorGH<GKey, 2>, GNode, GEntry, GSet> GHash;

// src: PC_PDB_2019 0x1420a0030
template <>
bool GHash::Get(const GKey& key, GVal* pvalue) const {
    const GNode* p = mHash.Get(key);
    if (p) {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}   // namespace f4m_1420a0030

// @f4 0x1420a0080
namespace f4m_1420a0080 {
// src: PC_PDB_2019 0x1420a0080
// Scaleform Hash<MovieDefImpl*, MovieRoot::LoadedMovieDefInfo>::Get: looks the movie definition up (identity hash)
// and returns a pointer to its loaded-movie info, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class MovieDefImpl;

namespace AS3
{
class MovieRoot
{
public:
    struct LoadedMovieDefInfo
    {
        int Level;
        void* pMovieDef;
    };
};
}
}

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

typedef GFx::MovieDefImpl* MovieDefKey;
typedef GFx::AS3::MovieRoot::LoadedMovieDefInfo LoadedInfo;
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
}   // namespace f4m_1420a0080

// @f4 0x1420a00c0
namespace f4m_1420a00c0 {
void* FUN_142052bf0(void* first, void* second, void* third, void* fourth);

void* FUN_1420a00c0(void* first, void* second, void* third, void* fourth)
{
    void* result = FUN_142052bf0(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 0x10;
    return 0;
}
}   // namespace f4m_1420a00c0

// @f4 0x1420a00e0
namespace f4m_1420a00e0 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class C>
class FixedSizeHash {
};

template <class T, int SID>
struct AllocatorLH {
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {
    };
    struct NodeAltHashF {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    C* GetAlt(const K& key) {
        SPInt index = findIndexAlt(key);
        if (index >= 0) {
            return &E(index).Value;
        }
        return 0;
    }

    TableType* pTable;

private:
    template <class K>
    SPInt findIndexAlt(const K& key) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash {
public:
    template <class K>
    U* Get(const K& key);

    U* Get(const C& key) {
        HashNode* p = mHash.GetAlt(key);
        if (p) {
            return &p->Second;
        }
        return 0;
    }

    Container mHash;
};

namespace GFx {
namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl {
class Namespace;
} // namespace fl
} // namespace Instances

template <class T, int SID>
class AbcMultinameHash {
public:
    struct Key {
        const void* pName;
        const void* pNamespace;
    };
};

typedef AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340>::Key NamespaceKey;
typedef SPtr<Instances::fl::Namespace> NamespacePtr;
typedef HashNode<NamespaceKey, NamespacePtr, FixedSizeHash<NamespaceKey> > NamespaceNode;
typedef HashsetCachedNodeEntry<NamespaceNode, NamespaceNode::NodeHashF> NamespaceEntry;
typedef HashSet<NamespaceNode, NamespaceNode::NodeHashF, NamespaceNode::NodeAltHashF, AllocatorLH<NamespaceKey, 340>,
                NamespaceEntry>
    NamespaceSet;

} // namespace AS3
} // namespace GFx

// src: PC_PDB_2019 0x1420a00e0
template GFx::AS3::NamespacePtr*
Hash<GFx::AS3::NamespaceKey, GFx::AS3::NamespacePtr, FixedSizeHash<GFx::AS3::NamespaceKey>,
     AllocatorLH<GFx::AS3::NamespaceKey, 340>, GFx::AS3::NamespaceNode, GFx::AS3::NamespaceEntry,
     GFx::AS3::NamespaceSet>::Get(const GFx::AS3::NamespaceKey& key);

} // namespace Scaleform
}   // namespace f4m_1420a00e0

// @f4 0x1420a0120
namespace f4m_1420a0120 {
void* FUN_142052c90(void* first, void* second, void* third, void* fourth);

void* FUN_1420a0120(void* first, void* second, void* third, void* fourth)
{
    void* result = FUN_142052c90(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 0x10;
    return 0;
}
}   // namespace f4m_1420a0120

// @f4 0x1420a0140
namespace f4m_1420a0140 {
void* FUN_142052d10(void* first, void* second, void* third, void* fourth);

void* FUN_1420a0140(void* first, void* second, void* third, void* fourth)
{
    void* result = FUN_142052d10(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 0x10;
    return 0;
}
}   // namespace f4m_1420a0140

// @f4 0x1420a0160
namespace f4m_1420a0160 {
struct StringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    unsigned long unk18;
    unsigned long m_hash; // hash value of the string
};

struct Ptr {
    StringNode* pObject;
};

struct HashHeader {
    void* unk00;
    unsigned long long m_mask;
    void* unk10;
};

struct HashNode {
    void* unk00;
    unsigned long m_value;
    unsigned long unk0c;
    void* unk10;
};

struct HashData {
    HashHeader m_header;
    HashNode m_nodes[1];
};

struct Hash {
    HashData* mHash;
};

long long FUN_142058b00(Hash* self, const Ptr* key, unsigned long long hashValue);

// src: PC_PDB_2019 0x1420a0160
const unsigned long* FUN_1420a0160(const Hash* self, const Ptr* key)
{
    HashData* hash = self->mHash;
    if (hash) {
        unsigned long long hashValue = key->pObject->m_hash & hash->m_header.m_mask;
        long long index = FUN_142058b00((Hash*)self, key, hashValue);
        if (index >= 0) {
            HashNode* node = hash->m_nodes + index;
            if (node)
                return &node->m_value;
        }
    }
    return 0;
}
}   // namespace f4m_1420a0160

// @f4 0x1420a01b0
namespace f4m_1420a01b0 {
struct Element_1420a01b0
{
    uint64_t unk00;                  
    uint64_t value;                  
    uint64_t unk10;                  
};

struct Container_1420a01b0
{
    Element_1420a01b0* elements;     
};

struct Key_1420a01b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t unk18;                  
    uint32_t unk1c;                  
};

int64_t FUN_142058bd0(Container_1420a01b0* container, Key_1420a01b0** keySource, uint64_t mask);

bool FUN_1420a01b0(Container_1420a01b0* container, Key_1420a01b0** keySource, uint64_t* out)
{
    Element_1420a01b0* elements = container->elements;
    if (elements != 0)
    {
        Key_1420a01b0* key = *keySource;
        uint64_t mask = (uint64_t)key->unk1c & elements->value;
        int64_t index = FUN_142058bd0(container, keySource, mask);
        if (index >= 0)
        {
            Element_1420a01b0* element = &elements[index + 1];
            if (element != 0)
            {
                if (out != 0)
                    *out = element->value;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1420a01b0

// @f4 0x1420a0220
namespace f4m_1420a0220 {
// src: PC_PDB_2019 0x1420a0220
// Scaleform Hash<ASString, AS3::Value>::Get: looks the string up by its cached hash and returns a pointer to its
// value, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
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
    unsigned GetHash() const { return pNode->HashFlags; }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
    unsigned __int64 operator()(const ASString& str) const { return str.GetHash(); }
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
        unsigned __int64 hashValue = AltHashF()(key);
        hashValue &= ptable->SizeMask;
        __int64 index = findIndexCore(key, hashValue);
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

typedef GFx::ASString MovieDefKey;
typedef GFx::AS3::Value LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, GFx::ASStringHashFunctor > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 324>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, GFx::ASStringHashFunctor, AllocatorLH<MovieDefKey, 324>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace f4m_1420a0220

// @f4 0x1420a0270
namespace f4m_1420a0270 {
struct BSTArrayData_1420a0270
{
    void* data;
    uint32_t capacity;
};

struct Container_1420a0270
{
    BSTArrayData_1420a0270 array;
};

int64_t FUN_1420583a0(Container_1420a0270* container);

void* FUN_1420a0270(Container_1420a0270* container)
{
    int64_t index = FUN_1420583a0(container);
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
}   // namespace f4m_1420a0270

// @f4 0x1420a02b0
namespace f4m_1420a02b0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    ASStringNode* pLower;
    uint64_t unknown10;
    uint32_t RefCount;
    uint32_t HashFlags;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {
namespace ClassTraits {
class Traits;
}
namespace Instances {
namespace fl {
class Namespace {
public:
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint32_t RefCount;
    uint32_t unknown24;
    int64_t Kind : 4;
    uint64_t IsInterface : 1;
    void* VMRef;
    ASString Uri;
};
}
}

template <class T>
struct MultinameEntry {
    ASStringNode* Name;
    Instances::fl::Namespace* Ns;
    T Value;
};

template <class T>
struct MultinameSlot {
    int64_t Next;
    uint64_t Hash;
    MultinameEntry<T> Entry;
};

template <class T>
struct MultinameTable {
    uint64_t EntryCount;
    uint64_t Mask;
    MultinameSlot<T> Slots[1];
};

template <class T, unsigned int Stat>
class MultinameHash {
public:
    MultinameTable<T>* Table;
    T* Get(const ASString& name, const Instances::fl::Namespace& ns);
};
}
}
}

extern "C" void FUN_1420c6790(const Scaleform::GFx::AS3::Instances::fl::Namespace* ns);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420a02b0
template <>
ClassTraits::Traits** MultinameHash<ClassTraits::Traits*, 329>::Get(
    const ASString& name, const Instances::fl::Namespace& ns)
{
    ASStringNode* nameNode = name.pNode;
    ++nameNode->RefCount;

    Instances::fl::Namespace* context = const_cast<Instances::fl::Namespace*>(&ns);
    if (context != 0) {
        uint32_t flags = context->RefCount;
        context->RefCount = (flags + 1) & 0x8fbfffff;
    }

    MultinameTable<ClassTraits::Traits*>* table = Table;
    ClassTraits::Traits** result;
    if (table == 0)
        goto notFound;

    uint32_t nameHash = nameNode->HashFlags;
    ASStringNode* uri = context->Uri.pNode;
    int64_t kind = context->Kind;
    uint32_t uriHash = uri->HashFlags;
    uint32_t nameBits = nameHash & 0xffffff;
    uint32_t uriBits = (uriHash & 0xffffff) << 2;
    uint32_t kindBits = static_cast<uint32_t>(kind);
    uint64_t hash = (static_cast<uint64_t>(uriBits) ^ nameBits ^ kindBits) & table->Mask;

    int64_t index = static_cast<int64_t>(hash);
    MultinameSlot<ClassTraits::Traits*>* slot = &table->Slots[hash];
    if (slot->Next == -2 || slot->Hash != hash)
        goto notFound;

    for (;;) {
        if (slot->Hash == hash && slot->Entry.Name == nameNode
            && slot->Entry.Ns->Uri.pNode == uri && slot->Entry.Ns->Kind == kind) {
            if (index < 0)
                goto notFound;

            MultinameEntry<ClassTraits::Traits*>* found = &table->Slots[index].Entry;
            if (found == 0)
                goto notFound;

            result = &found->Value;
            goto release;
        }

        index = slot->Next;
        if (index == -1)
            goto notFound;
        slot = &table->Slots[index];
    }

notFound:
    result = 0;
release:
    if (context != 0 && (reinterpret_cast<uintptr_t>(context) & 1) == 0) {
        uint32_t flags = context->RefCount;
        if ((flags & 0x3fffff) != 0) {
            context->RefCount = flags - 1;
            FUN_1420c6790(context);
        }
    }

    if (--nameNode->RefCount == 0)
        nameNode->ReleaseNode();

    return result;
}

}
}
}
}   // namespace f4m_1420a02b0

// @f4 0x1420a04b0
namespace f4m_1420a04b0 {
struct Object_1420a04b0 {
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint32_t refCount;            
    uint32_t unk1c;               
};

struct Sibling_1420a04b0 {
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint32_t unk18;               
    uint32_t unk1c;               
    uint64_t unk20;               
    uint64_t unk28;               
    uint64_t unk30;               
};

struct Context_1420a04b0 {
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    uint32_t refCount;            
    uint32_t unk24;               
    int64_t tag;                  
    uint64_t unk30;               
    Sibling_1420a04b0* sibling;   
};

struct ValueNode_1420a04b0 {
    Object_1420a04b0* name;
    Context_1420a04b0* ns;
    uint8_t value;
};

struct Node_1420a04b0 {
    int64_t parent;
    uint64_t key;
    ValueNode_1420a04b0 val;
};

struct Table_1420a04b0 {
    uint64_t unk00;               
    uint64_t mask;                
    Node_1420a04b0 nodes[1];      
};

struct Registry_1420a04b0 {
    Table_1420a04b0* table;       
};

extern "C" { void FUN_1420c6790(Context_1420a04b0* context); void FUN_1421aca00(Object_1420a04b0* object); }

static inline int64_t lowNibble_1420a04b0(int64_t value)
{
    return (int64_t)((uint64_t)value << 60) >> 60;
}

uint8_t* FUN_1420a04b0(Registry_1420a04b0* registry, Object_1420a04b0** objectHandle, Context_1420a04b0* context)
{
    Object_1420a04b0* object = *objectHandle;
    ++object->refCount;

    if (context != 0) {
        uint32_t flags = context->refCount;
        context->refCount = (flags + 1) & 0x8fbfffff;
    }

    Table_1420a04b0* table = registry->table;
    uint8_t* result;

    if (table == 0)
        goto setResultNull;

    uint32_t objectKey = object->unk1c;
    Sibling_1420a04b0* sibling = context->sibling;
    int64_t tag = lowNibble_1420a04b0(context->tag);
    uint32_t siblingKey = sibling->unk1c;
    uint32_t objectBits = objectKey & 0xffffff;
    uint32_t siblingBits = (siblingKey & 0xffffff) << 2;
    uint32_t tagBits = (uint32_t)tag;
    uint64_t key = ((uint64_t)siblingBits ^ objectBits ^ tagBits) & table->mask;

    int64_t index = (int64_t)key;
    Node_1420a04b0* node = &table->nodes[key];

    if (node->parent == -2 || node->key != key)
        goto setResultNull;

    for (;;) {
        if (node->key == key
            && node->val.name == object
            && node->val.ns->sibling == sibling
            && lowNibble_1420a04b0(node->val.ns->tag) == tag) {
            if (index < 0)
                goto setResultNull;

            ValueNode_1420a04b0* found = &table->nodes[index].val;
            if (found == 0)
                goto setResultNull;

            result = &found->value;
            goto tail;
        }

        index = node->parent;
        if (index == -1)
            goto setResultNull;
        node = &table->nodes[index];
    }

setResultNull:
    result = 0;

tail:
    if (context != 0 && ((uintptr_t)context & 1) == 0) {
        uint32_t flags = context->refCount;
        if ((flags & 0x3fffff) != 0) {
            context->refCount = flags - 1;
            FUN_1420c6790(context);
        }
    }

    if (--object->refCount == 0)
        FUN_1421aca00(object);

    return result;
}
}   // namespace f4m_1420a04b0

// @f4 0x1420a06d0
namespace f4m_1420a06d0 {
namespace Scaleform { namespace GFx { namespace AS3 {
struct MemberInfo;
namespace AOT {
struct AOReg
{
    unsigned long MBInd;
    const MemberInfo* MI;
    unsigned long MINum;
};

// src: PC_PDB_2019 0x1420a06d0
const AOReg* GetAOReg(unsigned long ind, const AOReg* t, unsigned long size)
{
    unsigned long lo = 0;
    unsigned long hi = size - 1;
    while (lo <= hi)
    {
        unsigned long mid = (lo + hi) >> 1;
        const AOReg* e = &t[mid];
        if (e->MBInd == ind)
        {
            lo = mid;
            break;
        }
        if (ind < e->MBInd)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return t[lo].MBInd == ind ? &t[lo] : 0;
}
}}}}
}   // namespace f4m_1420a06d0

// @f4 0x1420a0760
namespace f4m_1420a0760 {
namespace Scaleform {
namespace GFx {

class DisplayObjectBase {
public:
    uint32_t slots[0x1b];
    unsigned char reserved;
    unsigned char kind;  // +0x6d
};

class DisplayObjContainer {
public:
    DisplayObjectBase* GetChildAt(unsigned int index) const;
};

class ChildObject {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void Choose(bool flag) = 0;

    void* first;
    void* second;
};

class DisplayObject {
public:
    unsigned char reserved[0x20];
    uint32_t refCount;  // +0x20
};

}  // namespace GFx
}  // namespace Scaleform

struct PtrBox {
    Scaleform::GFx::DisplayObject* p;
};

inline uint32_t scale4(uint32_t value) { return value * 4; }

struct SPtrResult {
    Scaleform::GFx::DisplayObject* pObject;

    SPtrResult() : pObject(0) {}
    SPtrResult(Scaleform::GFx::DisplayObject* p) : pObject(p) {
        if (p) {
            uint32_t count = p->refCount + 1;
            p->refCount = count & 0x8fbfffffu;
        }
    }
};

struct AvmDisplayObjContainerStub {
    unsigned char reserved[0x18];
    Scaleform::GFx::DisplayObjContainer* pContainer;  // +0x18

    SPtrResult FUN_1420a0760(unsigned int index);
};

SPtrResult AvmDisplayObjContainerStub::FUN_1420a0760(unsigned int index)
{
    Scaleform::GFx::DisplayObjectBase* child = pContainer->GetChildAt(index);
    if (child) {
        unsigned int slot = child->kind;
        Scaleform::GFx::ChildObject* obj =
            reinterpret_cast<Scaleform::GFx::ChildObject*>(&child->slots[slot]);
        obj->Choose(true);
        PtrBox box;
        box.p = obj->second
            ? reinterpret_cast<Scaleform::GFx::DisplayObject*>(obj->second)
            : reinterpret_cast<Scaleform::GFx::DisplayObject*>(obj->first);
        if (reinterpret_cast<uintptr_t>(box.p) & 1)
            box.p = reinterpret_cast<Scaleform::GFx::DisplayObject*>(reinterpret_cast<uintptr_t>(box.p) - 1);
        Scaleform::GFx::DisplayObject* selected = box.p;
        return SPtrResult(selected);
    }
    return SPtrResult();
}
}   // namespace f4m_1420a0760

// @f4 0x1420a07e0
namespace f4m_1420a07e0 {
namespace Scaleform {
namespace GFx {
class ASString;
class DisplayList;
class DisplayObject;
}
}
uint8_t * FUN_1420a07e0(uint8_t *self, uint8_t *a1, uint8_t *a2);
namespace Scaleform {
namespace GFx {
class DisplayList {
public:
    Scaleform::GFx::DisplayObject * GetDisplayObjectByName(Scaleform::GFx::ASString const &, bool) const;
};
}
}

uint8_t * FUN_1420a07e0(uint8_t *self, uint8_t *a1, uint8_t *a2)
{
    uint8_t *v1;
    struct { uint64_t v; } w_v2;

    v1 = ((uint8_t *)(((Scaleform::GFx::DisplayList *)((uint8_t *)(*(int64_t *)(self + 0x18) + 0xd8)))->GetDisplayObjectByName(*(Scaleform::GFx::ASString const *)(a2), true)));
    if (v1 != (uint8_t *)0x0) {
        v1 = v1 + (uint64_t)(uint8_t)v1[0x6d] * 4;
        (*(void (**)(uint8_t *, bool))(*(int64_t *)v1 + 0x70))(v1,true);
        w_v2.v = *(uint64_t *)(v1 + 0x10);
        if (w_v2.v == 0) {
            w_v2.v = *(uint64_t *)(v1 + 8);
        }
        if ((w_v2.v & 1) != 0) {
            w_v2.v = w_v2.v - 1;
        }
        *(uint64_t *)a1 = w_v2.v;
        if (w_v2.v != 0) {
            *(uint32_t *)(w_v2.v + 0x20) = *(int *)(w_v2.v + 0x20) + 1U & 0x8fbfffff;
            return a1;
        }
    }
    else {
        *(uint64_t *)a1 = 0;
    }
    return a1;
}
}   // namespace f4m_1420a07e0

// @f4 0x1420a08c0
namespace f4m_1420a08c0 {
struct VObject {
    virtual void Unk_00();
    virtual __int64 Unk_01();
};
typedef __int64 (*Callback)(__int64, __int64);

__int64 FUN_1420a08c0(__int64 obj)
{
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 ptr2;
    __int64 value3;
    __int64 ptr3;
    __int64 result;
    ptr = *(__int64*)((char*)*(__int64*)((char*)obj + 0x18) + 0x38);
    if (ptr != 0) {
        value = (unsigned int)*(unsigned char*)((char*)ptr + 0x6d);
        value2 = ((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr + value * 4) + 8))(ptr + (value << 2), ptr);
        if (value2 != 0) {
            if (value2 + -56 != 0) {
                ptr2 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x18) + 0x38);
                if (ptr2 != 0) {
                    value3 = ((VObject*)(ptr2 + ((__int64)(unsigned int)*(unsigned char*)((char*)ptr2 + 0x6d) << 2)))->Unk_01();
                    if (value3 != 0) {
                        ptr3 = value3 + -56;
                        goto done;
                    }
                }
                ptr3 = 0;
                done:
                result = *(__int64*)((char*)ptr3 + 0x10);
                if (result == 0) {
                    result = *(__int64*)((char*)ptr3 + 8);
                }
                if (((unsigned char)result & 1) == 0) goto done2;
                return result - 1;
            }
        }
    }
    result = 0;
    done2:
    return result;
}
}   // namespace f4m_1420a08c0

// @f4 0x1420a0940
namespace f4m_1420a0940 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* FUN_1420a0940(Object* apArg1)
{
    return apArg1->m18->m20;
}
}   // namespace f4m_1420a0940

// @f4 0x1420a0950
namespace f4m_1420a0950 {
void FUN_142123970(void*, const char*);

void* FUN_1420a0950(void* apArg1, void* apArg2)
{
    FUN_142123970(apArg2, "flash.display.Bitmap");
    return apArg2;
}
}   // namespace f4m_1420a0950

// @f4 0x1420a0980
namespace f4m_1420a0980 {
class Object_1420a0980 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void* unk78();

    uint8_t field08[0x10];
    void* owner;              
    void* cached;             
};

class Owner_1420a0980 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void* unk210();

    uint8_t field08[0x20];
    uint32_t id;              
};

void* FUN_1421fb050(void* manager, uint32_t* id);
void FUN_142123970(void* destination, void* source);
void FUN_142123730(void* destination, void* source);

void* FUN_1420a0980(Object_1420a0980* object, void* destination)
{
    void* source = object->cached;

    if (source != 0)
    {
        FUN_142123970(destination, source);
        return destination;
    }

    Owner_1420a0980* owner = (Owner_1420a0980*)object->owner;
    uint32_t id = owner->id;
    void* manager = owner->unk210();
    void* found = FUN_1421fb050(manager, &id);

    if (found == 0)
    {
        found = object->unk78();
        FUN_142123970(destination, found);
    }
    else
    {
        FUN_142123730(destination, found);
    }

    return destination;
}
}   // namespace f4m_1420a0980

// @f4 0x1420a0a00
namespace f4m_1420a0a00 {
void FUN_142123970(void*, const char*);

void* FUN_1420a0a00(void* apArg1, void* apArg2)
{
    FUN_142123970(apArg2, "flash.display.Loader");
    return apArg2;
}
}   // namespace f4m_1420a0a00

// @f4 0x1420a0a30
namespace f4m_1420a0a30 {
void FUN_142123970(void*, const char*);

void* FUN_1420a0a30(void* apArg1, void* apArg2)
{
    FUN_142123970(apArg2, "flash.text.StaticText");
    return apArg2;
}
}   // namespace f4m_1420a0a30

// @f4 0x1420a0a70
namespace f4m_1420a0a70 {
namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile int RefCount;
            char Data[1];
        };

        union
        {
            DataDesc* pData;
            uint64_t HeapTypeBits;
        };
    };

    namespace GFx
    {
        struct ASStringNode
        {
            uint8_t m_pad[0x18];
            volatile int RefCount;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* str, size_t len);
        };

        class ASConstString
        {
        public:
            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                uint8_t m_pad[0x208];
                ASStringManager* pStringMgr;
            };

            class VM
            {
            public:
                uint8_t m_pad[0x10];
                MovieRoot* pMovieRoot;
            };

            class Traits
            {
            public:
                uint8_t m_pad[0x80];
                VM* pVM;
            };

            class Object
            {
            public:
                ASString GetASString(const String& str) const;

                uint8_t m_pad[0x28];
                Traits* pTraits;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420a0a70
Scaleform::GFx::ASString Scaleform::GFx::AS3::Object::GetASString(Scaleform::String const& str) const
{
    ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
    String::DataDesc* desc = reinterpret_cast<String::DataDesc*>(str.HeapTypeBits & ~static_cast<uint64_t>(3));
    ASStringNode* node = mgr->CreateStringNode(desc->Data, desc->Size & static_cast<size_t>(0x7fffffffffffffffULL));
    ASString result;
    result.pNode = node;
    ++node->RefCount;
    return result;
}
}   // namespace f4m_1420a0a70
