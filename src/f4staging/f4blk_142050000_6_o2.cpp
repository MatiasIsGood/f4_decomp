// src/f4staging/f4blk_142050000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x142056060
namespace f4m_142056060 {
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

void FUN_1420833c0(Table* table);
void FUN_142070320(Value* destination, const Value* source);

inline void CopyValue(Value* destination, const Value* source)
{
    destination->number = source->number;
    destination->object = source->object;
    if (destination->object)
        destination->object->refCount = (destination->object->refCount + 1) & 0x8FBFFFFF;
}

// Inserts a value at the bucket for an index, relocating the occupant to a free slot when needed.
void FUN_142056060(Table* table, void* unused, Value* value, unsigned long long index)
{
    FUN_1420833c0(table);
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
            FUN_142070320(&node->value, value);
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
            FUN_142070320(&node->value, value);
            node->next = 0xFFFFFFFFFFFFFFFFull;
        }
    }
    node->key = index;
}
}   // namespace f4m_142056060

// @f4 0x1420561e0
namespace f4m_1420561e0 {
extern "C" {
void __fastcall FUN_1420ee6d0(void* self, void* pmemAddr, size_t newSize);
void __fastcall FUN_14206fa60(void* dst, const void* src);
}

namespace Scaleform {

struct AutoPtr_1420561e0 {
    void* pObject;
    mutable bool Owner;
    AutoPtr_1420561e0(const AutoPtr_1420561e0& o) : pObject(0) {
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void Construct(const AutoPtr_1420561e0& o) {
        pObject = 0;
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void operator=(const AutoPtr_1420561e0& o) {
        FUN_14206fa60(this, &o);
    }
};

struct NodeRef_1420561e0 {
    const int32_t* pFirst;
    const AutoPtr_1420561e0* pSecond;
};
struct HashNode_1420561e0 {
    int32_t First;
    AutoPtr_1420561e0 Second;
    HashNode_1420561e0(const HashNode_1420561e0& o) : First(o.First), Second(o.Second) {}
};

struct Entry_1420561e0 {
    intptr_t NextInChain;
    HashNode_1420561e0 Value;
    Entry_1420561e0(const Entry_1420561e0& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType_1420561e0 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1420561e0 Entries[1];
};

struct HashSetBase_1420561e0 {
    TableType_1420561e0* pTable;
    Entry_1420561e0& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_1420561e0& key, size_t hashValue);
};

// Inserts an integer-keyed AutoPtr entry into the coalesced hash set.
// src: PC_PDB_2019 0x1420561e0
void HashSetBase_1420561e0::add(void* pmemAddr, const NodeRef_1420561e0& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1420ee6d0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420ee6d0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1420561e0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = *key.pFirst;
        pe->Value.Second.Construct(*key.pSecond);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry_1420561e0* pblank = &E(blankIndex);
    size_t naturalIndex = (size_t)(intptr_t)pe->Value.First & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry_1420561e0(*pe);
        pe->Value.First = *key.pFirst;
        pe->Value.Second = *key.pSecond;
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry_1420561e0* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry_1420561e0(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->Value.First = *key.pFirst;
        pe->Value.Second = *key.pSecond;
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace f4m_1420561e0

// @f4 0x1420563b0
namespace f4m_1420563b0 {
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

template <>
class IdentityHash<int> {
public:
    __forceinline uint64_t operator()(const int& data) const {
        return static_cast<uint64_t>(data);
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

    void operator=(const NodeRef& src);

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
template <int SID>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    __forceinline void AddRef() const {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
    __forceinline void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;
    __forceinline SPtr(T* p) : pObject(p) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    SPtr& SetPtr(T* p);
    __forceinline SPtr& operator=(T* p) { return SetPtr(p); }
    __forceinline ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
};
}}

namespace GFx { namespace AS3 { namespace InstanceTraits {
class Function : public RefCountBaseGC<0x148> {};
}}}

typedef HashNode<unsigned long, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function>, FixedSizeHash<unsigned long> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<unsigned long, 0x154>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420563b0
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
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
}   // namespace f4m_1420563b0

// @f4 0x142056570
namespace f4m_142056570 {
extern void FUN_1420eea00(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct ASStringNode_142056570 {
    uint8_t pad00[0x1c];
    uint32_t HashFlags;
};

struct NodeRef_142056570 {
    ASStringNode_142056570* const* pFirst;
    int64_t const* pSecond;
};

struct HashNode_142056570 {
    ASStringNode_142056570* First;
    int64_t Second;
    HashNode_142056570(const HashNode_142056570& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_142056570& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry_142056570 {
    intptr_t NextInChain;
    HashNode_142056570 Value;
    Entry_142056570(const Entry_142056570& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef_142056570& key) { Value = key; }
};

struct TableType_142056570 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142056570 {
    TableType_142056570* pTable;
    Entry_142056570& E(size_t index) { return ((Entry_142056570*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef_142056570& key, size_t hashValue);
};

// Inserts an ASStringNode-keyed entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142056570
void HashSetBase_142056570::add(void* pmemAddr, const NodeRef_142056570& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1420eea00(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420eea00(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142056570* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142056570* pblank = &E(blankIndex);
        size_t naturalIndex = (size_t)pe->Value.First->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142056570(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142056570* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142056570(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_142056570

// @f4 0x142056700
namespace f4m_142056700 {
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

// src: PC_PDB_2019 0x142056700
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace f4m_142056700

// @f4 0x142056890
namespace f4m_142056890 {
extern "C" {
void __fastcall FUN_1420eec80(void* self, void* pmemAddr, size_t newSize);
void __fastcall FUN_1421281b0(void* p);
void __fastcall FUN_142128e20(void* p);
void* __fastcall FUN_14205bdd0(void* dst, const void* src);
}

namespace Scaleform {

struct Val_142056890 {
    void* pObject;
    uint32_t Flags;
    void Construct(const Val_142056890& src) {
        if (src.pObject) {
            FUN_1421281b0(src.pObject);
        }
        pObject = src.pObject;
        Flags = src.Flags;
    }
    void operator=(const Val_142056890& src) {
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

struct NodeRef_142056890 {
    void* const* pFirst;
    const Val_142056890* pSecond;
};
struct HashNode_142056890 {
    void* First;
    Val_142056890 Second;
};

struct Entry_142056890 {
    intptr_t NextInChain;
    HashNode_142056890 Value;
    Entry_142056890(const Entry_142056890& o) {
        FUN_14205bdd0(this, &o);
    }
    void SetValue(const NodeRef_142056890& k) {
        Value.First = *k.pFirst;
        Value.Second = *k.pSecond;
    }
};

struct TableType_142056890 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142056890 Entries[1];
};

struct HashSetBase_142056890 {
    TableType_142056890* pTable;
    Entry_142056890& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_142056890& key, size_t hashValue);
};

// Inserts a pointer-keyed refcounted value entry into the coalesced hash set.
// src: PC_PDB_2019 0x142056890
void HashSetBase_142056890::add(void* pmemAddr, const NodeRef_142056890& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1420eec80(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420eec80(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142056890* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = *key.pFirst;
        pe->Value.Second.Construct(*key.pSecond);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142056890* pblank = &E(blankIndex);
        size_t naturalIndex = (size_t)pe->Value.First & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142056890(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142056890* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142056890(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_142056890

// @f4 0x142056a60
namespace f4m_142056a60 {
struct ASStringNode
{
    unsigned char pad[0x18];
    int RefCount;
};

struct DynAttrsKey
{
    unsigned int Flags;
    unsigned char pad[4];
    ASStringNode* pNode;
};

struct NodeRef
{
    const DynAttrsKey* pFirst;
    const unsigned __int64* pSecond;
};

struct Bucket
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    unsigned __int64 Link;
    unsigned __int64 Hash;
    DynAttrsKey Key;
    unsigned __int64 Value[2];
};

struct HashSet
{
    Bucket* pTable;
};

extern "C"
{
    void FUN_1420eedd0(HashSet* self, void* pmemAddr, unsigned __int64 newCapacity);
    void FUN_14205af90(void* dest, const NodeRef* key);
    void FUN_14205af00(void* dest, const DynAttrsKey* src);
    void FUN_142080fd0(void* value, const unsigned __int64* src);
    void FUN_1421aca00(ASStringNode* pNode);
}

void FUN_142056a60(HashSet* self, void* pmemAddr, const NodeRef& key, unsigned __int64 hashValue)
{
    Bucket* pTable = self->pTable;
    if (pTable == nullptr)
    {
        FUN_1420eedd0(self, pmemAddr, 8);
    }
    else
    {
        unsigned __int64 sizeMask = pTable->SizeMask;
        if (5 * pTable->EntryCount <= 4 * sizeMask + 4)
        {
        }
        else
        {
            FUN_1420eedd0(self, pmemAddr, 2 * sizeMask + 2);
        }
    }

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;
    Bucket* table = self->pTable;
    unsigned __int64 oldLink = table[hashValue].Link;

    if (oldLink == (unsigned __int64)-2)
    {
        table[hashValue].Link = (unsigned __int64)-1;
        FUN_14205af90(&table[hashValue].Key, &key);
        table[hashValue].Hash = hashValue;
        return;
    }

    unsigned __int64 probe = hashValue;
    do
    {
        probe = (probe + 1) & table->SizeMask;
    } while (table[probe].Link != (unsigned __int64)-2);

    unsigned __int64* freeEntry = &table[probe].Link;

    if (table[hashValue].Hash == hashValue)
    {
        if (freeEntry != nullptr)
        {
            freeEntry[0] = oldLink;
            freeEntry[1] = table[hashValue].Hash;
            FUN_14205af00(freeEntry + 2, &table[hashValue].Key);
        }
        const DynAttrsKey* pFirst = key.pFirst;
        table[hashValue].Key.Flags = pFirst->Flags;
        ASStringNode* pNode = pFirst->pNode;
        ++pNode->RefCount;
        ASStringNode* oldNode = table[hashValue].Key.pNode;
        if (--oldNode->RefCount == 0)
            FUN_1421aca00(oldNode);
        table[hashValue].Key.pNode = pNode;
        FUN_142080fd0(table[hashValue].Value, key.pSecond);
        table[hashValue].Link = probe;
        table[hashValue].Hash = hashValue;
    }
    else
    {
        unsigned __int64* chain = &table[table[hashValue].Hash].Link;
        while (*chain != hashValue)
            chain = &table[*chain].Link;
        if (freeEntry != nullptr)
        {
            freeEntry[0] = oldLink;
            freeEntry[1] = table[hashValue].Hash;
            FUN_14205af00(freeEntry + 2, &table[hashValue].Key);
        }
        *chain = probe;
        const DynAttrsKey* pFirst = key.pFirst;
        table[hashValue].Key.Flags = pFirst->Flags;
        ASStringNode* pNode = pFirst->pNode;
        ++pNode->RefCount;
        ASStringNode* oldNode = table[hashValue].Key.pNode;
        if (--oldNode->RefCount == 0)
            FUN_1421aca00(oldNode);
        table[hashValue].Key.pNode = pNode;
        FUN_142080fd0(table[hashValue].Value, key.pSecond);
        table[hashValue].Link = (unsigned __int64)-1;
        table[hashValue].Hash = hashValue;
    }
}
}   // namespace f4m_142056a60

// @f4 0x142056c30
namespace f4m_142056c30 {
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

struct KeyPair {
    uint64_t a;
    uint64_t b;
};

struct HashNode;
extern void FUN_14206ffe0(HashNode* self, const void* src);    // HashNode::operator=(const NodeRef&)

struct HashNode {
    KeyPair First;
    GCPtr Second;

    struct NodeRef {
        const KeyPair* pFirst;
        const GCPtr* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src) { FUN_14206ffe0(this, &src); }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode::NodeRef& key, int64_t next) : NextInChain(next), Value(key) {}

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

extern void FUN_1420eef90(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void FUN_142056c30(HashSet* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        FUN_1420eef90(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        FUN_1420eef90(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
    }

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
}   // namespace f4m_142056c30

// @f4 0x142056e20
namespace f4m_142056e20 {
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

    struct NodeRef {
        const KeyValue* pFirst;
        const uint64_t* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        FUN_142071d30(&First, src.pFirst);
        Second = *src.pSecond;
    }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode::NodeRef& key, int64_t next) : NextInChain(next), Value(key) {}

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

extern void FUN_1420ef130(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void FUN_142056e20(HashSet* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        FUN_1420ef130(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        FUN_1420ef130(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
    }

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
}   // namespace f4m_142056e20
