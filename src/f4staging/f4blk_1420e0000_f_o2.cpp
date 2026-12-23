// src/f4staging/f4blk_1420e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ef470
namespace f4m_1420ef470 {
// Shared string node released when its count drops to zero.
struct ASStringNode {
    const char* data;
    void* manager;
    void* next;
    int32_t refCount;
    uint32_t hashFlags;
    void FUN_1421aca00();
};

struct AllocInfo {
    uint32_t statId;
    AllocInfo(uint32_t id) : statId(id) {}
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
    virtual void Unk0D();
    virtual void* AllocAutoHeap(const void* heapAddr, size_t size, const AllocInfo* info);
};
extern MemoryHeap* DAT_146577eb0;

uint32_t FUN_142040390(size_t value);

// Chained hash entry: next index (-2 when empty), string key, value.
struct StringHashEntry {
    int64_t nextInChain;
    ASStringNode* key;
    uint64_t value;

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear()
    {
        ASStringNode* node = key;
        if (node && --node->refCount == 0)
            node->FUN_1421aca00();
        nextInChain = -2;
    }
};

struct StringHashTable {
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct StringHashSet {
    StringHashTable* table;

    StringHashEntry& E(size_t index) { return reinterpret_cast<StringHashEntry*>(table + 1)[index]; }
    void FUN_142084170();
    void FUN_142055b80(void* heapAddr, ASStringNode* const& key, size_t hashValue);
    void FUN_1420ef470(void* heapAddr, size_t newSize);
};

void StringHashSet::FUN_1420ef470(void* heapAddr, size_t newSize)
{
    if (newSize == 0) {
        FUN_142084170();
        return;
    }
    if (newSize < 8)
        newSize = 8;
    else
        newSize = static_cast<size_t>(1) << (FUN_142040390(newSize - 1) + 1);

    StringHashSet newHash;
    newHash.table = 0;
    AllocInfo info(0x14d);
    newHash.table = static_cast<StringHashTable*>(
        DAT_146577eb0->AllocAutoHeap(heapAddr, sizeof(StringHashTable) + sizeof(StringHashEntry) * newSize, &info));
    newHash.table->entryCount = 0;
    newHash.table->sizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i)
        newHash.E(i).nextInChain = -2;

    if (table) {
        size_t n = table->sizeMask;
        for (size_t i = 0; i <= n; ++i) {
            StringHashEntry* e = &E(i);
            if (!e->IsEmpty()) {
                newHash.FUN_142055b80(heapAddr, e->key, e->key->hashFlags);
                e->Clear();
            }
        }
        DAT_146577eb0->Free(table);
    }
    table = newHash.table;
    newHash.table = 0;
}
}   // namespace f4m_1420ef470

// @f4 0x1420ef5c0
namespace f4m_1420ef5c0 {
struct AllocInfo_1420ef5c0 {
    uint32_t StatId;
};

struct MemoryHeap_1420ef5c0 {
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
    virtual void* Alloc(uintptr_t size, const AllocInfo_1420ef5c0* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_1420ef5c0* info);
};

extern MemoryHeap_1420ef5c0* DAT_146577eb0;
extern uint8_t FUN_142040390(uintptr_t v);
struct ASStringNode_1420ef5c0; extern void FUN_1421aca00(ASStringNode_1420ef5c0* node);
struct ASStringNode_1420ef5c0 { uint8_t unk00[0x18]; uint32_t refCount; uint32_t hashFlags; };
struct Val_1420ef5c0 { ASStringNode_1420ef5c0* First; void* Second; };

struct Entry_1420ef5c0 {
    intptr_t NextInChain;
    Val_1420ef5c0 Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        ASStringNode_1420ef5c0* n = Value.First; if (--n->refCount == 0) { FUN_1421aca00(n); }
        NextInChain = -2;
    }
};

struct TableType_1420ef5c0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_1420ef5c0 {
    TableType_1420ef5c0* pTable;

    __forceinline Entry_1420ef5c0& E(uintptr_t index) {
        return *(((Entry_1420ef5c0*)(pTable + 1)) + index);
    }
    void FUN_1420ef5c0(void* pmemAddr, uintptr_t newSize);
};

