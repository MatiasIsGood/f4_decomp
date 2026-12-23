// src/f4staging/f4blk_142050000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142055090
namespace f4m_142055090 {
// Open-addressing hash set of AS3 string nodes.
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNext;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct AS3StringSetNode
{
    ASStringNode* First;
    __int64 Second;
};

struct AS3StringSetEntry
{
    unsigned __int64 HashKey;
    AS3StringSetNode Value;
};

struct AS3StringSetTable
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    AS3StringSetEntry Entries[1];
};

struct AS3StringSet
{
    AS3StringSetTable* pTable;
};

const unsigned __int64 kEmptyHashKey = (unsigned __int64)-2;
const unsigned __int64 kLastHashKey = (unsigned __int64)-1;

void FUN_1420830a0(AS3StringSet* set, const void* pmemAddr);  // HashSetBase::CheckExpand  // src: PDB 1.10.155

// Scaleform::HashSetBase<...>::add  // src: PDB 1.10.155
void FUN_142055090(AS3StringSet* set, const void* pmemAddr, const AS3StringSetNode* key,
                   unsigned __int64 hashValue)
{
    FUN_1420830a0(set, pmemAddr);

    hashValue &= set->pTable->SizeMask;
    ++set->pTable->EntryCount;
    AS3StringSetTable* pTable = set->pTable;

    if (pTable->Entries[hashValue].HashKey == kEmptyHashKey)
    {
        pTable->Entries[hashValue].HashKey = kLastHashKey;
        pTable->Entries[hashValue].Value.First = key->First;
        pTable->Entries[hashValue].Value.Second = key->Second;
        return;
    }

    unsigned __int64 sizeMask = pTable->SizeMask;
    unsigned __int64 next = hashValue;
    do
        next = sizeMask & (next + 1);
    while (pTable->Entries[next].HashKey != kEmptyHashKey);

    AS3StringSetEntry* pnext = &pTable->Entries[next];
    unsigned __int64 owner = (unsigned __int64)pTable->Entries[hashValue].Value.First->HashFlags & sizeMask;
    if (owner == hashValue)
    {
        if (pnext)
        {
            pnext->HashKey = pTable->Entries[hashValue].HashKey;
            pnext->Value.First = pTable->Entries[hashValue].Value.First;
            pnext->Value.Second = pTable->Entries[hashValue].Value.Second;
        }
        pTable->Entries[hashValue].Value.First = key->First;
        pTable->Entries[hashValue].Value.Second = key->Second;
        pTable->Entries[hashValue].HashKey = next;
    }
    else
    {
        AS3StringSetEntry* pprev = &pTable->Entries[owner];
        while (pprev->HashKey != hashValue)
            pprev = &pTable->Entries[pprev->HashKey];
        if (pnext)
        {
            pnext->HashKey = pTable->Entries[hashValue].HashKey;
            pnext->Value.First = pTable->Entries[hashValue].Value.First;
            pnext->Value.Second = pTable->Entries[hashValue].Value.Second;
        }
        pprev->HashKey = next;
        pTable->Entries[hashValue].Value.First = key->First;
        pTable->Entries[hashValue].Value.Second = key->Second;
        pTable->Entries[hashValue].HashKey = kLastHashKey;
    }
}
}   // namespace f4m_142055090

// @f4 0x1420551d0
namespace f4m_1420551d0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx { namespace AS3 {
class GASRefCountBase {};
class WeakProxy {};
}}

typedef GFx::AS3::GASRefCountBase* KeyT;
typedef GFx::AS3::WeakProxy* SecT;
typedef HashNode<KeyT, SecT, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420551d0
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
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
}   // namespace f4m_1420551d0

// @f4 0x142055310
namespace f4m_142055310 {
extern "C" {
void __fastcall FUN_142083140(void* self, void* pmemAddr);
void __fastcall FUN_1421281b0(void* p);
void __fastcall FUN_142128e20(void* p);
void* __fastcall FUN_14205bdd0(void* dst, const void* src);
}

namespace Scaleform {

struct Val_142055310 {
    void* pObject;
    uint32_t Flags;
    void Construct(const Val_142055310& src) {
        if (src.pObject) {
            FUN_1421281b0(src.pObject);
        }
        pObject = src.pObject;
        Flags = src.Flags;
    }
    void operator=(const Val_142055310& src) {
        if (src.pObject) {
            FUN_1421281b0(src.pObject);
        }
        if (pObject) {
            FUN_142128e20(pObject);
        }
        pObject = src.pObject;
        Flags = src.Flags;
    }
};

struct HashNode_142055310 {
    void* First;
    Val_142055310 Second;
};

struct Entry_142055310 {
    intptr_t NextInChain;
    HashNode_142055310 Value;
    Entry_142055310(const Entry_142055310& o) {
        FUN_14205bdd0(this, &o);
    }
    void SetValue(const HashNode_142055310& k) {
        Value.First = k.First;
        Value.Second = k.Second;
    }
};

struct TableType_142055310 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142055310 Entries[1];
};

struct HashSetBase_142055310 {
    TableType_142055310* pTable;
    Entry_142055310& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_142055310& key, size_t hashValue);
};

