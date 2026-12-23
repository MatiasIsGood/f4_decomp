// src/f4staging/f4blk_142050000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142054090
namespace f4m_142054090 {
struct ASStringNode_142054090;
extern void FUN_1421aca00(ASStringNode_142054090* node);

struct ASStringNode_142054090 {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct ASString_142054090 {
    ASStringNode_142054090* pNode;
    __forceinline ASString_142054090(const ASString_142054090& o) : pNode(o.pNode) { ++pNode->refCount; }
    __forceinline ~ASString_142054090() {
        ASStringNode_142054090* n = pNode;
        if (--n->refCount == 0) { FUN_1421aca00(n); }
    }
};

struct HashNode_142054090 {
    ASString_142054090 First;
    void* Second;
    __forceinline HashNode_142054090(const HashNode_142054090& o) : First(o.First), Second(o.Second) {}
};

struct Entry_142054090 {
    intptr_t NextInChain;
    HashNode_142054090 Value;

    __forceinline Entry_142054090(const Entry_142054090& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline uintptr_t GetCachedHash(uintptr_t mask) const { return Value.First.pNode->hashFlags & mask; }
    __forceinline void Clear() {
        Value.~HashNode_142054090();
        NextInChain = -2;
    }
};

struct TableType_142054090 { uintptr_t EntryCount; uintptr_t SizeMask; };

struct HashSetBase_142054090 {
    TableType_142054090* pTable;
    __forceinline Entry_142054090& E(uintptr_t i) { return *(((Entry_142054090*)(pTable + 1)) + i); }
    void RemoveAlt(const ASString_142054090& key);
};

// src: PC_PDB_2019 0x142054090
void HashSetBase_142054090::RemoveAlt(const ASString_142054090& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = key.pNode->hashFlags;
    intptr_t index = (intptr_t)(hashValue & pTable->SizeMask);
    Entry_142054090* e = &E((uintptr_t)index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (uintptr_t)index) {
        return;
    }
    intptr_t naturalIndex = index;
    intptr_t prevIndex = -1;
    while (e->GetCachedHash(pTable->SizeMask) != (uintptr_t)naturalIndex || e->Value.First.pNode != key.pNode) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1) return;
        e = &E((uintptr_t)index);
    }
    if (naturalIndex == index) {
        intptr_t nextIndex = e->NextInChain;
        if (nextIndex != -1) {
            Entry_142054090* nextEntry = &E((uintptr_t)nextIndex);
            e->Clear();
            new (e) Entry_142054090(*nextEntry);
            e = nextEntry;
        }
    } else {
        E((uintptr_t)prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_142054090

// @f4 0x1420541b0
namespace f4m_1420541b0 {
extern "C" void FUN_1421aca00(void*);

struct ASStringNode {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint32_t refCount;
    uint32_t hashFlags;

    void AddRef() {
        refCount++;
    }

    void Release() {
        if (--refCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

template <typename T>
struct Ptr {
    T* pObject;

    Ptr(T* p) : pObject(p) {
        if (pObject) {
            pObject->AddRef();
        }
    }

    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

struct ASStringNodePtrHashFunc {
    uint64_t operator()(const Ptr<ASStringNode>& key) const {
        return key.pObject->hashFlags;
    }
};

struct HashsetEntry {
    int64_t nextInChain;
    Ptr<ASStringNode> value;
};

struct TableType {
    uint64_t entryCount;
    uint64_t sizeMask;
    HashsetEntry entries[1];
};

struct HashSetBase {
    TableType* pTable;

    void FUN_1420541b0(void* pmemAddr, ASStringNode* const& key);
};

extern "C" int64_t FUN_142058580(const HashSetBase* self, ASStringNode* const& key, uint64_t hashValue);
extern "C" void FUN_1420549d0(HashSetBase* self, void* pmemAddr, ASStringNode* const& key, uint64_t hashValue);

void HashSetBase::FUN_1420541b0(void* pmemAddr, ASStringNode* const& key)
{
    uint64_t hashValue = ASStringNodePtrHashFunc()(key);
    TableType* table = pTable;
    int64_t index = -1;
    if (table != 0) {
        index = f4m_1420541b0::FUN_142058580(this, key, hashValue & table->sizeMask);
    }
    if (index >= 0) {
        table->entries[index].value = key;
    } else {
        f4m_1420541b0::FUN_1420549d0(this, pmemAddr, key, hashValue);
    }
}
}   // namespace f4m_1420541b0

// @f4 0x142054280
namespace f4m_142054280 {
// Scaleform-style hash set Set(): hashes the key with an SDBM fixed-size hash,
// overwrites the matching entry if present, otherwise adds a new entry.

struct RefCountedObject_142054280
{
    void* vtable;
    void* unk08;
    void* unk10;
    unsigned long long unk18;
    unsigned int refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8FBFFFFF; }
};

void FUN_1420c6790(RefCountedObject_142054280* object);

struct ObjectPtr_142054280
{
    RefCountedObject_142054280* object;

    ObjectPtr_142054280(const ObjectPtr_142054280& other) : object(other.object)
    {
        if (object)
            object->AddRef();
    }

    ~ObjectPtr_142054280()
    {
        RefCountedObject_142054280* current = object;
        if (current) {
            if ((unsigned long long)current & 1) {
                object = (RefCountedObject_142054280*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    FUN_1420c6790(current);
                }
            }
        }
    }
};

struct ObjectPtrHash_142054280
{
    unsigned long long operator()(const ObjectPtr_142054280 data) const
    {
        const unsigned char* bytes = (const unsigned char*)&data;
        unsigned long long size = sizeof(data);
        unsigned long long h = 5381;
        while (size > 0) {
            size--;
            h = (h << 16) + (h << 6) - h + (unsigned long long)bytes[size];
        }
        return h;
    }
};

struct HashEntry_142054280
{
    long long nextInChain;
    unsigned long long hashValue;
    ObjectPtr_142054280 value;
};

struct HashTable_142054280
{
    unsigned long long entryCount;
    unsigned long long sizeMask;

    HashEntry_142054280& E(unsigned long long i) { return reinterpret_cast<HashEntry_142054280*>(this + 1)[i]; }
};

void FUN_1420d1930(ObjectPtr_142054280* slot, RefCountedObject_142054280* object);

struct ObjectHashSet_142054280
{
    HashTable_142054280* table;

    HashEntry_142054280& E(unsigned long long index) const { return table->E(index); }

    long long FindIndexCore(const ObjectPtr_142054280& key, unsigned long long hashValue) const
    {
        long long index = (long long)hashValue;
        const HashEntry_142054280* e = &E(index);
        if (e->nextInChain == -2 || e->hashValue != (unsigned long long)index)
            return -1;
        for (;;) {
            if (e->hashValue == hashValue && e->value.object == key.object)
                return index;
            index = e->nextInChain;
            if (index == -1)
                break;
            e = &E(index);
        }
        return -1;
    }

    void FUN_142054ba0(void* heapAddr, const ObjectPtr_142054280& key, unsigned long long hashValue);
    void FUN_142054280(void* heapAddr, const ObjectPtr_142054280& key);
};

void ObjectHashSet_142054280::FUN_142054280(void* heapAddr, const ObjectPtr_142054280& key)
{
    unsigned long long hashValue = ObjectPtrHash_142054280()(key);
    long long index = -1;
    if (table != 0)
        index = FindIndexCore(key, hashValue & table->sizeMask);
    if (index >= 0)
        FUN_1420d1930(&E(index).value, key.object);
    else
        FUN_142054ba0(heapAddr, key, hashValue);
}
}   // namespace f4m_142054280

// @f4 0x1420543a0
namespace f4m_1420543a0 {
struct ASStringNode_1420543a0
{
    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            FUN_1421aca00();
    }
    void FUN_1421aca00();   // ReleaseNode

    char pad00[0x18];
    int32_t refCount;       // 0x18
    uint32_t hashFlags;     // 0x1c
};

struct Value_1420543a0
{
    Value_1420543a0& FUN_142080fd0(const Value_1420543a0& source);   // Assign

    char data[0x20];
};

// Object::DynAttrsKey
struct DynAttrsKey_1420543a0
{
    uint32_t ns;                        // 0x00
    ASStringNode_1420543a0* name;       // 0x08
};

// HashNode<DynAttrsKey, Value>::NodeRef
struct NodeRef_1420543a0
{
    const DynAttrsKey_1420543a0* pFirst;
    const Value_1420543a0* pSecond;
};

struct Entry_1420543a0
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;                // 0x00
    uint64_t hashValue;                 // 0x08
    DynAttrsKey_1420543a0 key;          // 0x10
    Value_1420543a0 value;              // 0x20
};

struct TableType_1420543a0
{
    uint64_t entryCount;                // 0x00
    uint64_t sizeMask;                  // 0x08
    Entry_1420543a0 entries[1];         // 0x10
};

class HashSet_1420543a0
{
public:
    Entry_1420543a0& E(uint64_t index) const { return pTable->entries[index]; }
    void FUN_142056a60(void* pmemAddr, const NodeRef_1420543a0& key, uint64_t hashValue);   // add
    void FUN_1420543a0(void* pmemAddr, const NodeRef_1420543a0& key);                          // Set

    int64_t FindIndex(const ASStringNode_1420543a0* name, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry_1420543a0* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->key.name == name)
                return index;
            index = e->nextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType_1420543a0* pTable;
};

void HashSet_1420543a0::FUN_1420543a0(void* pmemAddr, const NodeRef_1420543a0& key)
{
    const DynAttrsKey_1420543a0* k = key.pFirst;
    ASStringNode_1420543a0* name = k->name;
    uint64_t hashValue = name->hashFlags & 0xffffff;
    if (pTable)
    {
        int64_t index = FindIndex(name, hashValue & pTable->sizeMask);
        if (index >= 0)
        {
            Entry_1420543a0& entry = E(index);
            entry.key.ns = k->ns;
            ASStringNode_1420543a0* newName = k->name;
            newName->AddRef();
            entry.key.name->Release();
            entry.key.name = newName;
            entry.value.FUN_142080fd0(*key.pSecond);
            return;
        }
    }
    FUN_142056a60(pmemAddr, key, hashValue);
}
}   // namespace f4m_1420543a0

// @f4 0x142054490
namespace f4m_142054490 {
struct ASStringNode_142054490 {
    uint32_t u00, u04, u08, u0c, u10, u14, u18;
    uint32_t hashFlags;
};
struct Namespace_142054490 {
    uint64_t u00, u08, u10, u18, u20;
    int64_t kind : 4;
    uint64_t u30;
    ASStringNode_142054490* uri;
};
struct Key_142054490 {
    ASStringNode_142054490* name;
    Namespace_142054490* ns;
};
struct NodeRef_142054490 { const Key_142054490* pFirst; void* const* pSecond; };
struct Entry_142054490 {
    int64_t nextInChain;
    uint64_t cachedHash;
    Key_142054490 first;
    void* second;
};
struct Table_142054490 { uint64_t entryCount; uint64_t sizeMask; Entry_142054490 entries[1]; };
extern "C" {
int64_t FUN_142058970(const void* self, const NodeRef_142054490& key, uint64_t hash);
void FUN_142071d30(Key_142054490* dst, const Key_142054490* src);
void FUN_142056e20(void* self, void* pmemAddr, const NodeRef_142054490& key, uint64_t hash);
}
struct HashSet_142054490 {
    Table_142054490* pTable;
    void Set(void* pmemAddr, const NodeRef_142054490& key);
};
// src: PC_PDB_2019 0x142054490
void HashSet_142054490::Set(void* pmemAddr, const NodeRef_142054490& key) {
    const Key_142054490* k = key.pFirst;
    Namespace_142054490* ns = k->ns;
    uint32_t h1 = static_cast<uint32_t>(ns->kind);
    uint32_t h2 = (ns->uri->hashFlags & 0xffffffU) << 2;
    uint32_t h3 = k->name->hashFlags & 0xffffffU;
    uint64_t hashValue = static_cast<uint64_t>(h1) ^ static_cast<uint64_t>(h2) ^ static_cast<uint64_t>(h3);
    Table_142054490* tbl = pTable;
    if (tbl != 0) {
        int64_t index = FUN_142058970(this, key, hashValue & tbl->sizeMask);
        if (index >= 0) {
            Entry_142054490& e = tbl->entries[index];
            FUN_142071d30(&e.first, k);
            e.second = *key.pSecond;
            return;
        }
    }
    FUN_142056e20(this, pmemAddr, key, hashValue);
}
}   // namespace f4m_142054490

// @f4 0x142054580
namespace f4m_142054580 {
// src: PC_PDB_2019 0x142054580 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, members RefCount, HashFlags, ReleaseNode)
        class ASStringNode
        {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            unsigned char unknown000[0x18];
            int RefCount;
            unsigned HashFlags;
        };

        // src: PDB 1.10.155 (class, member pNode)
        class ASString
        {
        public:
            unsigned GetHashFlags() const { return pNode->HashFlags; }
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (struct, the string hash functor)
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHashFlags(); }
        };

        // src: PDB 1.10.155 (class, nested struct of the movie)
        class MovieImpl
        {
        public:
            struct StickyVarNode;
        };
    }

    // src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        UPInt GetHash() const { return HashT()(First); }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry)
    template <class ValT, class HashT>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashT()(Value) & maskValue; }

        SPInt NextInChain;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef HashNode<GFx::ASString, GFx::MovieImpl::StickyVarNode*, GFx::ASStringHashFunctor> StickyNode;
    typedef HashSetBase<StickyNode, StickyNode::NodeHashF, StickyNode::NodeAltHashF,
        AllocatorLH<GFx::ASString, 324>, HashsetNodeEntry<StickyNode, StickyNode::NodeHashF> > StickySetBase;

    template void StickySetBase::Set<StickyNode::NodeRef>(void*, const StickyNode::NodeRef&);
}
}   // namespace f4m_142054580

// @f4 0x142054630
namespace f4m_142054630 {
// src: PC_PDB_2019 0x142054630 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, members RefCount, HashFlags, ReleaseNode)
        class ASStringNode
        {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            unsigned char unknown000[0x18];
            int RefCount;
            unsigned HashFlags;
        };