extern void FUN_142084200(HashSetBase_1420ef5c0* self);
extern void FUN_142055d70(HashSetBase_1420ef5c0* self, void* pmemAddr, const Val_1420ef5c0& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x1420ef5c0
void HashSetBase_1420ef5c0::FUN_1420ef5c0(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        FUN_142084200(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (FUN_142040390(newSize - 1) + 1);
    }

    HashSetBase_1420ef5c0 newHash;
    newHash.pTable = 0;
    AllocInfo_1420ef5c0 info;
    info.StatId = 0x144u;
    newHash.pTable = (TableType_1420ef5c0*)DAT_146577eb0->AllocAutoHeap(pmemAddr, sizeof(TableType_1420ef5c0) + sizeof(Entry_1420ef5c0) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_1420ef5c0* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = (uintptr_t)e->Value.First->hashFlags;
                FUN_142055d70(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1420ef5c0

// @f4 0x1420ef8c0
namespace f4m_1420ef8c0 {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* Slot68();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* DAT_146577eb0;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashEntry {
    uint32_t key;
    uintptr_t value;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    HashEntry entry;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void FUN_142084320(HashTable** table, void* owner);
int FUN_142040390(uint64_t value);
void FUN_142056060(HashTable** table, void* owner, HashEntry* entry, uint64_t hash);
void FUN_1420c6790(RefCountedNode* node);

void FUN_1420ef8c0(HashTable** table, void* owner, uint64_t requested)
{
    if (requested == 0) {
        FUN_142084320(table, owner);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (FUN_142040390(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 0x154;
    TableHolder fresh;
    fresh.table = 0;
    fresh.table = DAT_146577eb0->AllocAutoHeap(owner, capacity * sizeof(HashNode) + 16, &info);
    fresh.table->count = 0;
    fresh.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        fresh.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            HashEntry* entry = &node->entry;
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 4; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->entry.key)[--b];
                }
                FUN_142056060(&fresh.table, owner, entry, hash);
                if (entry->value) {
                    if (entry->value & 1) {
                        entry->value = entry->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(entry->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            FUN_1420c6790(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        DAT_146577eb0->Free(*table);
    }
    *table = fresh.table;
}
}   // namespace f4m_1420ef8c0

// @f4 0x1420efa50
namespace f4m_1420efa50 {
// src: PC_PDB_2019 0x1420efa50
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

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
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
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
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            public:
                UPInt operator()(const Ptr<ASStringNode>& str) const { return str->HashFlags; }
            };
        }
    }
}

typedef Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, Scaleform::GFx::AS3::ASStringNodePtrHashFunc,
                               Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 340>,
                               Scaleform::HashsetEntry<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, Scaleform::GFx::AS3::ASStringNodePtrHashFunc> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1420efa50

// @f4 0x1420efba0
namespace f4m_1420efba0 {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* Slot68();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* DAT_146577eb0;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    uintptr_t value;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void FUN_142084460(HashTable** table, void* owner);
int FUN_142040390(uint64_t value);
void FUN_142057ae0(HashTable** table, void* owner, uintptr_t* value, uint64_t hash);
void FUN_1420c6790(RefCountedNode* node);

void FUN_1420efba0(HashTable** table, void* owner, uint64_t requested)
{
    if (requested == 0) {
        FUN_142084460(table, owner);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (FUN_142040390(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 2;
    TableHolder fresh;
    fresh.table = 0;
    fresh.table = DAT_146577eb0->AllocAutoHeap(owner, capacity * sizeof(HashNode) + 16, &info);
    fresh.table->count = 0;
    fresh.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        fresh.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 8; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->value)[--b];
                }
                FUN_142057ae0(&fresh.table, owner, &node->value, hash);
                if (node->value) {
                    if (node->value & 1) {
                        node->value = node->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(node->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            FUN_1420c6790(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        DAT_146577eb0->Free(*table);
    }
    *table = fresh.table;
}
}   // namespace f4m_1420efba0

// @f4 0x1420efd40
namespace f4m_1420efd40 {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* Slot68();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* DAT_146577eb0;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    uintptr_t value;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void FUN_142084510(HashTable** table, void* owner);
int FUN_142040390(uint64_t value);
void FUN_142057c50(HashTable** table, void* owner, uintptr_t* value, uint64_t hash);
void FUN_1420c6790(RefCountedNode* node);

void FUN_1420efd40(HashTable** table, void* owner, uint64_t requested)
{
    if (requested == 0) {
        FUN_142084510(table, owner);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (FUN_142040390(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 2;
    TableHolder fresh;
    fresh.table = 0;
    fresh.table = DAT_146577eb0->AllocAutoHeap(owner, capacity * sizeof(HashNode) + 16, &info);
    fresh.table->count = 0;
    fresh.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        fresh.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 8; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->value)[--b];
                }
                FUN_142057c50(&fresh.table, owner, &node->value, hash);
                if (node->value) {
                    if (node->value & 1) {
                        node->value = node->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(node->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            FUN_1420c6790(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        DAT_146577eb0->Free(*table);
    }
    *table = fresh.table;
}
}   // namespace f4m_1420efd40

// @f4 0x1420efee0
namespace f4m_1420efee0 {
// src: PC_PDB_2019 0x1420efee0
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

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
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

// FixedSizeHash<ASString>::operator() was folded into another instantiation's name (0x142074d60).
Scaleform::UPInt FUN_142074d60(const void* pHash, const void* pData);

template <>
inline Scaleform::UPInt Scaleform::FixedSizeHash<Scaleform::GFx::ASString>::operator()(const Scaleform::GFx::ASString& data) const
{
    return FUN_142074d60(this, &data);
}

typedef Scaleform::HashSetBase<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>,
                               Scaleform::AllocatorDH<Scaleform::GFx::ASString, 2>,
                               Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString> > > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1420efee0
