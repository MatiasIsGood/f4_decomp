// src/f4staging/f4blk_142050000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142058010
namespace f4m_142058010 {
struct FUN_142058010_Data
{
    uint64_t unk00;
    uint64_t mask; // 0x08
};

// Reasoned: a hash table; finds a key's slot (-1 without storage).
struct FUN_142058010_Table
{
    int64_t FUN_142058430(const int32_t* key, uint64_t bucket);
    int64_t FUN_142058010(const int32_t* key);

    FUN_142058010_Data* data; // 0x00
};

int64_t FUN_142058010_Table::FUN_142058010(const int32_t* key)
{
    if (!data)
        return -1;
    return FUN_142058430(key, data->mask & (int64_t)*key);
}
}   // namespace f4m_142058010

// @f4 0x142058030
namespace f4m_142058030 {
struct Entry { __int64 next; unsigned __int64 hash; unsigned int key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct HashSet {
    Table* table;
    __int64 FindCore(const unsigned int& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &table->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &table->e[index];
        }
        return index;
    }
    __int64 FUN_142058030(const unsigned int& key);
};
__int64 HashSet::FUN_142058030(const unsigned int& key) {
    if (!table) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & table->mask);
}
}   // namespace f4m_142058030

// @f4 0x1420580c0
namespace f4m_1420580c0 {
struct MaskHolder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct ObjectData
{
    MaskHolder* unknown000;
};

struct ValueData
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct TargetData
{
    ValueData* unknown000;
};

int64_t FUN_142058500(ObjectData* object, TargetData* target, uint64_t masked, MaskHolder* holder);

int64_t FUN_1420580c0(ObjectData* object, TargetData* target)
{
    MaskHolder* holder = object->unknown000;
    if (holder == 0)
        return -1;
    ValueData* value = target->unknown000;
    uint64_t masked = value->unknown01c & holder->mask;
    return FUN_142058500(object, target, masked, holder);
}
}   // namespace f4m_1420580c0

// @f4 0x1420580e0
namespace f4m_1420580e0 {
struct Entry { __int64 next; unsigned __int64 hash; void* key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct HashSet {
    Table* table;
    __int64 FindCore(void* const& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &table->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &table->e[index];
        }
        return index;
    }
    __int64 FUN_1420580e0(void* const& key);
};
__int64 HashSet::FUN_1420580e0(void* const& key) {
    if (!table) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & table->mask);
}
}   // namespace f4m_1420580e0

// @f4 0x142058170
namespace f4m_142058170 {
struct FUN_142058170_Data
{
    uint64_t unk00;
    uint64_t mask; // 0x08
};

// Reasoned: a hash table; finds a key's slot (-1 without storage).
struct FUN_142058170_Table
{
    int64_t FUN_142058660(const uint64_t* key, uint64_t bucket);
    int64_t FUN_142058170(const uint64_t* key);

    FUN_142058170_Data* data; // 0x00
};

int64_t FUN_142058170_Table::FUN_142058170(const uint64_t* key)
{
    if (!data)
        return -1;
    return FUN_142058660(key, data->mask & *key);
}
}   // namespace f4m_142058170

// @f4 0x142058190
namespace f4m_142058190 {
// src: PC_PDB_2019 0x142058190
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, Value>>::findIndexAlt: finds a dynamic attribute by name
// (cached string hash) in the object's attribute table and returns its index, or -1 when it is not there.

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
    unsigned __int64 GetHash() const { return pNode->HashFlags & 0x00FFFFFF; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
            unsigned __int64 operator()(const DynAttrsKey& key) const { return key.Name.GetHash(); }
        };

        bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