        // src: PDB 1.10.155 (class, member pNode)
        class ASString
        {
        public:
            unsigned GetHashFlags() const { return pNode->HashFlags; }
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (struct, the string hash functor)
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHashFlags(); }
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, Assign and the assignment); the members are one gap
            class Value
            {
            public:
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

            private:
                unsigned char unknown000[0x20];
            };
        }
    }

    // src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        UPInt GetHash() const { return HashT()(First); }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry)
    template <class ValT, class HashT>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashT()(Value) & maskValue; }

        SPInt NextInChain;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor> ValueNode;
    typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
        AllocatorLH<GFx::ASString, 324>, HashsetNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueSetBase;

    template void ValueSetBase::Set<ValueNode::NodeRef>(void*, const ValueNode::NodeRef&);
}
}   // namespace f4m_142054630

// @f4 0x1420546f0
namespace f4m_1420546f0 {
struct SPtr_1420546f0 { void* pObject; };
struct Entry_1420546f0 {
    int64_t nextInChain;
    uint64_t cachedHash;
    SPtr_1420546f0 value;
};
struct Table_1420546f0 { uint64_t entryCount; uint64_t sizeMask; Entry_1420546f0 entries[1]; };
extern "C" {
void FUN_142071530(SPtr_1420546f0* dst, const SPtr_1420546f0& src);
void FUN_142057c50(void* self, void* pmemAddr, const SPtr_1420546f0& key, uint64_t hash);
}
static inline uint64_t FixedHash8_1420546f0(const void* data) {
    const uint8_t* p = static_cast<const uint8_t*>(data);
    uint64_t size = 8;
    uint64_t h = 5381;
    while (size) {
        --size;
        h = ((h << 16) + (h << 6) - h) + p[size];
    }
    return h;
}
struct HashSet_1420546f0 {
    Table_1420546f0* pTable;
    int64_t FindIndexCore(const SPtr_1420546f0& key, uint64_t hashValue) const {
        if (!pTable) return -1;
        uint64_t index = hashValue;
        const Entry_1420546f0* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value.pObject == key.pObject) return static_cast<int64_t>(index);
            index = static_cast<uint64_t>(e->nextInChain);
            if (index == static_cast<uint64_t>(-1)) return -1;
            e = &pTable->entries[index];
        }
    }
    void Set(void* pmemAddr, const SPtr_1420546f0& key);
};
// src: PC_PDB_2019 0x1420546f0
void HashSet_1420546f0::Set(void* pmemAddr, const SPtr_1420546f0& key) {
    uint64_t hashValue = FixedHash8_1420546f0(&key);
    if (pTable != 0) {
        int64_t index = FindIndexCore(key, hashValue & pTable->sizeMask);
        if (index >= 0) {
            FUN_142071530(&pTable->entries[index].value, key);
            return;
        }
    }
    FUN_142057c50(this, pmemAddr, key, hashValue);
}
}   // namespace f4m_1420546f0

