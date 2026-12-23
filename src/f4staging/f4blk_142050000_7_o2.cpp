// src/f4staging/f4blk_142050000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x142057030
namespace f4m_142057030 {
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

    struct NodeRef {
        const KeyValue* pFirst;
        const bool* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        FUN_142071dc0(&First, src.pFirst);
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

extern void FUN_1420ef2d0(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void FUN_142057030(HashSet* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        FUN_1420ef2d0(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        FUN_1420ef2d0(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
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
}   // namespace f4m_142057030

// @f4 0x142057240
namespace f4m_142057240 {
struct ASStringNode_142057240;
extern void FUN_1421aca00(ASStringNode_142057240* node);

struct ASStringNode_142057240 {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct Ptr_142057240 {
    ASStringNode_142057240* pObject;
    __forceinline Ptr_142057240() {}
    __forceinline Ptr_142057240(ASStringNode_142057240* p) {
        if (p) { ++p->refCount; }
        pObject = p;
    }
    __forceinline Ptr_142057240(const Ptr_142057240& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr_142057240() {
        ASStringNode_142057240* p = pObject;
        if (p && --p->refCount == 0) {
            FUN_1421aca00(p);
        }
    }
    __forceinline Ptr_142057240& operator=(const Ptr_142057240& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        ASStringNode_142057240* old = pObject;
        if (old && --old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr_142057240& operator=(ASStringNode_142057240* p) {
        if (p) { ++p->refCount; }
        ASStringNode_142057240* old = pObject;
        if (old && --old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pObject = p;
        return *this;
    }
};

struct NodeRef_142057240 {
    const Ptr_142057240* pFirst;
    const uint32_t* pSecond;
};
struct HashNode_142057240 {
    Ptr_142057240 First;
    uint32_t Second;
    __forceinline HashNode_142057240(const HashNode_142057240& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode_142057240(const NodeRef_142057240& o) : First(*o.pFirst), Second(*o.pSecond) {}
    __forceinline HashNode_142057240& operator=(const NodeRef_142057240& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
        return *this;
    }
};

struct Entry_142057240 {
    intptr_t NextInChain;
    HashNode_142057240 Value;

    __forceinline Entry_142057240(const Entry_142057240& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry_142057240(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_142057240 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142057240 {
    TableType_142057240* pTable;

    __forceinline Entry_142057240& E(uintptr_t index) {
        return *(((Entry_142057240*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const NodeRef_142057240& key, uintptr_t hashValue);
};

extern void FUN_1420ef470(HashSetBase_142057240* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142057240
void HashSetBase_142057240::add(void* pmemAddr, const NodeRef_142057240& key, uintptr_t hashValue) {
    if (pTable == 0) {
        FUN_1420ef470(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420ef470(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_142057240* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_142057240(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_142057240* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry_142057240(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask);
            for (;;) {
                Entry_142057240* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_142057240(*naturalEntry);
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
}   // namespace f4m_142057240

// @f4 0x142057420
namespace f4m_142057420 {
extern "C" {
void __fastcall FUN_1420ef5c0(void* self, void* pmemAddr, size_t newSize);
void __fastcall FUN_1421aca00(void* node);
}

namespace Scaleform {

struct ASStringNode_142057420 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_142057420 {
    ASStringNode_142057420* pNode;
    ASString_142057420(const ASString_142057420& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_142057420& o) {
        ASStringNode_142057420* n = o.pNode;
        n->RefCount++;
        ASStringNode_142057420* old = pNode;
        if (--old->RefCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = n;
    }
};

struct NodeRef_142057420 {
    const ASString_142057420* pFirst;
    void* const* pSecond;
};

struct HashNode_142057420 {
    ASString_142057420 First;
    void* Second;
    HashNode_142057420(const HashNode_142057420& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_142057420& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
    }
};

struct Entry_142057420 {
    intptr_t NextInChain;
    HashNode_142057420 Value;
    Entry_142057420(const Entry_142057420& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef_142057420& key) { Value = key; }
};

struct TableType_142057420 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142057420 Entries[1];
};

struct HashSetBase_142057420 {
    TableType_142057420* pTable;
    Entry_142057420& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_142057420& key, size_t hashValue);
};

// Inserts an ASString-keyed NodeRef into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142057420
void HashSetBase_142057420::add(void* pmemAddr, const NodeRef_142057420& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1420ef5c0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420ef5c0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142057420* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.pFirst->pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = *key.pSecond;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142057420* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142057420(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142057420* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142057420(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_142057420

// @f4 0x1420577a0
namespace f4m_1420577a0 {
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

namespace GFx { namespace AS3 {
namespace Abc { class MbiInd { public: int32_t v; }; }
namespace InstanceTraits {
class Traits : public RefCountBaseGC<0x148> {};
}
}}

typedef GFx::AS3::Abc::MbiInd KeyT;
typedef HashNode<KeyT, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits>, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<KeyT, 0x154>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420577a0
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
}   // namespace f4m_1420577a0

// @f4 0x142057960
namespace f4m_142057960 {
// CheckExpand for the string-node hash set.
void FUN_142083410(void* aSet, void* aMem);

// Scaleform::GFx::ASStringNode layout used by the hash table.
struct ASStringNode  // src: PDB 1.10.155
{
    char pad[0x18];
    int RefCount;            // 0x18
    unsigned int HashFlags;  // 0x1c
};

struct StringNodePtr  // src: PDB 1.10.155
{
    ASStringNode* pObject;  // 0x00
};

struct HashEntry  // src: PDB 1.10.155
{
    long long Next;          // 0x00 - chain link, -2 empty, -1 end
    ASStringNode* pObject;   // 0x08
};

struct HashSetTable  // src: PDB 1.10.155
{
    long long EntryCount;    // 0x00
    long long SizeMask;      // 0x08
    HashEntry Entries[1];    // 0x10
};

struct StringNodeHashSet  // src: PDB 1.10.155
{
    HashSetTable* pTable;    // 0x00
};

// Releases a string node when its reference count reaches zero.
void FUN_1421aca00(ASStringNode* aNode);

// Scaleform::HashSetBase<...>::add<Scaleform::Ptr<ASStringNode> >  // src: PDB 1.10.155
void FUN_142057960(StringNodeHashSet* aSet, void* aMem, const StringNodePtr* aKey, unsigned __int64 aHash)
{
    StringNodeHashSet*& setRef = aSet;
    HashSetTable*& pTable = aSet->pTable;
    FUN_142083410(setRef, aMem);

    aHash = pTable->SizeMask & aHash;
    ++pTable->EntryCount;

    HashEntry* entry = &pTable->Entries[aHash];
    long long oldLink = entry->Next;
    pTable = aSet->pTable;

    if (oldLink == -2)
    {
        entry->Next = -1;
        if (aKey->pObject)
            ++aKey->pObject->RefCount;
        ASStringNode*& slot = entry->pObject;
        slot = aKey->pObject;
    }
    else
    {
        unsigned long long probe = aHash;
        long long sizeMask = pTable->SizeMask;
        do
        {
            probe = sizeMask & (probe + 1);
        } while (pTable->Entries[probe].Next != -2);

        long long home = (unsigned int)entry->pObject->HashFlags & sizeMask;
        HashEntry* freeEntry = &pTable->Entries[probe];
        if (home == (long long)aHash)
        {
            if (freeEntry)
            {
                freeEntry->Next = oldLink;
                if (entry->pObject)
                    ++entry->pObject->RefCount;
                freeEntry->pObject = entry->pObject;
            }
            if (aKey->pObject)
                ++aKey->pObject->RefCount;
            ASStringNode* oldNode = entry->pObject;
            if (oldNode)
            {
                if (--oldNode->RefCount == 0)
                    FUN_1421aca00(oldNode);
            }
            ASStringNode*& slot = entry->pObject;
            slot = aKey->pObject;
            entry->Next = probe;
        }
        else
        {
            HashEntry* chain = &pTable->Entries[home];
            while (chain->Next != (long long)aHash)
                chain = &pTable->Entries[chain->Next];
            if (freeEntry)
            {
                freeEntry->Next = oldLink;
                if (entry->pObject)
                    ++entry->pObject->RefCount;
                freeEntry->pObject = entry->pObject;
            }
            chain->Next = probe;
            ASStringNode*& oldNode = entry->pObject;
            if (aKey->pObject)
                ++aKey->pObject->RefCount;
            if (oldNode)
            {
                ASStringNode* releasing = oldNode;
                if (--oldNode->RefCount == 0)
                    FUN_1421aca00(releasing);
            }
            ASStringNode*& slot = entry->pObject;
            slot = aKey->pObject;
            entry->Next = -1;
        }
    }
}
}   // namespace f4m_142057960

// @f4 0x142057ae0
namespace f4m_142057ae0 {
namespace Scaleform {

struct GASRefCountBase {
    void* __vftable;    // 0x00
    char pad_0[0x18];
    uint32_t RefCount;  // 0x20
};

template <typename T>
struct SPtr {
    T* pObject;
};

struct TableType {
    uint64_t EntryCount;   // 0x00
    uint64_t SizeMask;     // 0x08
};

struct HashSetGAS {
    TableType* pTable;     // 0x00
};

}  // namespace Scaleform

extern "C" void FUN_142083460(void* thisPtr, void* pmemAddr);
extern "C" void FUN_142071450(Scaleform::SPtr<Scaleform::GASRefCountBase>* dest,
                              const Scaleform::SPtr<Scaleform::GASRefCountBase>* src);

// src: PDB 1.10.155
// Scaleform::HashSetBase<...>::add (instantiation for SPtr<GASRefCountBase>)
// An entry is 24 bytes: {next (-2 empty, -1 chain end, else bucket), hash, value}.
void FUN_142057ae0(Scaleform::HashSetGAS* self, void* pmemAddr, const Scaleform::SPtr<Scaleform::GASRefCountBase>* key, uint64_t hashValue)
{
    using namespace Scaleform;

    FUN_142083460(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;

    TableType* pTable = self->pTable;
    uint64_t v9 = *(&pTable[1].EntryCount + 3 * hashValue);
    uint64_t* v10 = &pTable[1].EntryCount + 3 * hashValue;

    if (v9 == (uint64_t)-2) {
        v10[0] = (uint64_t)-1;
        GASRefCountBase* pObject = key->pObject;
        v10[2] = (uint64_t)pObject;
        if (pObject != nullptr)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    } else {
        uint64_t v12 = hashValue;
        do
            v12 = pTable->SizeMask & (v12 + 1);
        while (*(&pTable[1].EntryCount + 3 * v12) != (uint64_t)-2);

        uint64_t* v13 = &pTable[v12 + 1].EntryCount + v12;
        uint64_t v14 = v10[1];
        if (v14 == hashValue) {
            if (v13 != nullptr) {
                v13[0] = v9;
                v13[1] = v10[1];
                GASRefCountBase* v15 = (GASRefCountBase*)v10[2];
                v13[2] = (uint64_t)v15;
                if (v15 != nullptr)
                    v15->RefCount = (v15->RefCount + 1) & 0x8FBFFFFF;
            }
            FUN_142071450((SPtr<GASRefCountBase>*)&v10[2], key);
            v10[0] = v12;
        } else {
            uint64_t* i = &pTable[v14 + 1].EntryCount + v14;
            while (*i != hashValue)
                i = &pTable[*i + 1].EntryCount + *i;
            if (v13 != nullptr) {
                v13[0] = v9;
                v13[1] = v10[1];
                GASRefCountBase* v20 = (GASRefCountBase*)v10[2];
                v13[2] = (uint64_t)v20;
                if (v20 != nullptr)
                    v20->RefCount = (v20->RefCount + 1) & 0x8FBFFFFF;
            }
            i[0] = v12;
            FUN_142071450((SPtr<GASRefCountBase>*)&v10[2], key);
            v10[0] = (uint64_t)-1;
        }
    }

    v10[1] = hashValue;
}
}   // namespace f4m_142057ae0

// @f4 0x142057c50
namespace f4m_142057c50 {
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

extern void FUN_142071530(GCPtr* self, const GCPtr* src);   // GCPtr::operator=

struct GCValue : public GCPtr {
    GCValue(const GCPtr& src) : GCPtr(src) {}
    void operator=(const GCPtr& src) { FUN_142071530(this, &src); }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    GCValue Value;

    HashEntry(const GCPtr& key, int64_t next) : NextInChain(next), Value(key) {}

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

extern void FUN_1420efd40(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void FUN_142057c50(HashSet* self, void* pmemAddr, const GCPtr& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        FUN_1420efd40(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        FUN_1420efd40(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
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
}   // namespace f4m_142057c50

// @f4 0x142057df0
namespace f4m_142057df0 {
// Reference-counted script object; the count lives at +0x18.
struct CountedObject {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    int32_t refCount;

    void FUN_1421aca00();
};

// Non-null strong reference to a counted object.
struct ObjectRef {
    CountedObject* object;

    ObjectRef(const ObjectRef& other) : object(other.object) { ++object->refCount; }
    ObjectRef& operator=(const ObjectRef& other)
    {
        CountedObject* incoming = other.object;
        ++incoming->refCount;
        CountedObject* current = object;
        if (--current->refCount == 0)
            current->FUN_1421aca00();
        object = incoming;
        return *this;
    }
};

// Open-addressing hash entry with a cached hash; next == -2 marks a free slot, -1 ends a chain.
struct HashEntry {
    int64_t next;
    uint64_t hashValue;
    ObjectRef value;

    HashEntry(const ObjectRef& key, int64_t nextInChain) : next(nextInChain), value(key) {}
    bool IsEmpty() const { return next == -2; }
};

struct HashTable {
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct HashSet {
    HashTable* table;

    HashEntry& GetEntry(uint64_t index) { return reinterpret_cast<HashEntry*>(table + 1)[index]; }
    void FUN_1420efee0(void* heap, uint64_t newSize);
    void FUN_142057df0(void* heap, const ObjectRef& key, uint64_t hashValue);
};

// Inserts a key, growing the table past 80% load and relinking the collision chain it lands in.
void HashSet::FUN_142057df0(void* heap, const ObjectRef& key, uint64_t hashValue)
{
    if (table == 0)
        FUN_1420efee0(heap, 8);
    else if (table->entryCount * 5 > (table->sizeMask + 1) * 4)
        FUN_1420efee0(heap, (table->sizeMask + 1) * 2);

    hashValue &= table->sizeMask;
    table->entryCount++;

    int64_t index = hashValue;
    HashEntry* natural = &GetEntry(index);
    if (natural->IsEmpty()) {
        new (natural) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & table->sizeMask;
        } while (!GetEntry(blankIndex).IsEmpty());
        HashEntry* blank = &GetEntry(blankIndex);

        if (natural->hashValue == static_cast<uint64_t>(index)) {
            new (blank) HashEntry(*natural);
            natural->value = key;
            natural->next = blankIndex;
        } else {
            int64_t collided = natural->hashValue;
            for (;;) {
                HashEntry* entry = &GetEntry(collided);
                if (entry->next == index) {
                    new (blank) HashEntry(*natural);
                    entry->next = blankIndex;
                    break;
                }
                collided = entry->next;
            }
            natural->value = key;
            natural->next = -1;
        }
    }
    natural->hashValue = hashValue;
}
}   // namespace f4m_142057df0

// @f4 0x142057f80
namespace f4m_142057f80 {
// Scaleform HashSetBase<HashNode<uint32_t, V>, FixedSizeHash<uint32_t>, ...>::findIndex (cached-hash entries).

typedef uint64_t UPInt_142057f80;
typedef int64_t SPInt_142057f80;

inline UPInt_142057f80 SDBM_Hash_142057f80(const void* dataIn, UPInt_142057f80 size, UPInt_142057f80 seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt_142057f80 h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt_142057f80)data[size];
    }
    return h;
}

struct ASString_142057f80 { void* pNode; };

struct FixedSizeHash_142057f80
{
    UPInt_142057f80 operator()(const ASString_142057f80& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(ASString_142057f80);
        return SDBM_Hash_142057f80(p, size);
    }
};

struct Node_142057f80
{
    ASString_142057f80 first;

    bool operator==(const ASString_142057f80& key) const { return first.pNode == key.pNode; }
};

struct Entry_142057f80
{
    UPInt_142057f80 nextInChain;    // 0x00: -2 when the slot is empty, -1 at the end of a chain
    UPInt_142057f80 hashValue;      // 0x08
    Node_142057f80 value;           // 0x10

    bool IsEmpty() const { return nextInChain == (UPInt_142057f80)-2; }
    UPInt_142057f80 GetCachedHash(UPInt_142057f80 maskValue) const { return hashValue; }
};

struct TableType_142057f80
{
    UPInt_142057f80 entryCount;
    UPInt_142057f80 sizeMask;
};

struct HashSet_142057f80
{
    TableType_142057f80* table;

    const Entry_142057f80& E(UPInt_142057f80 index) const
    {
        return ((const Entry_142057f80*)(table + 1))[index];
    }

    SPInt_142057f80 FindIndexCore(const ASString_142057f80& key, UPInt_142057f80 hashValue) const
    {
        UPInt_142057f80 index = hashValue;
        const Entry_142057f80* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(table->sizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(table->sizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt_142057f80)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt_142057f80 FUN_142057f80(const ASString_142057f80& key) const;
};

SPInt_142057f80 HashSet_142057f80::FUN_142057f80(const ASString_142057f80& key) const
{
    if (!table)
        return -1;
    UPInt_142057f80 hashValue = FixedSizeHash_142057f80()(key) & table->sizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace f4m_142057f80
