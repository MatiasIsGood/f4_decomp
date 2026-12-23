// src/f4staging/f4blk_1421e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421ee050
namespace f4m_1421ee050 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t FUN_1421efba0(Object* object);

Element* FUN_1421ee050(Object* object)
{
    int64_t index = FUN_1421efba0(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1421ee050

// @f4 0x1421ee090
namespace f4m_1421ee090 {
struct RefBase_1421ee090 {
    virtual void V0();
    virtual void AddRef();
    virtual void Release();
};
struct ShapeMesh_1421ee090 {
    uint64_t u00, u08;
    RefBase_1421ee090 ref;
};
struct PtrShape_1421ee090 { ShapeMesh_1421ee090* pObject; };
struct NodeRef_1421ee090 { ShapeMesh_1421ee090* const* pFirst; const PtrShape_1421ee090* pSecond; };
struct HashNode_1421ee090 {
    ShapeMesh_1421ee090* first;
    PtrShape_1421ee090 second;
    void operator=(const NodeRef_1421ee090& src) {
        first = *src.pFirst;
        const PtrShape_1421ee090* s = src.pSecond;
        if (s->pObject) s->pObject->ref.AddRef();
        if (second.pObject) second.pObject->ref.Release();
        second.pObject = s->pObject;
    }
};
struct Entry_1421ee090 {
    int64_t nextInChain;
    uint64_t cachedHash;
    HashNode_1421ee090 value;
};
struct Table_1421ee090 { uint64_t entryCount; uint64_t sizeMask; Entry_1421ee090 entries[1]; };
extern "C" void FUN_1421eec10(void* self, void* pmemAddr, const NodeRef_1421ee090& key, uint64_t hash);
static inline uint64_t FixedHash8_1421ee090(const void* data) {
    uint64_t size = 8;
    const uint8_t* p = static_cast<const uint8_t*>(data);
    uint64_t h = 5381;
    while (size) {
        h = h * 65599 + p[--size];
    }
    return h;
}
struct HashSet_1421ee090 {
    Table_1421ee090* pTable;
    int64_t FindIndexCore(const NodeRef_1421ee090& key, uint64_t hashValue) const {
        int64_t index = static_cast<int64_t>(hashValue);
        const Entry_1421ee090* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value.first == *key.pFirst) return index;
            index = e->nextInChain;
            if (index == -1) break;
            e = &pTable->entries[index];
        }
        return -1;
    }
    void Set(void* pmemAddr, const NodeRef_1421ee090& key);
};
// src: PC_PDB_2019 0x1421ee090
void HashSet_1421ee090::Set(void* pmemAddr, const NodeRef_1421ee090& key) {
    uint64_t hashValue = FixedHash8_1421ee090(key.pFirst);
    int64_t index = -1;
    if (pTable != 0) {
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    }
    if (index >= 0) {
        pTable->entries[index].value = key;
    } else {
        FUN_1421eec10(this, pmemAddr, key, hashValue);
    }
}
}   // namespace f4m_1421ee090

// @f4 0x1421ee1c0
namespace f4m_1421ee1c0 {
// src: PC_PDB_2019 0x1421ee1c0
// Scaleform::HashSetBase<HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId>>, ...>::Set<NodeRef>
// (Scaleform/GFx/GFx_MovieDef.cpp): stores the value for a resource id, adding a new entry when it is not present.

struct ResourceIdStandIn
{
    uint32_t idValue;
    bool operator==(const ResourceIdStandIn& other) const { return idValue == other.idValue; }
};

struct StringLHStandIn
{
    void* dataDesc;
};

// Scaleform::String::operator=(const String&)
void FUN_142123730(StringLHStandIn* destination, const StringLHStandIn* source);

struct ResourceNodeRef
{
    const ResourceIdStandIn* pFirst;
    const StringLHStandIn* pSecond;
};

struct ResourceHashNode
{
    ResourceIdStandIn first;
    StringLHStandIn second;

    ResourceHashNode& operator=(const ResourceNodeRef& src)
    {
        first = *src.pFirst;
        FUN_142123730(&second, src.pSecond);
        return *this;
    }
};

struct ResourceHashEntry
{
    int64_t nextInChain;      // -2 empty, -1 end of chain
    uint64_t hashValue;
    ResourceHashNode value;

    bool IsEmpty() const { return nextInChain == -2; }
};

struct ResourceHashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    ResourceHashEntry entries[1];
};

inline uint64_t HashResourceIdBytes(const void* data, uint64_t size)
{
    const uint8_t* bytes = (const uint8_t*)data;
    uint64_t hash = 5381;
    do
    {
        size--;
        hash = hash * 65599 + bytes[size];
    } while (size > 0);
    return hash;
}

struct ResourceHashSet
{
    ResourceHashTable* pTable;

    // Scaleform HashSetBase::add<NodeRef>
    void FUN_1421eefd0(void* pmemAddr, const ResourceNodeRef& key, uint64_t hashValue);