// @f4 0x1420547c0
namespace f4m_1420547c0 {
// src: Scaleform/GFx/AS3/AS3_All.cpp
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                union Extra
                {
                    uint64_t uiValue;
                    void* pvValue;
                };

                union VU
                {
                    uint64_t auValue[2];
                    void* apvValue[2];
                };

                Value()
                {
                }

                Value(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;

                }

                Value& operator=(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;

                    return *this;
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };
        }
    }

    namespace Alg
    {
        template <class T>
        void Swap(T& l, T& r)
        {
            T t = r;
            r = l;
            l = t;
        }
    }
}

// src: PC_PDB_2019 0x1420547c0
template void Scaleform::Alg::Swap<Scaleform::GFx::AS3::Value>(Scaleform::GFx::AS3::Value& l,
                                                                Scaleform::GFx::AS3::Value& r);
}   // namespace f4m_1420547c0

// @f4 0x142054810
namespace f4m_142054810 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern unsigned char DAT_146577cc8[];

uint8_t* FUN_142087060(void* object, uint32_t* result, uint32_t* out);
void FUN_1420d21f0(void* object, uint32_t value);

uint8_t* FUN_142054810(Object* object, uint8_t* flag)
{
    int success = 0;
    uint32_t result = 0;
    uint32_t out;

    if (*flag != 0)
    {
        uint8_t* status = FUN_142087060(object, &result, &out);
        if (*status != 0)
        {
            FUN_1420d21f0(object, out);
            success = 1;
        }
    }

    *flag = success;
    return *flag ? &object->unknown010 : DAT_146577cc8;
}
}   // namespace f4m_142054810