// Inserts a pointer-keyed refcounted value entry into the coalesced hash set.
// src: PC_PDB_2019 0x142055310
void HashSetBase_142055310::add(void* pmemAddr, const HashNode_142055310& key, size_t hashValue) {
    FUN_142083140(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142055310* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = key.First;
        pe->Value.Second.Construct(key.Second);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142055310* pblank = &E(blankIndex);
        size_t naturalIndex = (size_t)pe->Value.First & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142055310(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142055310* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142055310(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_142055310

// @f4 0x142055630
namespace f4m_142055630 {
namespace Scaleform
{
struct Namespace  // src: PDB 1.10.155
{
    char pad[0x20];        // 0x00
    unsigned int RefCount; // 0x20
};

struct HashNode  // src: PDB 1.10.155
{
    unsigned __int64 NsInd;      // 0x00
    unsigned __int64 NextMnInd;  // 0x08
    Namespace* pObject;          // 0x10
};  // 0x18

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;  // 0x00
    unsigned __int64 SizeMask;    // 0x08
};  // 0x10

struct EntryTail  // the three fields between the chain link and the object pointer
{
    unsigned __int64 HashValue;
    unsigned __int64 NsInd;
    unsigned __int64 NextMnInd;
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

extern "C" void FUN_1420831e0(Scaleform::HashSetBase* set, void* pmemAddr);  // HashSetBase::CheckExpand  // src: PDB 1.10.155
extern "C" void FUN_14206ff50(Scaleform::HashNode* dst, const Scaleform::HashNode& src);  // HashNode::operator=  // src: PDB 1.10.155

// Scaleform::HashSetBase<...>::add  // src: PC_PDB_2019 0x142055630
void FUN_142055630(Scaleform::HashSetBase* self, void* pmemAddr,
                   const Scaleform::HashNode& key, unsigned __int64 hashValue)
{
    FUN_1420831e0(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;
    Scaleform::TableType* pTable = self->pTable;

    unsigned __int64* v10 = &pTable[1].EntryCount + 5 * hashValue;
    unsigned __int64 v9 = v10[0];

    if (v9 == (unsigned __int64)-2)
    {
        v10[0] = (unsigned __int64)-1;
        v10[2] = key.NsInd;
        v10[3] = key.NextMnInd;
        Scaleform::Namespace* pObject = key.pObject;
        v10[4] = (unsigned __int64)pObject;
        if (pObject != nullptr)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    }
    else
    {
        unsigned __int64 v12 = hashValue;
        do
            v12 = pTable->SizeMask & (v12 + 1);
        while (*(&pTable[1].EntryCount + 5 * v12) != (unsigned __int64)-2);

        unsigned __int64* v13 = &pTable[2 * v12 + 1].EntryCount + v12;
        unsigned __int64 v14 = v10[1];
        if (v14 == hashValue)
        {
            if (v13 != nullptr)
            {
                v13[0] = v9;
                *(Scaleform::EntryTail*)(v13 + 1) = *(Scaleform::EntryTail*)(v10 + 1);
                Scaleform::Namespace* pObject = (Scaleform::Namespace*)v10[4];
                v13[4] = (unsigned __int64)pObject;
                if (pObject != nullptr)
                    pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
            }
            FUN_14206ff50((Scaleform::HashNode*)&v10[2], key);
            v10[0] = v12;
        }
        else
        {
            unsigned __int64* i = &pTable[2 * v14 + 1].EntryCount + v14;
            while (*i != hashValue)
                i = &pTable[2 * *i + 1].EntryCount + *i;
            if (v13 != nullptr)
            {
                v13[0] = v9;
                *(Scaleform::EntryTail*)(v13 + 1) = *(Scaleform::EntryTail*)(v10 + 1);
                Scaleform::Namespace* pObject = (Scaleform::Namespace*)v10[4];
                v13[4] = (unsigned __int64)pObject;
                if (pObject != nullptr)
                    pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
            }
            i[0] = v12;
            FUN_14206ff50((Scaleform::HashNode*)&v10[2], key);
            v10[0] = (unsigned __int64)-1;
        }
    }
    v10[1] = hashValue;
}
}   // namespace f4m_142055630

// @f4 0x1420557e0
namespace f4m_1420557e0 {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct GCObject {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct GCPtr {
    GCObject* pObject;

    GCPtr(const GCPtr& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

struct KeyValue {
    ASString Name;
    GCPtr Object;
};

extern void FUN_142071d30(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    uint64_t Second;

    void operator=(const HashNode& src)
    {
        FUN_142071d30(&First, &src.First);
        Second = src.Second;
    }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void FUN_142083230(HashSet* self, void* pmemAddr);   // HashSetBase::checkExpand

void FUN_1420557e0(HashSet* self, void* pmemAddr, const HashNode& key, uint64_t hashValue)
{
    FUN_142083230(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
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
}   // namespace f4m_1420557e0

// @f4 0x1420559b0
namespace f4m_1420559b0 {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct GCObject {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct GCPtr {
    GCObject* pObject;

    GCPtr(const GCPtr& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

struct KeyValue {
    ASString Name;
    GCPtr Object;
};

extern void FUN_142071dc0(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    bool Second;

    void operator=(const HashNode& src)
    {
        FUN_142071dc0(&First, &src.First);
        Second = src.Second;
    }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void FUN_142083280(HashSet* self, void* pmemAddr);   // HashSetBase::checkExpand

void FUN_1420559b0(HashSet* self, void* pmemAddr, const HashNode& key, uint64_t hashValue)
{
    FUN_142083280(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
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
}   // namespace f4m_1420559b0

// @f4 0x142055b80
namespace f4m_142055b80 {
struct ASStringNode_142055b80;
extern void FUN_1421aca00(ASStringNode_142055b80* node);

struct ASStringNode_142055b80 {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct Ptr_142055b80 {
    ASStringNode_142055b80* pObject;
    __forceinline Ptr_142055b80() {}
    __forceinline Ptr_142055b80(ASStringNode_142055b80* p) {
        if (p) { ++p->refCount; }
        pObject = p;
    }
    __forceinline Ptr_142055b80(const Ptr_142055b80& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr_142055b80() {
        ASStringNode_142055b80* p = pObject;
        if (p && --p->refCount == 0) {
            FUN_1421aca00(p);
        }
    }
    __forceinline Ptr_142055b80& operator=(const Ptr_142055b80& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        ASStringNode_142055b80* old = pObject;
        if (old && --old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr_142055b80& operator=(ASStringNode_142055b80* p) {
        if (p) { ++p->refCount; }
        ASStringNode_142055b80* old = pObject;
        if (old && --old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pObject = p;
        return *this;
    }
};

struct HashNode_142055b80 {
    Ptr_142055b80 First;
    uint32_t Second;
    __forceinline HashNode_142055b80(const HashNode_142055b80& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode_142055b80& operator=(const HashNode_142055b80& o) {
        First = o.First;
        Second = o.Second;
        return *this;
    }
};

struct Entry_142055b80 {
    intptr_t NextInChain;
    HashNode_142055b80 Value;

    __forceinline Entry_142055b80(const Entry_142055b80& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry_142055b80(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_142055b80 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142055b80 {
    TableType_142055b80* pTable;

    __forceinline Entry_142055b80& E(uintptr_t index) {
        return *(((Entry_142055b80*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const HashNode_142055b80& key, uintptr_t hashValue);
};

extern void FUN_1420ef470(HashSetBase_142055b80* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142055b80
void HashSetBase_142055b80::add(void* pmemAddr, const HashNode_142055b80& key, uintptr_t hashValue) {
    if (pTable == 0) {
        FUN_1420ef470(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420ef470(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_142055b80* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_142055b80(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_142055b80* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry_142055b80(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask);
            for (;;) {
                Entry_142055b80* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_142055b80(*naturalEntry);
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
}   // namespace f4m_142055b80

// @f4 0x142055d70
namespace f4m_142055d70 {
extern "C" {
void __fastcall FUN_142083320(void* self, void* pmemAddr);
void __fastcall FUN_1421aca00(void* node);
}

namespace Scaleform {

struct ASStringNode_142055d70 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_142055d70 {
    ASStringNode_142055d70* pNode;
    ASString_142055d70(const ASString_142055d70& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_142055d70& o) {
        ASStringNode_142055d70* n = o.pNode;
        n->RefCount++;
        ASStringNode_142055d70* old = pNode;
        if (--old->RefCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = n;
    }
};

struct HashNode_142055d70 {
    ASString_142055d70 First;
    void* Second;
    HashNode_142055d70(const HashNode_142055d70& o) : First(o.First), Second(o.Second) {}
    void operator=(const HashNode_142055d70& o) {
        First = o.First;
        Second = o.Second;
    }
};

struct Entry_142055d70 {
    intptr_t NextInChain;
    HashNode_142055d70 Value;
    Entry_142055d70(const Entry_142055d70& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const HashNode_142055d70& key) { Value = key; }
};

struct TableType_142055d70 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142055d70 Entries[1];
};

struct HashSetBase_142055d70 {
    TableType_142055d70* pTable;
    Entry_142055d70& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_142055d70& key, size_t hashValue);
};

// Inserts an ASString-keyed node into the coalesced hash set.
// src: PC_PDB_2019 0x142055d70
void HashSetBase_142055d70::add(void* pmemAddr, const HashNode_142055d70& key, size_t hashValue) {
    FUN_142083320(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142055d70* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.First.pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = key.Second;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142055d70* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142055d70(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142055d70* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142055d70(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_142055d70