    ResourceHashEntry& E(int64_t index) { return pTable->entries[index]; }

    int64_t FindIndexCore(const ResourceNodeRef& key, uint64_t hashValue)
    {
        int64_t index = (int64_t)hashValue;
        ResourceHashEntry* entry = &E(index);
        if (entry->IsEmpty() || entry->hashValue != hashValue)
            return -1;
        for (;;)
        {
            if (entry->hashValue == hashValue && entry->value.first == *key.pFirst)
                return index;
            index = entry->nextInChain;
            if (index == -1)
                break;
            entry = &E(index);
        }
        return -1;
    }

    void FUN_1421ee1c0(void* pmemAddr, const ResourceNodeRef& key);
};

void ResourceHashSet::FUN_1421ee1c0(void* pmemAddr, const ResourceNodeRef& key)
{
    uint64_t hashValue = HashResourceIdBytes(key.pFirst, sizeof(ResourceIdStandIn));
    int64_t index = -1;
    if (pTable != 0)
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    if (index >= 0)
        E(index).value = key;
    else
        FUN_1421eefd0(pmemAddr, key, hashValue);
}
}   // namespace f4m_1421ee1c0

// @f4 0x1421ee2c0
namespace f4m_1421ee2c0 {
namespace Scaleform {

struct StringData {
    unsigned __int64 LengthAndFlags;  // length in the low 63 bits
    unsigned int RefCount;
    char Text[1];
};

struct String {
    unsigned __int64 HeapTypeBits;  // StringData pointer with flag bits in the low two bits
};

struct StringLH : String {};

struct HashSetBase {
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;
};

}  // namespace Scaleform

extern "C" unsigned __int64 FUN_142124630(const void* text, unsigned __int64 length, unsigned __int64 init);
extern "C" __int64 FUN_1421f0090(Scaleform::HashSetBase* self, const Scaleform::StringLH* key, unsigned __int64 hashAndMask);
extern "C" void FUN_142123730(Scaleform::String* dest, const Scaleform::StringLH* src);
extern "C" void FUN_1421ef780(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key, unsigned __int64 hash);

void FUN_1421ee2c0(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key)
{
    Scaleform::StringData* data = (Scaleform::StringData*)(key->HeapTypeBits & 0xFFFFFFFFFFFFFFFCull);
    unsigned __int64 hash = FUN_142124630(data->Text, data->LengthAndFlags & 0x7FFFFFFFFFFFFFFFull, 0x1505ull);
    Scaleform::HashSetBase::TableType* table = self->pTable;
    if (table != nullptr)
    {
        __int64 index = FUN_1421f0090(self, key, hash & table->SizeMask);
        if (index >= 0)
        {
            Scaleform::String* dest = (Scaleform::String*)&table[index + 2].EntryCount + index;
            FUN_142123730(dest, key);
            return;
        }
    }
    FUN_1421ef780(self, pmemAddr, key, hash);
}
}   // namespace f4m_1421ee2c0