// @f4 0x142054880
namespace f4m_142054880 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern unsigned char DAT_146577ccc[];

uint8_t* FUN_142088350(void* object, uint32_t* result, uint32_t* out);
void FUN_1420d3a80(void* object, uint32_t value);

uint8_t* FUN_142054880(Object* object, uint8_t* flag)
{
    int success = 0;
    uint32_t result = 0;
    uint32_t out;

    if (*flag != 0)
    {
        uint8_t* status = FUN_142088350(object, &result, &out);
        if (*status != 0)
        {
            FUN_1420d3a80(object, out);
            success = 1;
        }
    }

    *flag = success;
    return *flag ? &object->unknown010 : DAT_146577ccc;
}
}   // namespace f4m_142054880

// @f4 0x1420548f0
namespace f4m_1420548f0 {
struct Result_FUN_1420548f0 {
    uint32_t valid;
};

extern "C" uint8_t DAT_146577cd0[];

struct Owner_FUN_1420548f0 {
    void* vtable;
    void* head;
    uint8_t member10;
};

void FUN_142087300(Owner_FUN_1420548f0* self, Result_FUN_1420548f0* res, double* value);
void FUN_1420d0e90(Owner_FUN_1420548f0* self, double value);

uint8_t* FUN_1420548f0(Owner_FUN_1420548f0* self, uint8_t* flag) {
    uint32_t ok = 0;
    Result_FUN_1420548f0 res;
    double value;
    res.valid = 0;
    if (*flag) {
        FUN_142087300(self, &res, &value);
        if ((uint8_t)res.valid) {
            FUN_1420d0e90(self, value);
            ok = 1;
        }
    }
    *flag = (uint8_t)ok;
    if ((uint8_t)ok) {
        return &self->member10;
    }
    return DAT_146577cd0;
}
}   // namespace f4m_1420548f0

