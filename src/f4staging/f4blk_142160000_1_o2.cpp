// src/f4staging/f4blk_142160000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142161030
namespace f4m_142161030 {
namespace Scaleform { namespace GFx {
class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union { ASStringNode* pLower; ASStringNode* pNextAlloc; };
    unsigned long RefCount, HashFlags;
    unsigned Size;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASStringManager {
    unsigned char allocationState[64];
public:
    ASStringNode EmptyStringNode, NullStringNode;
};

class ASConstString {
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    void SetNull() {
        ASStringNode* node = &pNode->pManager->NullStringNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
};

namespace AS3 {
class VM;

class CheckResult {
    bool Result;
public:
    explicit CheckResult(bool result) : Result(result) {}
};

class Value {
    enum KindType { kString = 10, kObject = 12, kLastObject = 15 };
    unsigned long Flags;
    unsigned __int64 Bonus;
    union VU { void* VObject; unsigned __int64 raw[2]; } value;
public:
    bool IsNull() const {
        const unsigned long kind = Flags & 0x1f;
        return ((kind >= kObject && kind <= kLastObject) || kind == kString) && !value.VObject;
    }
    CheckResult Convert2String(ASString&) const;
};

template<class T> void ReadArg(VM&, unsigned, T&, unsigned, const Value*);

// src: PC_PDB_2019 0x142161030
template<>
void ReadArg<ASString>(VM&, unsigned n, ASString& result, unsigned argc, const Value* argv) {
    if (argc > n) {
        // Q14: Index directly in both branches instead of binding a local reference.
        if (argv[n].IsNull())
            result.SetNull();
        else
            argv[n].Convert2String(result);
    }
}
}}}
}   // namespace f4m_142161030

// @f4 0x1421610c0
namespace f4m_1421610c0 {
struct ASStringNode_1421610c0 { uint8_t unk00[0x1C]; uint32_t hashFlags; };
struct Namespace_1421610c0 {
    uint8_t unk00[0x28];
    int64_t kindBits;
    uint64_t unk30;
    ASStringNode_1421610c0* uriNode;
};

__forceinline uintptr_t HashNs_1421610c0(Namespace_1421610c0* ns) {
    uint32_t h = (ns->uriNode->hashFlags & 0xFFFFFFu) << 2;
    uint32_t k = (uint32_t)((ns->kindBits << 60) >> 60);
    return (uintptr_t)k ^ (uintptr_t)h;
}

struct Entry_1421610c0 {
    intptr_t NextInChain;
    Namespace_1421610c0* Value;