// @f4 0x1421ee370
namespace f4m_1421ee370 {
extern "C" {
void __fastcall FUN_1421f77c0(void* self, void* pmemAddr);
void* __fastcall FUN_1421f09c0(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase_1421ee370 {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj_1421ee370 {
    uint64_t pad[2];
    RefBase_1421ee370 base;
};

struct Ptr_1421ee370 {
    RefObj_1421ee370* pObject;
    void Construct(const Ptr_1421ee370& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr_1421ee370& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct HashNode_1421ee370 {
    void* First;
    Ptr_1421ee370 Second;
    void Construct(const HashNode_1421ee370& src) {
        First = src.First;
        Second.Construct(src.Second);
    }
    void operator=(const HashNode_1421ee370& src) {
        First = src.First;
        Second = src.Second;
    }
};

struct Entry_1421ee370 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_1421ee370 Value;
    Entry_1421ee370(const Entry_1421ee370& o) {
        FUN_1421f09c0(this, &o);
    }
    void SetValue(const HashNode_1421ee370& k) { Value = k; }
};

struct TableType_1421ee370 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421ee370 Entries[1];
};

struct HashSetBase_1421ee370 {
    TableType_1421ee370* pTable;
    Entry_1421ee370& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_1421ee370& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee370
void HashSetBase_1421ee370::add(void* pmemAddr, const HashNode_1421ee370& key, size_t hashValue) {
    FUN_1421f77c0(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421ee370* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421ee370* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421ee370(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421ee370* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421ee370(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_1421ee370

// @f4 0x1421ee510
namespace f4m_1421ee510 {
extern "C" {
void __fastcall FUN_1421f7810(void* self, void* pmemAddr);
void __fastcall FUN_1421281b0(void* p);
void __fastcall FUN_1421f43a0(void* dst, const void* src);
}

namespace Scaleform {

struct HashNode_1421ee510 {
    uint32_t FirstId;
    uint32_t pad04;
    uint32_t HType;
    uint32_t pad0c;
    void* pResource;
    HashNode_1421ee510(const HashNode_1421ee510& o)
        : FirstId(o.FirstId), HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            FUN_1421281b0(pResource);
        }
    }
};

struct Entry_1421ee510 {
    intptr_t NextInChain;
    HashNode_1421ee510 Value;
    Entry_1421ee510(const Entry_1421ee510& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType_1421ee510 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421ee510 Entries[1];
};

struct HashSetBase_1421ee510 {
    TableType_1421ee510* pTable;
    Entry_1421ee510& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_1421ee510& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle hash node into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee510
void HashSetBase_1421ee510::add(void* pmemAddr, const HashNode_1421ee510& key, size_t hashValue) {
    FUN_1421f7810(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421ee510* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.FirstId = key.FirstId;
        pe->Value.HType = key.HType;
        pe->Value.pResource = key.pResource;
        if (pe->Value.HType == 0 && pe->Value.pResource) {
            FUN_1421281b0(pe->Value.pResource);
        }
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421ee510* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421ee510(*pe);
            FUN_1421f43a0(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421ee510* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421ee510(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            FUN_1421f43a0(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1421ee510

// @f4 0x1421eec10
namespace f4m_1421eec10 {
extern "C" {
void __fastcall FUN_1421ff2d0(void* self, void* pmemAddr, size_t newSize);
void* __fastcall FUN_1421f09c0(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase_1421eec10 {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj_1421eec10 {
    uint64_t pad[2];
    RefBase_1421eec10 base;
};

struct Ptr_1421eec10 {
    RefObj_1421eec10* pObject;
    void Construct(const Ptr_1421eec10& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr_1421eec10& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct NodeRef_1421eec10 {
    void* const* pFirst;
    const Ptr_1421eec10* pSecond;
};
struct HashNode_1421eec10 {
    void* First;
    Ptr_1421eec10 Second;
    void Construct(const NodeRef_1421eec10& src) {
        First = *src.pFirst;
        Second.Construct(*src.pSecond);
    }
    void operator=(const NodeRef_1421eec10& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
};

struct Entry_1421eec10 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_1421eec10 Value;
    Entry_1421eec10(const Entry_1421eec10& o) {
        FUN_1421f09c0(this, &o);
    }
    void SetValue(const NodeRef_1421eec10& k) { Value = k; }
};

struct TableType_1421eec10 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421eec10 Entries[1];
};

struct HashSetBase_1421eec10 {
    TableType_1421eec10* pTable;
    Entry_1421eec10& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_1421eec10& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421eec10
void HashSetBase_1421eec10::add(void* pmemAddr, const NodeRef_1421eec10& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1421ff2d0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1421ff2d0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421eec10* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421eec10* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421eec10(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421eec10* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421eec10(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_1421eec10

// @f4 0x1421eee00
namespace f4m_1421eee00 {
extern "C" {
void __fastcall FUN_1421ff450(void* self, void* pmemAddr, size_t newSize);
void __fastcall FUN_1421281b0(void* p);
void* __fastcall FUN_1421f4400(void* dst, const void* src);
}

namespace Scaleform {

struct ResourceHandle_1421eee00 {
    uint32_t HType;
    void* pResource;
    ResourceHandle_1421eee00(const ResourceHandle_1421eee00& o) : HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            FUN_1421281b0(pResource);
        }
    }
    void Construct(const ResourceHandle_1421eee00& o) {
        HType = o.HType;
        pResource = o.pResource;
        if (HType == 0 && pResource) {
            FUN_1421281b0(pResource);
        }
    }
};

struct NodeRef_1421eee00 {
    const uint32_t* pFirst;
    const ResourceHandle_1421eee00* pSecond;
};

struct HashNode_1421eee00 {
    uint32_t FirstId;
    ResourceHandle_1421eee00 Second;
    HashNode_1421eee00(const HashNode_1421eee00& o) : FirstId(o.FirstId), Second(o.Second) {}
    void Construct(const NodeRef_1421eee00& o) {
        FirstId = *o.pFirst;
        Second.Construct(*o.pSecond);
    }
};

struct Entry_1421eee00 {
    intptr_t NextInChain;
    HashNode_1421eee00 Value;
    Entry_1421eee00(const Entry_1421eee00& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType_1421eee00 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421eee00 Entries[1];
};

struct HashSetBase_1421eee00 {
    TableType_1421eee00* pTable;
    Entry_1421eee00& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_1421eee00& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle node ref into the coalesced hash set.
// src: PC_PDB_2019 0x1421eee00
void HashSetBase_1421eee00::add(void* pmemAddr, const NodeRef_1421eee00& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1421ff450(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1421ff450(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421eee00* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421eee00* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421eee00(*pe);
            FUN_1421f4400(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421eee00* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421eee00(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            FUN_1421f4400(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1421eee00