// @f4 0x142054970
namespace f4m_142054970 {
extern "C" bool FUN_142086f10(void* self);
extern "C" void FUN_1420ce7d0(void* self, uint8_t flag);
extern "C" char DAT_146577cc4;

extern "C" char* FUN_142054970(void* self, uint8_t* flag)
{
    if (*flag != 0) {
        bool result = FUN_142086f10(self);
        FUN_1420ce7d0(self, static_cast<uint8_t>(result));
        return reinterpret_cast<char*>(self) + 0x10;
    }
    return &DAT_146577cc4;
}
}   // namespace f4m_142054970

// @f4 0x1420549d0
namespace f4m_1420549d0 {
struct ASStringNode_1420549d0;
extern void FUN_1421aca00(ASStringNode_1420549d0* node);

struct ASStringNode_1420549d0 {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct Ptr_1420549d0 {
    ASStringNode_1420549d0* pObject;
    __forceinline Ptr_1420549d0() {}
    __forceinline Ptr_1420549d0(ASStringNode_1420549d0* p) {
        if (p) { ++p->refCount; }
        pObject = p;
    }
    __forceinline Ptr_1420549d0(const Ptr_1420549d0& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr_1420549d0() {
        ASStringNode_1420549d0* p = pObject;
        if (p && --p->refCount == 0) {
            FUN_1421aca00(p);
        }
    }
    __forceinline Ptr_1420549d0& operator=(const Ptr_1420549d0& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        ASStringNode_1420549d0* old = pObject;
        if (old && --old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr_1420549d0& operator=(ASStringNode_1420549d0* p) {
        if (p) { ++p->refCount; }
        ASStringNode_1420549d0* old = pObject;
        if (old && --old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pObject = p;
        return *this;
    }
};



struct Entry_1420549d0 {
    intptr_t NextInChain;
    Ptr_1420549d0 Value;

    __forceinline Entry_1420549d0(const Entry_1420549d0& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry_1420549d0(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_1420549d0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_1420549d0 {
    TableType_1420549d0* pTable;

    __forceinline Entry_1420549d0& E(uintptr_t index) {
        return *(((Entry_1420549d0*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, ASStringNode_1420549d0* const& key, uintptr_t hashValue);
};

extern void FUN_1420efa50(HashSetBase_1420549d0* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x1420549d0
void HashSetBase_1420549d0::add(void* pmemAddr, ASStringNode_1420549d0* const& key, uintptr_t hashValue) {
    if (pTable == 0) {
        FUN_1420efa50(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420efa50(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_1420549d0* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_1420549d0(Ptr_1420549d0(key), -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_1420549d0* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->Value.pObject->hashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry_1420549d0(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.pObject->hashFlags & pTable->SizeMask);
            for (;;) {
                Entry_1420549d0* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_1420549d0(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace f4m_1420549d0

// @f4 0x142054ba0
namespace f4m_142054ba0 {
extern "C" {
void __fastcall FUN_1420efba0(void* self, void* pmemAddr, size_t newSize);
void __fastcall FUN_1420c6790(const void* p);
void* __fastcall FUN_1420d1930(void* self, void* p);
}

namespace Scaleform {

struct RefBase_142054ba0 {
    uint8_t pad00[0x20];
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if (((size_t)this & 1) == 0) {
            uint32_t r = RefCount;
            if ((r & 0x3fffff) != 0) {
                RefCount = r - 1;
                FUN_1420c6790(this);
            }
        }
    }
};

struct SPtr_142054ba0 {
    RefBase_142054ba0* pObject;
    SPtr_142054ba0(RefBase_142054ba0* p) : pObject(p) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    SPtr_142054ba0(const SPtr_142054ba0& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142054ba0() {
        if (pObject) {
            pObject->Release();
        }
    }
    void operator=(RefBase_142054ba0* p) { FUN_1420d1930(this, p); }
};

struct Entry_142054ba0 {
    intptr_t NextInChain;
    size_t HashValue;
    SPtr_142054ba0 Value;
    Entry_142054ba0(const SPtr_142054ba0& v, intptr_t next) : NextInChain(next), Value(v) {}
    Entry_142054ba0(const Entry_142054ba0& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
};

struct TableType_142054ba0 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142054ba0 Entries[1];
};

struct HashSetBase_142054ba0 {
    TableType_142054ba0* pTable;
    Entry_142054ba0& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, RefBase_142054ba0* const& key, size_t hashValue);
};

// Inserts a GC smart pointer cached entry into the coalesced hash set.
// src: PC_PDB_2019 0x142054ba0
void HashSetBase_142054ba0::add(void* pmemAddr, RefBase_142054ba0* const& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1420efba0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420efba0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142054ba0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        new (pe) Entry_142054ba0(SPtr_142054ba0(key), -1);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142054ba0* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142054ba0(*pe);
            pe->Value = key;
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142054ba0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142054ba0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->Value = key;
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142054ba0

// @f4 0x142054d80
namespace f4m_142054d80 {
extern "C" {
void __fastcall FUN_142083000(void* self, void* pmemAddr);
void __fastcall FUN_14206fa60(void* dst, const void* src);
}

namespace Scaleform {

struct AutoPtr_142054d80 {
    void* pObject;
    mutable bool Owner;
    AutoPtr_142054d80(const AutoPtr_142054d80& o) : pObject(0) {
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void Construct(const AutoPtr_142054d80& o) {
        pObject = 0;
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void operator=(const AutoPtr_142054d80& o) {
        FUN_14206fa60(this, &o);
    }
};

struct HashNode_142054d80 {
    int32_t First;
    AutoPtr_142054d80 Second;
    HashNode_142054d80(const HashNode_142054d80& o) : First(o.First), Second(o.Second) {}
};

struct Entry_142054d80 {
    intptr_t NextInChain;
    HashNode_142054d80 Value;
    Entry_142054d80(const Entry_142054d80& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType_142054d80 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142054d80 Entries[1];
};

struct HashSetBase_142054d80 {
    TableType_142054d80* pTable;
    Entry_142054d80& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_142054d80& key, size_t hashValue);
};

// Inserts an integer-keyed AutoPtr entry into the coalesced hash set.
// src: PC_PDB_2019 0x142054d80
void HashSetBase_142054d80::add(void* pmemAddr, const HashNode_142054d80& key, size_t hashValue) {
    FUN_142083000(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142054d80* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = key.First;
        pe->Value.Second.Construct(key.Second);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry_142054d80* pblank = &E(blankIndex);
    size_t naturalIndex = (size_t)(intptr_t)pe->Value.First & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry_142054d80(*pe);
        pe->Value.First = key.First;
        pe->Value.Second = key.Second;
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry_142054d80* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry_142054d80(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->Value.First = key.First;
        pe->Value.Second = key.Second;
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace f4m_142054d80

// @f4 0x142054f10
namespace f4m_142054f10 {
struct RefCounted {
    unsigned long long field_00;
    unsigned long long field_08;
    unsigned long long field_10;
    unsigned long long field_18;
    unsigned int refCount;
};

struct Value {
    int number;
    RefCounted* object;
};

struct Entry {
    unsigned long long next;
    unsigned long long key;
    Value value;
};

struct TableData {
    unsigned long long counter;
    unsigned long long mask;
    Entry entries[1];
};

struct Table {
    TableData* data;
};

void FUN_142083050(Table* table);
void FUN_14206fcb0(Value* destination, const Value* source);

inline void CopyValue(Value* destination, const Value* source)
{
    destination->number = source->number;
    destination->object = source->object;
    if (destination->object)
        destination->object->refCount = (destination->object->refCount + 1) & 0x8FBFFFFF;
}

// Inserts a value at the bucket for an index, relocating the occupant to a free slot when needed.
void FUN_142054f10(Table* table, void* unused, Value* value, unsigned long long index)
{
    FUN_142083050(table);
    index &= table->data->mask;
    ++table->data->counter;
    TableData* data = table->data;
    Entry* node = &data->entries[index];
    unsigned long long next = node->next;
    if (next == 0xFFFFFFFFFFFFFFFEull) {
        node->next = 0xFFFFFFFFFFFFFFFFull;
        CopyValue(&node->value, value);
    } else {
        unsigned long long mask = data->mask;
        unsigned long long freeIndex = index;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (data->entries[freeIndex].next != 0xFFFFFFFFFFFFFFFEull);
        Entry* freeSlot = &data->entries[freeIndex];
        if (node->key == index) {
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            FUN_14206fcb0(&node->value, value);
            node->next = freeIndex;
        } else {
            Entry* previous = &data->entries[node->key];
            while (previous->next != index)
                previous = &data->entries[previous->next];
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            previous->next = freeIndex;
            FUN_14206fcb0(&node->value, value);
            node->next = 0xFFFFFFFFFFFFFFFFull;
        }
    }
    node->key = index;
}
}   // namespace f4m_142054f10