    __forceinline Entry_1421610c0(const Entry_1421610c0& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline uintptr_t GetCachedHash(uintptr_t mask) const { return HashNs_1421610c0(Value) & mask; }
    __forceinline void Clear() { NextInChain = -2; }
};

struct TableType_1421610c0 { uintptr_t EntryCount; uintptr_t SizeMask; };

struct HashSetBase_1421610c0 {
    TableType_1421610c0* pTable;
    __forceinline Entry_1421610c0& E(uintptr_t i) { return *(((Entry_1421610c0*)(pTable + 1)) + i); }
    void RemoveAlt(Namespace_1421610c0* const& key);
};

// src: PC_PDB_2019 0x1421610c0
void HashSetBase_1421610c0::RemoveAlt(Namespace_1421610c0* const& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = HashNs_1421610c0(key);
    intptr_t index = (intptr_t)(hashValue & pTable->SizeMask);
    Entry_1421610c0* e = &E((uintptr_t)index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (uintptr_t)index) {
        return;
    }
    intptr_t naturalIndex = index;
    intptr_t prevIndex = -1;
    while (e->GetCachedHash(pTable->SizeMask) != (uintptr_t)naturalIndex || e->Value != key) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1) return;
        e = &E((uintptr_t)index);
    }
    if (naturalIndex == index) {
        intptr_t nextIndex = e->NextInChain;
        if (nextIndex != -1) {
            Entry_1421610c0* nextEntry = &E((uintptr_t)nextIndex);
            e->Clear();
            new (e) Entry_1421610c0(*nextEntry);
            e = nextEntry;
        }
    } else {
        E((uintptr_t)prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_1421610c0

// @f4 0x142161320
namespace f4m_142161320 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

class MemoryHeap;

// ArrayDH<T, SID, SizePolicy>: Scaleform's dynamic array allocated on an explicit heap.
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt index) { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

namespace GFx {
namespace AS3 {

class Value {
public:
    void Swap(Value& other);

    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

} // namespace AS3
} // namespace GFx

namespace Alg {

template <class Array>
void ReverseArray(Array& arr) {
    SPInt from = 0;
    SPInt to = arr.GetSize() - 1;
    while (from < to) {
        arr[from].Swap(arr[to]);
        ++from;
        --to;
    }
}

// src: PC_PDB_2019 0x142161320
template void ReverseArray<ArrayDH<GFx::AS3::Value, 2, ArrayDefaultPolicy> >(
    ArrayDH<GFx::AS3::Value, 2, ArrayDefaultPolicy>& arr);

} // namespace Alg
} // namespace Scaleform
}   // namespace f4m_142161320

// @f4 0x1421613a0
namespace f4m_1421613a0 {
typedef uint64_t UPInt_1421613a0;
typedef int64_t SPInt_1421613a0;

struct Value_1421613a0
{
    Value_1421613a0& FUN_142080fd0(const Value_1421613a0& source);   // Assign

    char data[0x20];
};

// HashNode<uint64, Value>::NodeRef
struct NodeRef_1421613a0
{
    const uint64_t* pFirst;
    const Value_1421613a0* pSecond;
};

struct Entry_1421613a0
{
    bool IsEmpty() const { return nextInChain == -2; }
    UPInt_1421613a0 GetCachedHash(UPInt_1421613a0) const { return hashValue; }

    SPInt_1421613a0 nextInChain;        // 0x00
    UPInt_1421613a0 hashValue;          // 0x08
    uint64_t first;                     // 0x10
    Value_1421613a0 second;             // 0x18
};

struct TableType_1421613a0
{
    UPInt_1421613a0 entryCount;         // 0x00
    UPInt_1421613a0 sizeMask;           // 0x08
    Entry_1421613a0 entries[1];         // 0x10
};

inline UPInt_1421613a0 SDBM_Hash_1421613a0(const void* dataIn, UPInt_1421613a0 size, UPInt_1421613a0 seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt_1421613a0 h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt_1421613a0)data[size];
    }
    return h;
}

class HashSet_1421613a0
{
public:
    Entry_1421613a0& E(UPInt_1421613a0 index) const { return pTable->entries[index]; }
    void FUN_142161ba0(void* pmemAddr, const NodeRef_1421613a0& key, UPInt_1421613a0 hashValue);   // add
    void FUN_1421613a0(void* pmemAddr, const NodeRef_1421613a0& key);                              // Set

    SPInt_1421613a0 FindIndex(const uint64_t& key, UPInt_1421613a0 hashValue) const
    {
        UPInt_1421613a0 index = hashValue;
        const Entry_1421613a0* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->first == key)
                return index;
            index = e->nextInChain;
            if (index == (UPInt_1421613a0)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType_1421613a0* pTable;
};

void HashSet_1421613a0::FUN_1421613a0(void* pmemAddr, const NodeRef_1421613a0& key)
{
    UPInt_1421613a0 hashValue = SDBM_Hash_1421613a0(key.pFirst, sizeof(uint64_t));
    if (pTable)
    {
        SPInt_1421613a0 index = FindIndex(*key.pFirst, hashValue & pTable->sizeMask);
        if (index >= 0)
        {
            Entry_1421613a0& entry = E(index);
            entry.first = *key.pFirst;
            entry.second.FUN_142080fd0(*key.pSecond);
            return;
        }
    }
    FUN_142161ba0(pmemAddr, key, hashValue);
}
}   // namespace f4m_1421613a0

// @f4 0x142161530
namespace f4m_142161530 {
struct RefCounted_142161530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Holder_142161530 {
    RefCounted_142161530* ptr;
    uint64_t unk08;
    uint32_t unk10;
};

void FUN_1421aca00(RefCounted_142161530* object);

void FUN_142161530(Holder_142161530* a, Holder_142161530* b)
{
    RefCounted_142161530* aPtr = a->ptr;
    ++aPtr->refCount;

    RefCounted_142161530* aOld = a->ptr;
    uint64_t aUnk08 = a->unk08;
    uint32_t aUnk10 = a->unk10;

    RefCounted_142161530* bPtr = b->ptr;
    ++bPtr->refCount;

    RefCounted_142161530* aOldPtr = a->ptr;
    if (--aOldPtr->refCount == 0)
        FUN_1421aca00(aOldPtr);

    a->ptr = bPtr;
    a->unk08 = b->unk08;
    a->unk10 = b->unk10;

    ++aPtr->refCount;

    RefCounted_142161530* bOldPtr = b->ptr;
    if (--bOldPtr->refCount == 0)
        FUN_1421aca00(bOldPtr);

    b->ptr = aPtr;
    b->unk08 = aUnk08;
    b->unk10 = aUnk10;

    if (--aPtr->refCount == 0)
        FUN_1421aca00(aPtr);
}
}   // namespace f4m_142161530

// @f4 0x1421615d0
namespace f4m_1421615d0 {
struct ASStringNode_1421615d0 {
    uint8_t unk00[0x1C];
    uint32_t hashFlags;
};

struct Namespace_1421615d0 {
    uint8_t unk00[0x28];
    int64_t kindBits;
    uint64_t unk30;
    ASStringNode_1421615d0* uriNode;
};

struct Entry_1421615d0 {
    intptr_t NextInChain;
    Namespace_1421615d0* Value;