        unsigned int Flags;
        ASString Name;
    };
};
}
}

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
            return HashF()(data);
        }
    };

    template <class K>
    bool operator==(const K& key) const
    {
        return First == key;
    }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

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

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    Entry& E(unsigned __int64 index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::AS3::Object::DynAttrsKey AttrKey;
typedef HashNode<AttrKey, GFx::AS3::Value, AttrKey::HashFunctor> AttrNode;
typedef HashsetCachedNodeEntry<AttrNode, AttrNode::NodeHashF> AttrEntry;

template <>
template <>
__int64 HashSetBase<AttrNode, AttrNode::NodeHashF, AttrNode::NodeAltHashF, AllocatorLH<AttrKey, 2>,
                    AttrEntry>::findIndexAlt<AttrKey>(const AttrKey& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = AttrNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_142058190

// @f4 0x142058200
namespace f4m_142058200 {
struct HashKey {
    uint64_t a;
    uint64_t b;
};

struct HashEntry {
    int64_t next;
    uint64_t hash;
    HashKey key;
    uint64_t value;
};

struct HashTableData {
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

struct HashSet {
    int64_t FUN_142058200(const HashKey& key) const;

    HashTableData* table;
};

__forceinline uint64_t SDBM_Hash(const void* dataIn, size_t size, uint64_t seed = 5381) {
    const uint8_t* data = static_cast<const uint8_t*>(dataIn);
    uint64_t h = seed;
    while (size > 0) {
        size--;
        h = static_cast<uint64_t>(data[size]) + h * 65599;
    }
    return h;
}

__forceinline int64_t FindIndexCore(const HashTableData* table, const HashKey& key, uint64_t hashValue) {
    uint64_t index = hashValue;
    const HashEntry* e = &table->entries[index];
    if (e->next == -2 || e->hash != index) {
        return -1;
    }
    for (;;) {
        if (e->hash == hashValue && e->key.a == key.a && e->key.b == key.b) {
            return index;
        }
        index = e->next;
        if (index == static_cast<uint64_t>(-1)) {
            break;
        }
        e = &table->entries[index];
    }
    return -1;
}

// Returns the index of key, or -1.
int64_t HashSet::FUN_142058200(const HashKey& key) const {
    if (!table) {
        return -1;
    }
    uint64_t hashValue = SDBM_Hash(&key, sizeof(HashKey)) & table->mask;
    return FindIndexCore(table, key, hashValue);
}
}   // namespace f4m_142058200

// @f4 0x1420582a0
namespace f4m_1420582a0 {
struct S_1420582a0_elem {
    uint8_t unk00[0x1c];
    uint32_t f1c;
};

struct S_1420582a0_key {
    S_1420582a0_elem* a;
    struct {
        uint8_t unk00[0x28];
        int64_t f28;
        uint8_t unk30[8];
        S_1420582a0_elem* f38;
    }* b;
};

struct S_1420582a0_tbl {
    uint8_t unk00[8];
    uint64_t mask;
};

struct S_1420582a0 {
    S_1420582a0_tbl* tbl;
};

extern "C" int64_t FUN_1420587f0(S_1420582a0* self, const S_1420582a0_key* key, uint64_t hash);

int64_t fn_1420582a0(S_1420582a0* self, const S_1420582a0_key* key) {
    if (!self->tbl) {
        return -1;
    }
    uint64_t h1 = (uint32_t)((key->b->f28 << 0x3c) >> 0x3c);
    uint64_t h2 = (key->b->f38->f1c & 0xffffff) << 2;
    uint64_t h3 = key->a->f1c & 0xffffff;
    uint64_t hash = (h1 ^ h2 ^ h3) & self->tbl->mask;
    return FUN_1420587f0(self, key, hash);
}
}   // namespace f4m_1420582a0

// @f4 0x1420582f0
namespace f4m_1420582f0 {
// A form identity record.  src: reasoned from the dword at +0x1c being masked to 24 bits (a :24 bitfield).
struct FormRecord {
    uint32_t reserved00;
    uint32_t reserved04;
    uint32_t reserved08;
    uint32_t reserved0c;
    uint32_t reserved10;
    uint32_t reserved14;
    uint32_t reserved18;
    uint32_t formId : 24;
    uint32_t reserved1f : 8;
};

// The reference whose load-order index and form id take part in the hash.
struct FormRef {
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    int64_t modIndex : 4;
    uint64_t reserved28 : 60;
    uint64_t reserved30;
    FormRecord* formData;
};

struct LookupPair {
    FormRecord* first;
    FormRef* second;
};

struct HashTableHeader {
    uint64_t bucketCount;
    uint64_t hashMask;
};

struct HashTable {
    HashTableHeader* table;
};

extern "C" int64_t FUN_142058880(HashTable* table, LookupPair* pair, uint64_t hash);

int64_t FUN_1420582f0(HashTable* self, LookupPair* pair) {
    HashTableHeader* header = self->table;
    if (!header) return -1;

    FormRef* ref = pair->second;
    uint64_t hash = ((uint32_t)pair->first->formId ^
                     (uint32_t)((uint32_t)ref->formData->formId << 2) ^
                     (uint32_t)ref->modIndex) & header->hashMask;
    return FUN_142058880(self, pair, hash);
}
}   // namespace f4m_1420582f0

// @f4 0x142058340
namespace f4m_142058340 {
struct LookupTable
{
    void *entries;
    uint64_t mask;
};

struct Key
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint32_t field18;
    uint32_t hash;
};

uint64_t FUN_142058b00(LookupTable **table, Key **key, uint64_t bucket, LookupTable *data);

uint64_t FUN_142058340(LookupTable **table, Key **key)
{
    LookupTable *data = *table;
    if (!data)
        return static_cast<uint64_t>(-1);
    return FUN_142058b00(table, key, (*key)->hash & data->mask, data);
}
}   // namespace f4m_142058340

// @f4 0x142058360
namespace f4m_142058360 {
struct MaskHolder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct ObjectData
{
    MaskHolder* unknown000;
};

struct ValueData
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct TargetData
{
    ValueData* unknown000;
};

int64_t FUN_142058bd0(ObjectData* object, TargetData* target, uint64_t masked, MaskHolder* holder);

int64_t FUN_142058360(ObjectData* object, TargetData* target)
{
    MaskHolder* holder = object->unknown000;
    if (holder == 0)
        return -1;
    ValueData* value = target->unknown000;
    uint64_t masked = value->unknown01c & holder->mask;
    return FUN_142058bd0(object, target, masked, holder);
}
}   // namespace f4m_142058360

// @f4 0x142058380
namespace f4m_142058380 {
struct MaskHolder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct ObjectData
{
    MaskHolder* unknown000;
};

struct ValueData
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct TargetData
{
    ValueData* unknown000;
};

int64_t FUN_142058c50(ObjectData* object, TargetData* target, uint64_t masked, MaskHolder* holder);

int64_t FUN_142058380(ObjectData* object, TargetData* target)
{
    MaskHolder* holder = object->unknown000;
    if (holder == 0)
        return -1;
    ValueData* value = target->unknown000;
    uint64_t masked = value->unknown01c & holder->mask;
    return FUN_142058c50(object, target, masked, holder);
}
}   // namespace f4m_142058380

// @f4 0x1420583a0
namespace f4m_1420583a0 {
// Scaleform HashSetBase<HashNode<uint32_t, V>, FixedSizeHash<uint32_t>, ...>::findIndex (cached-hash entries).

typedef uint64_t UPInt_1420583a0;
typedef int64_t SPInt_1420583a0;

inline UPInt_1420583a0 SDBM_Hash_1420583a0(const void* dataIn, UPInt_1420583a0 size, UPInt_1420583a0 seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt_1420583a0 h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt_1420583a0)data[size];
    }
    return h;
}

struct FixedSizeHash_1420583a0
{
    UPInt_1420583a0 operator()(const uint32_t& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(uint32_t);
        return SDBM_Hash_1420583a0(p, size);
    }
};

struct Node_1420583a0
{
    uint32_t first;         // 0x10 in the entry
    uint32_t pad;
    uint64_t second;

    bool operator==(const uint32_t& key) const { return first == key; }
};

struct Entry_1420583a0
{
    UPInt_1420583a0 nextInChain;    // 0x00: -2 when the slot is empty, -1 at the end of a chain
    UPInt_1420583a0 hashValue;      // 0x08
    Node_1420583a0 value;           // 0x10

    bool IsEmpty() const { return nextInChain == (UPInt_1420583a0)-2; }
    UPInt_1420583a0 GetCachedHash(UPInt_1420583a0 maskValue) const { return hashValue; }
};

struct TableType_1420583a0
{
    UPInt_1420583a0 entryCount;
    UPInt_1420583a0 sizeMask;
};

struct HashSet_1420583a0
{
    TableType_1420583a0* table;

    const Entry_1420583a0& E(UPInt_1420583a0 index) const
    {
        return ((const Entry_1420583a0*)(table + 1))[index];
    }

    SPInt_1420583a0 FindIndexCore(const uint32_t& key, UPInt_1420583a0 hashValue) const
    {
        UPInt_1420583a0 index = hashValue;
        const Entry_1420583a0* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(table->sizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(table->sizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt_1420583a0)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt_1420583a0 FUN_1420583a0(const uint32_t& key) const;
};

SPInt_1420583a0 HashSet_1420583a0::FUN_1420583a0(const uint32_t& key) const
{
    if (!table)
        return -1;
    UPInt_1420583a0 hashValue = FixedSizeHash_1420583a0()(key) & table->sizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace f4m_1420583a0

// @f4 0x142058430
namespace f4m_142058430 {
// src: PC_PDB_2019 0x142058430
// HashSetBase<HashNode<int,AutoPtr<ArrayLH<WeakPtr<DisplayObject>>>>,IdentityHash<int>>::findIndexCore<int>
struct W4Node32 { int64_t Next; int32_t Hash; char Pad[0x14]; };
struct W4Table32 { int64_t Pad0; int64_t SizeMask; W4Node32 Nodes[1]; };
struct W4Set32 { W4Table32* pTable; };

__int64 FindIndexCoreI32(const W4Set32* self, const int& key, unsigned __int64 hashValue)
{
    int64_t index = (int64_t)hashValue;
    W4Node32* node = &self->pTable->Nodes[index];
    if (node->Next == -2) return -1;
    int64_t mask = self->pTable->SizeMask;
    if (((int64_t)node->Hash & mask) != (int64_t)hashValue) return -1;
    for (;;)
    {
        int64_t h = (int64_t)node->Hash;
        if ((h & mask) == (int64_t)hashValue && (int32_t)h == key) return index;
        int64_t next = node->Next;
        if (next == -1) return -1;
        index = next;
        node = &self->pTable->Nodes[index];
    }
}
}   // namespace f4m_142058430

// @f4 0x142058500
namespace f4m_142058500 {
namespace Scaleform
{

// The string node whose cached hash sits at +0x1c.
class ASStringNode
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

namespace GFx
{
struct ASStringNodeHashFunc
{
    size_t operator()(const ASStringNode* key) const { return key->m_hash; }
};
} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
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

typedef HashNode<ASStringNode*, int64_t, GFx::ASStringNodeHashFunc> StringNode;
typedef HashsetNodeEntry<StringNode, StringNode::NodeHashF> StringEntry;
typedef HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
                    AllocatorLH<ASStringNode*, 333>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x142058500
template <>
template <>
intptr_t StringHashSet::findIndexCore<ASStringNode*>(ASStringNode* const& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty &&
        (GFx::ASStringNodeHashFunc()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringNodeHashFunc()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace f4m_142058500

// @f4 0x142058580
namespace f4m_142058580 {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t hash;
};

struct Entry
{
    uint64_t next;
    Node* node;
};

struct Table
{
    uint8_t unknown000[0x8];
    uint64_t mask;
    Entry entries[1];
};

struct Object
{
    Table* table;
};

uint64_t FUN_142058580(Object* object, Node** found, uint64_t index)
{
    Table* table = object->table;
    uint64_t result = index;
    Entry* entry = &table->entries[index];
    if (entry->next == (uint64_t)-2)
        return (uint64_t)-1;
    if ((table->mask & entry->node->hash) != index)
        return (uint64_t)-1;
    while (true)
    {
        Node* node = entry->node;
        if ((table->mask & node->hash) == index)
        {
            if (node == *found)
                return result;
        }
        result = entry->next;
        if (result == (uint64_t)-1)
            break;
        entry = &table->entries[result];
    }
    return (uint64_t)-1;
}
}   // namespace f4m_142058580

// @f4 0x142058660
namespace f4m_142058660 {
// Slot of an open hash set keyed by its own value (Scaleform HashSet layout): chain link, value, payload.
struct HashEntry
{
    int64_t nextInChain;  // -2 empty, -1 end of chain
    uint64_t value;       // 0x08
    uint64_t payload[2];  // 0x10

    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t sizeMask) const { return value & sizeMask; }
};

// Table storage: entry count, mask, then the slots.
struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;      // 0x08
    HashEntry entries[1];   // 0x10
};

// Hash set handle.
struct HashSet
{
    HashTable* table;

    int64_t FUN_142058660(const uint64_t& key, uint64_t hashValue) const;
};

// Index of key in the chain starting at its home slot hashValue, or -1.
int64_t HashSet::FUN_142058660(const uint64_t& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const HashEntry* entry = &table->entries[index];
    if (entry->IsEmpty() || entry->GetCachedHash(table->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (entry->GetCachedHash(table->sizeMask) == hashValue && entry->value == key)
            return index;
        index = entry->nextInChain;
        if (index == (uint64_t)-1)
            break;
        entry = &table->entries[index];
    }
    return -1;
}
}   // namespace f4m_142058660

// @f4 0x1420587f0
namespace f4m_1420587f0 {
namespace Scaleform
{

template <class T, int N>
struct AllocatorDH
{
};

namespace GFx
{
namespace AS3
{

namespace ClassTraits
{
class Traits
{
    char pad0[0x28];

public:
    bool IsSame(const Traits& other) const
    {
        return Type == other.Type && ((Flags ^ other.Flags) & 0x0F) == 0;
    }

public:
    unsigned char Flags;

private:
    char pad1[0x0F];

public:
    uint64_t Type;
};
}

template <class T, int N>
struct MultinameHash
{
    struct Key
    {
        uint64_t Name;
        ClassTraits::Traits* Traits;

        struct HashFunctor
        {
            size_t operator()(const Key& key) const
            {
                return static_cast<size_t>(key.Name);
            }
        };

        bool operator==(const Key& other) const
        {
            return Name == other.Name && Traits->IsSame(*other.Traits);
        }
    };
};

}
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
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

typedef GFx::AS3::MultinameHash<GFx::AS3::ClassTraits::Traits*, 329> MultinameTraitsHash;
typedef MultinameTraitsHash::Key MultinameKey;
typedef HashNode<MultinameKey, GFx::AS3::ClassTraits::Traits*, MultinameKey::HashFunctor> MultinameNode;
typedef HashsetCachedNodeEntry<MultinameNode, MultinameNode::NodeHashF> MultinameEntry;
typedef HashSetBase<MultinameNode, MultinameNode::NodeHashF, MultinameNode::NodeAltHashF,
                    AllocatorDH<MultinameNode, 329>, MultinameEntry> MultinameHashSet;

// src: PC_PDB_2019 0x1420587f0
template <>
template <>
intptr_t MultinameHashSet::findIndexCore<MultinameKey>(const MultinameKey& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const MultinameEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != MultinameEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == MultinameEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return MultinameEntry::EndOfChain;
}
}
}   // namespace f4m_1420587f0

// @f4 0x142058880
namespace f4m_142058880 {
namespace Scaleform
{

template <class T, int N>
struct AllocatorDH
{
};

namespace GFx
{
namespace AS3
{

namespace ClassTraits
{
class Traits
{
    char pad0[0x28];

public:
    bool IsSame(const Traits& other) const
    {
        return Type == other.Type && ((Flags ^ other.Flags) & 0x0F) == 0;
    }

public:
    unsigned char Flags;

private:
    char pad1[0x0F];

public:
    uint64_t Type;
};
}

template <class T, int N>
struct MultinameHash
{
    struct Key
    {
        uint64_t Name;
        ClassTraits::Traits* Traits;

        struct HashFunctor
        {
            size_t operator()(const Key& key) const
            {
                return static_cast<size_t>(key.Name);
            }
        };

        bool operator==(const Key& other) const
        {
            return Name == other.Name && Traits->IsSame(*other.Traits);
        }
    };
};

}
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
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

typedef GFx::AS3::MultinameHash<bool, 2> MultinameBoolHash;
typedef MultinameBoolHash::Key MultinameKey;
typedef HashNode<MultinameKey, bool, MultinameKey::HashFunctor> MultinameNode;
typedef HashsetCachedNodeEntry<MultinameNode, MultinameNode::NodeHashF> MultinameEntry;
typedef HashSetBase<MultinameNode, MultinameNode::NodeHashF, MultinameNode::NodeAltHashF,
                    AllocatorDH<MultinameNode, 2>, MultinameEntry> MultinameHashSet;

// src: PC_PDB_2019 0x142058880
template <>
template <>
intptr_t MultinameHashSet::findIndexCore<MultinameKey>(const MultinameKey& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const MultinameEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != MultinameEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == MultinameEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return MultinameEntry::EndOfChain;
}
}
}   // namespace f4m_142058880

// @f4 0x142058970
namespace f4m_142058970 {
// permuter: matched under flags: /O2 /GS /MD /GR
// Scaleform hash-set lookup: finds the cached entry index for a key.  src: PDB 1.10.155

struct Namespace {
    const void* pName;    // 0x00
    const void* pParent;  // 0x08
    const void* pPackage; // 0x10
    const void* pTraits;  // 0x18
    const void* pNext;    // 0x20
    uint8_t     Flags;    // 0x28
    uint8_t     Kind;     // 0x29
    uint16_t    Reserved; // 0x2a
    uint32_t    RefCount; // 0x2c
    const void* pOwner;   // 0x30
    const void* pUri;     // 0x38
};

struct Multiname {
    const void*      pName;      // 0x00
    const Namespace* pNamespace; // 0x08
};

struct Key {
    const Multiname* pMultiname;
};

struct HashEntry {
    int64_t          Next;       // 0x00
    uint64_t         HashValue;  // 0x08
    const void*      pName;      // 0x10
    const Namespace* pNamespace; // 0x18
    const void*      pNode;      // 0x20
};

struct HashTable {
    uint64_t  TableSize;   // 0x00
    uint64_t  EntryCount;  // 0x08
    HashEntry Entries[1];  // 0x10
};

struct HashSet {
    HashTable* pTable;
};

int64_t FUN_142058970(const HashSet* __restrict self, const Key& key, uint64_t hashValue)
{
    int64_t index = (int64_t)hashValue;
    HashEntry* pentry;
    pentry = &self->pTable->Entries[index];

    if (pentry->Next == -2)
        return -1;
    if (pentry->HashValue != hashValue)
        return -1;

    for (;;)
    {
        if (pentry->HashValue == hashValue)
        {
            if (pentry->pName == key.pMultiname->pName)
            {
                uint8_t flags = key.pMultiname->pNamespace->Flags;
                if (pentry->pNamespace->pUri == key.pMultiname->pNamespace->pUri)
                {
                    if (((pentry->pNamespace->Flags ^ key.pMultiname->pNamespace->Flags) & 0x0f) == 0)
                        return index;
                }
            }
        }

        index = pentry->Next;
        if (index == -1)
            return -1;
        pentry = &self->pTable->Entries[index];
    }
}
}   // namespace f4m_142058970

// @f4 0x142058a00
namespace f4m_142058a00 {
namespace Scaleform
{
namespace GFx
{

// The string object an ASString handle refers to; its cached hash sits at +0x1c.
class ASStringObj
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

class ASString
{
public:
    const ASStringObj* m_pObj;

    size_t GetHash() const { return m_pObj->m_hash; }

    bool operator==(const ASString& other) const { return m_pObj == other.m_pObj; }
};

struct ASStringHashFunctor
{
    size_t operator()(const ASString& key) const { return key.GetHash(); }
};

} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeRef
    {
        const Key* pFirst;
        const Value* pSecond;
    };

    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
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

typedef HashNode<GFx::ASString, void*, GFx::ASStringHashFunctor> AStringNode;
typedef HashsetNodeEntry<AStringNode, AStringNode::NodeHashF> AStringEntry;
typedef HashSetBase<AStringNode, AStringNode::NodeHashF, AStringNode::NodeAltHashF,
                    AllocatorLH<GFx::ASString, 324>, AStringEntry> AStringHashSet;

// src: PC_PDB_2019 0x142058a00
template <>
template <>
intptr_t AStringHashSet::findIndexCore<AStringNode::NodeRef>(const AStringNode::NodeRef& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const AStringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != AStringEntry::Empty &&
        (GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == *key.pFirst)
                return index;

            index = entry->NextInChain;
            if (index == AStringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return AStringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace f4m_142058a00

// @f4 0x142058a80
namespace f4m_142058a80 {
struct Key {
    uint8_t pad0[0x1c];
    uint32_t hash;
};

struct Node {
    int64_t next;
    Key* key;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct Table {
    uint64_t unk0;
    uint64_t mask;
    Node nodes[1];
};

struct KeyRef {
    void* value;
};

struct Map {
    Table* table;
    int64_t Find(KeyRef** ref, uint64_t index);
};

int64_t Map::Find(KeyRef** ref, uint64_t index)
{
    int64_t result = (int64_t)index;
    Table* t = table;
    Node* n = &t->nodes[index];
    if (n->next != -2) {
        uint64_t mask = t->mask;
        if (((uint64_t)n->key->hash & mask) == index) {
            for (;;) {
                Key* k = n->key;
                if (((uint64_t)k->hash & mask) == index) {
                    if (k == (Key*)(*(void**)(*ref)))
                        return result;
                }
                result = n->next;
                if (result == -1)
                    break;
                n = &t->nodes[result];
            }
        }
    }
    return -1;
}
}   // namespace f4m_142058a80

// @f4 0x142058b00
namespace f4m_142058b00 {
namespace Scaleform
{

// The object a Ptr<ASStringNode> handle refers to; its cached hash sits at +0x1c.
class ASStringNode
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

template <class T>
class Ptr
{
public:
    T* m_pObj;

    size_t GetHash() const { return m_pObj->m_hash; }

    bool operator==(const Ptr& other) const { return m_pObj == other.m_pObj; }
};

namespace GFx
{
struct ASStringNodePtrHashFunc
{
    size_t operator()(const Ptr<ASStringNode>& key) const { return key.GetHash(); }
};
} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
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

typedef HashNode<Ptr<ASStringNode>, unsigned long, GFx::ASStringNodePtrHashFunc> StringNode;
typedef HashsetNodeEntry<StringNode, StringNode::NodeHashF> StringEntry;
typedef HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
                    AllocatorLH<Ptr<ASStringNode>, 333>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x142058b00
template <>
template <>
intptr_t StringHashSet::findIndexCore<Ptr<ASStringNode>>(const Ptr<ASStringNode>& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty &&
        (GFx::ASStringNodePtrHashFunc()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringNodePtrHashFunc()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace f4m_142058b00

// @f4 0x142058bd0
namespace f4m_142058bd0 {
// src: PC_PDB_2019 0x142058bd0
// Scaleform HashSetBase<HashNode<ASString, MovieImpl::StickyVarNode*>>::findIndexCore<ASString>: walks the
// natural bucket chain (hashes recomputed from the stored names) and returns the entry index of the name, or -1.

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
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
    unsigned __int64 GetHash() const { return pNode->HashFlags; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
    unsigned __int64 operator()(const ASString& str) const { return str.GetHash(); }
};

class MovieImpl
{
public:
    struct StickyVarNode;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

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

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::MovieImpl::StickyVarNode*, GFx::ASStringHashFunctor> StickyNode;
typedef HashsetNodeEntry<StickyNode, StickyNode::NodeHashF> StickyEntry;

template <>
template <>
__int64 HashSetBase<StickyNode, StickyNode::NodeHashF, StickyNode::NodeAltHashF, AllocatorLH<GFx::ASString, 324>,
                    StickyEntry>::findIndexCore<GFx::ASString>(const GFx::ASString& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const StickyEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace f4m_142058bd0

// @f4 0x142058c50
namespace f4m_142058c50 {
struct Item_142058c50 {
    uint8_t unk00[0x1c];
    uint32_t hash;
};

struct Entry_142058c50 {
    int64_t next;
    Item_142058c50* item;
    uint8_t unk10[0x20];
};

struct Table_142058c50 {
    uint64_t unk00;
    uint64_t mask;
    Entry_142058c50 entries[1];
};

struct HashMap_142058c50 {
    Table_142058c50* table;
};

int64_t FUN_142058c50(HashMap_142058c50* self, Item_142058c50** key, int64_t bucket)
{
    Table_142058c50* table = self->table;
    int64_t index = bucket;
    Entry_142058c50* entry = &table->entries[index];
    if (entry->next != -2 && (entry->item->hash & table->mask) == bucket)
    {
        for (;;)
        {
            Item_142058c50* item = entry->item;
            if ((item->hash & table->mask) == bucket && item == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace f4m_142058c50

// @f4 0x142058d70
namespace f4m_142058d70 {
namespace Scaleform { namespace GFx {

struct ASStringNodeHolder { void* pNode; };

class ASStringManager
{
public:
    void InitBuiltinArray(ASStringNodeHolder* builtins, const char** strings, unsigned count);
};

// src: PC_PDB_2019 0x142058d70
class ASStringBuiltinManagerT
{
public:
    ASStringNodeHolder Builtins[65];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

    ASStringBuiltinManagerT(ASStringManager* stringManager, const char** textStrings);
};

ASStringBuiltinManagerT::ASStringBuiltinManagerT(ASStringManager* stringManager, const char** textStrings)
{
    for (unsigned i = 0; i < 65; ++i)
        Builtins[i].pNode = 0;
    pStringManager = stringManager;
    pStaticStrings = textStrings;
    stringManager->InitBuiltinArray(Builtins, textStrings, 65);
}

}}
}   // namespace f4m_142058d70

// @f4 0x142058e40
namespace f4m_142058e40 {
void FUN_1420599e0(void* apThis);

void* FUN_142058e40(void* apThis)
{
	FUN_1420599e0(apThis);
	return apThis;
}
}   // namespace f4m_142058e40