    __forceinline Entry_1421615d0(const Entry_1421615d0& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetValue(Namespace_1421615d0* const& v) { Value = v; }
};

struct TableType_1421615d0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_1421615d0 {
    TableType_1421615d0* pTable;

    __forceinline Entry_1421615d0& E(uintptr_t index) {
        return *(((Entry_1421615d0*)(pTable + 1)) + index);
    }
    __forceinline void CheckExpand(void* pmemAddr);
    void add(void* pmemAddr, Namespace_1421615d0* const& key, uintptr_t hashValue);
};

extern void FUN_1421a7640(HashSetBase_1421615d0* self, void* pmemAddr, uintptr_t newSize);

__forceinline void HashSetBase_1421615d0::CheckExpand(void* pmemAddr) {
    if (pTable == 0) {
        FUN_1421a7640(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1421a7640(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

__forceinline uintptr_t HashNs_1421615d0(Namespace_1421615d0* ns) {
    uint32_t h = (ns->uriNode->hashFlags & 0xFFFFFFu) << 2;
    uint32_t k = (uint32_t)((ns->kindBits << 60) >> 60);
    return (uintptr_t)k ^ (uintptr_t)h;
}

// src: PC_PDB_2019 0x1421615d0
void HashSetBase_1421615d0::add(void* pmemAddr, Namespace_1421615d0* const& key, uintptr_t hashValue) {
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_1421615d0* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        naturalEntry->NextInChain = -1;
        naturalEntry->SetValue(key);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_1421615d0* blankEntry = &E((uintptr_t)blankIndex);
        if ((HashNs_1421615d0(naturalEntry->Value) & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry_1421615d0(*naturalEntry);
            naturalEntry->SetValue(key);
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(HashNs_1421615d0(naturalEntry->Value) & pTable->SizeMask);
            for (;;) {
                Entry_1421615d0* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_1421615d0(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->SetValue(key);
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace f4m_1421615d0

// @f4 0x142161760
namespace f4m_142161760 {
extern "C" {
void __fastcall FUN_142181c50(void* self, void* pmemAddr);
}

namespace Scaleform {

struct HashNode_142161760 {
    uint64_t First;
    uint64_t Second;
};

struct Entry_142161760 {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode_142161760 Value;
    Entry_142161760(const Entry_142161760& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_142161760 {
    uint64_t EntryCount;
    uint64_t SizeMask;
    Entry_142161760 Entries[1];
};

struct HashSetBase_142161760 {
    TableType_142161760* pTable;
    Entry_142161760& E(int64_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_142161760& key, uint64_t hashValue);
};

// Inserts a cached-hash key-value node into the coalesced hash set.
// src: PC_PDB_2019 0x142161760
void HashSetBase_142161760::add(void* pmemAddr, const HashNode_142161760& key, uint64_t hashValue) {
    FUN_142181c50(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    int64_t index = (int64_t)hashValue;
    Entry_142161760* naturalEntry = &E(index);
    if (naturalEntry->IsEmpty()) {
        naturalEntry->NextInChain = -1;
        naturalEntry->Value = key;
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());
        Entry_142161760* blankEntry = &E(blankIndex);
        uint64_t naturalHashValue = naturalEntry->HashValue;
        if (naturalHashValue == (uint64_t)index) {
            new (blankEntry) Entry_142161760(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            Entry_142161760* e = &E((int64_t)naturalHashValue);
            while (e->NextInChain != index) {
                e = &E(e->NextInChain);
            }
            new (blankEntry) Entry_142161760(*naturalEntry);
            e->NextInChain = blankIndex;
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142161760

// @f4 0x1421618a0
namespace f4m_1421618a0 {
extern "C" {
void __fastcall FUN_1421a78c0(void* self, void* pmemAddr, size_t newSize);
void __fastcall FUN_142163500(void* dst, const void* src, intptr_t next);
void __fastcall FUN_1421635e0(void* dst, const void* src);
void __fastcall FUN_142080fd0(void* dst, const void* src);
}

namespace Scaleform {

struct Value_1421618a0 {
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t v0;
    uint64_t v1;
};

struct HashNode_1421618a0 {
    uint64_t First;
    Value_1421618a0 Second;
};

struct Entry_1421618a0 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_1421618a0 Value;
};

struct TableType_1421618a0 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421618a0 Entries[1];
};

struct HashSetBase_1421618a0 {
    TableType_1421618a0* pTable;
    Entry_1421618a0& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_1421618a0& key, size_t hashValue);
};

// Inserts a cached uint64-Value entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421618a0
void HashSetBase_1421618a0::add(void* pmemAddr, const HashNode_1421618a0& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1421a78c0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1421a78c0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421618a0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        FUN_142163500(pe, &key, -1);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421618a0* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            if (pblank) {
                FUN_1421635e0(pblank, pe);
            }
            pe->Value.First = key.First;
            FUN_142080fd0(&pe->Value.Second, &key.Second);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421618a0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            if (pblank) {
                FUN_1421635e0(pblank, pe);
            }
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->Value.First = key.First;
            FUN_142080fd0(&pe->Value.Second, &key.Second);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_1421618a0

// @f4 0x142161a10
namespace f4m_142161a10 {
extern void FUN_1421a7760(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct NodeRef_142161a10 {
    void* const* pFirst;
    void* const* pSecond;
};

struct HashNode_142161a10 {
    void* First;
    void* Second;
    HashNode_142161a10(const HashNode_142161a10& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_142161a10& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry_142161a10 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_142161a10 Value;
    Entry_142161a10(const Entry_142161a10& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const NodeRef_142161a10& key) { Value = key; }
};

struct TableType_142161a10 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142161a10 {
    TableType_142161a10* pTable;
    Entry_142161a10& E(size_t index) { return ((Entry_142161a10*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef_142161a10& key, size_t hashValue);
};

// Inserts a cached-hash key-value entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142161a10
void HashSetBase_142161a10::add(void* pmemAddr, const NodeRef_142161a10& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1421a7760(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1421a7760(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142161a10* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142161a10* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142161a10(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142161a10* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142161a10(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142161a10

// @f4 0x142161ed0
namespace f4m_142161ed0 {
// src: PC_PDB_2019 0x142161ed0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSetBase<GFx::AS3::Value, Value::HashFunctor, ...>::findIndex<Value>(const Value&) const (symbols file)

// Scaleform::GFx::AS3::Value
class Value142161ed0;

// Scaleform::GFx::AS3::Value::HashFunctor
struct HashFunctor142161ed0
{
    // operator()(const Value&) const
    uint64_t FUN_142074ea0(const Value142161ed0& v) const;
};

// Scaleform::HashSetBase<Value, Value::HashFunctor, Value::HashFunctor, AllocatorGH<Value, 2>, HashsetCachedEntry<Value, Value::HashFunctor> >
class HashSet142161ed0
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    // findIndexCore<Value>(const Value&, UPInt) const
    int64_t FUN_142162240(const Value142161ed0& key, uint64_t hashValue) const;

    int64_t FUN_142161ed0(const Value142161ed0& key) const;

    TableType* pTable;
};

int64_t HashSet142161ed0::FUN_142161ed0(const Value142161ed0& key) const
{
    if (pTable == 0) {
        return -1;
    }
    uint64_t hashValue = HashFunctor142161ed0().FUN_142074ea0(key) & pTable->SizeMask;
    return FUN_142162240(key, hashValue);
}
}   // namespace f4m_142161ed0

// @f4 0x142161f30
namespace f4m_142161f30 {
namespace Scaleform {
class String { public: static size_t BernsteinHashFunction(const void* pdataIn, size_t size, size_t seed = 5381); };
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {
        template <class K> size_t operator()(const K& key) const { return HashF()(key); }
    };
};
template <class C, int SID> struct AllocatorGH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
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
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    TableType* pTable;
};
namespace GFx { namespace AS3 {
struct ClassInfo;
namespace Instances { namespace fl {
struct ConstStringKey { const char* pStr; };
class ConstStringHashFn {
public:
    size_t operator()(const ConstStringKey& key) const { return String::BernsteinHashFunction(key.pStr, strlen(key.pStr)); }
};
}}
}}
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;
typedef Instances::fl::ConstStringKey CSKey;
typedef HashNode<CSKey, const ClassInfo*, Instances::fl::ConstStringHashFn> CSNode;
typedef HashSetBase<CSNode, CSNode::NodeHashF, CSNode::NodeAltHashF, AllocatorGH<CSKey, 328>, HashsetCachedNodeEntry<CSNode, CSNode::NodeHashF> > CSHash;

// src: PC_PDB_2019 0x142161f30
template <>
template <>
intptr_t CSHash::findIndexAlt<CSKey>(const CSKey& key) const {
    if (pTable == 0)
        return -1;
    size_t hashValue = CSNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace f4m_142161f30

// @f4 0x142161fd0
namespace f4m_142161fd0 {
// Scaleform HashSetBase<HashNode<uint32_t, V>, FixedSizeHash<uint32_t>, ...>::findIndex (cached-hash entries).

typedef uint64_t UPInt_142161fd0;
typedef int64_t SPInt_142161fd0;

inline UPInt_142161fd0 SDBM_Hash_142161fd0(const void* dataIn, UPInt_142161fd0 size, UPInt_142161fd0 seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt_142161fd0 h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt_142161fd0)data[size];
    }
    return h;
}

struct ASString_142161fd0 { UPInt_142161fd0 pNode; };

struct FixedSizeHash_142161fd0
{
    UPInt_142161fd0 operator()(const ASString_142161fd0& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(ASString_142161fd0);
        return SDBM_Hash_142161fd0(p, size);
    }
};

struct Node_142161fd0
{
    ASString_142161fd0 first;
    char second[0x20];

    bool operator==(const ASString_142161fd0& key) const { return first.pNode == key.pNode; }
};

struct Entry_142161fd0
{
    UPInt_142161fd0 nextInChain;    // 0x00: -2 when the slot is empty, -1 at the end of a chain
    UPInt_142161fd0 hashValue;      // 0x08
    Node_142161fd0 value;           // 0x10

    bool IsEmpty() const { return nextInChain == (UPInt_142161fd0)-2; }
    UPInt_142161fd0 GetCachedHash(UPInt_142161fd0 maskValue) const { return hashValue; }
};

struct TableType_142161fd0
{
    UPInt_142161fd0 entryCount;
    UPInt_142161fd0 sizeMask;
};

struct HashSet_142161fd0
{
    TableType_142161fd0* table;

    const Entry_142161fd0& E(UPInt_142161fd0 index) const
    {
        return ((const Entry_142161fd0*)(table + 1))[index];
    }

    SPInt_142161fd0 FindIndexCore(const ASString_142161fd0& key, UPInt_142161fd0 hashValue) const
    {
        UPInt_142161fd0 index = hashValue;
        const Entry_142161fd0* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(table->sizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(table->sizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt_142161fd0)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt_142161fd0 FUN_142161fd0(const ASString_142161fd0& key) const;
};

SPInt_142161fd0 HashSet_142161fd0::FUN_142161fd0(const ASString_142161fd0& key) const
{
    if (!table)
        return -1;
    UPInt_142161fd0 hashValue = FixedSizeHash_142161fd0()(key) & table->sizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace f4m_142161fd0
