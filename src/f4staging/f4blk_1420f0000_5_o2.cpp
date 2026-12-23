// src/f4staging/f4blk_1420f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420f59b0
namespace f4m_1420f59b0 {
extern "C" {
void FUN_14210ebf0(void* p);
void FUN_14210ec90(void* p);
void FUN_1420f5bf0(void* self, void* pmemAddr, void* const& key, uint64_t hash);
}
struct PtrFont_1420f59b0 {
    void* pObject;
    PtrFont_1420f59b0(void* p) { if (p) FUN_14210ebf0(p); pObject = p; }
    ~PtrFont_1420f59b0() { if (pObject) FUN_14210ec90(pObject); }
};
struct Entry_1420f59b0 {
    int64_t nextInChain;
    uint64_t cachedHash;
    void* value;
};
struct Table_1420f59b0 { uint64_t entryCount; uint64_t sizeMask; Entry_1420f59b0 entries[1]; };
static inline uint64_t FixedHash8_1420f59b0(const PtrFont_1420f59b0& key) {
    const uint8_t* p = reinterpret_cast<const uint8_t*>(&key);
    uint64_t size = 8;
    uint64_t h = 5381;
    while (size) {
        --size;
        h = ((h << 16) + (h << 6) - h) + p[size];
    }
    return h;
}
struct HashSet_1420f59b0 {
    Table_1420f59b0* pTable;
    int64_t FindIndexCore(void* const& key, uint64_t hashValue) const {
        if (!pTable) return -1;
        int64_t index = static_cast<int64_t>(hashValue);
        const Entry_1420f59b0* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value == key) return index;
            index = e->nextInChain;
            if (index == -1) break;
            e = &pTable->entries[index];
        }
        return -1;
    }
    void Set(void* pmemAddr, void* const& key);
};
// src: PC_PDB_2019 0x1420f59b0
void HashSet_1420f59b0::Set(void* pmemAddr, void* const& key) {
    uint64_t hashValue = FixedHash8_1420f59b0(PtrFont_1420f59b0(key));
    if (pTable != 0) {
        int64_t index = FindIndexCore(key, hashValue & pTable->sizeMask);
        if (index >= 0) {
            void* k = key;
            Entry_1420f59b0& e = pTable->entries[index];
            if (k) FUN_14210ebf0(k);
            if (e.value) FUN_14210ec90(e.value);
            e.value = k;
            return;
        }
    }
    FUN_1420f5bf0(this, pmemAddr, key, hashValue);
}
}   // namespace f4m_1420f59b0

// @f4 0x1420f5ad0
namespace f4m_1420f5ad0 {
namespace Scaleform {

// src: PC_PDB_2019 0x14210ebf0 (AddRef/Release)
class RefCountImpl
{
public:
    void AddRef();
    void Release();
    virtual ~RefCountImpl();

private:
    int RefCount;
};

template <class T>
class Ptr
{
public:
    T* pObject;
};

template <class T, int N>
struct AllocatorGH
{
};

namespace GFx {

class State : public RefCountImpl
{
public:
    enum StateType
    {
        State_None = 0
    };

    StateType SType;  // src: reasoned (read at offset 0x10)
};

class StateBagImpl
{
public:
    struct StatePtr
    {
        Ptr<State> pState;
    };

    struct StatePtrHashOp
    {
        unsigned __int64 operator()(const StatePtr& key) const
        {
            return key.pState.pObject->SType;
        }
    };
};

}  // namespace GFx

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    unsigned __int64 NextIndex;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 Size;
        unsigned __int64 SizeMask;
        Entry Entries[1];
    };

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

private:
    template <class CRef>
    __int64 findIndexCore(const CRef& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

// src: PC_PDB_2019 0x1420f5ad0
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class CRef>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Set(void* pmemAddr, const CRef& key)
{
    GFx::State* pObject = key.pState.pObject;
    TableType* pTable = this->pTable;
    unsigned __int64 hashValue = HashF()(key);
    __int64 index;

    if (pTable != nullptr && (index = findIndexCore(key, hashValue & pTable->SizeMask)) >= 0)
    {
        Entry* pentry = &pTable->Entries[index];
        if (pObject != nullptr)
            pObject->AddRef();
        if (pentry->Value.pState.pObject != nullptr)
            pentry->Value.pState.pObject->Release();
        pentry->Value.pState.pObject = key.pState.pObject;
    }
    else
        add(pmemAddr, key, hashValue);
}

typedef HashSetBase<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp,
                    GFx::StateBagImpl::StatePtrHashOp, AllocatorGH<GFx::StateBagImpl::StatePtr, 2>,
                    HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp> >
    StatePtrHashSet;

template void StatePtrHashSet::Set<GFx::StateBagImpl::StatePtr>(void*, const GFx::StateBagImpl::StatePtr&);

}  // namespace Scaleform
}   // namespace f4m_1420f5ad0

// @f4 0x1420f5b70
namespace f4m_1420f5b70 {
extern "C" void FUN_14210ecb0(void* self);

struct Cls_1420f5b70 {
    void* ptr;
};

struct RefCounted_1420f5b70 {
    uint8_t unk00[8];
    long refCount;
};

extern "C" void FUN_1420f5b70(Cls_1420f5b70* self, Cls_1420f5b70* other)
{
    void* rax = self->ptr;
    if (rax != nullptr) {
        ++static_cast<RefCounted_1420f5b70*>(rax)->refCount;
    }
    void* rax2 = other->ptr;
    void* rbx = self->ptr;
    if (rax2 != nullptr) {
        ++static_cast<RefCounted_1420f5b70*>(rax2)->refCount;
    }
    void* rcx = self->ptr;
    if (rcx != nullptr) {
        FUN_14210ecb0(rcx);
    }
    self->ptr = other->ptr;
    if (rbx != nullptr) {
        ++static_cast<RefCounted_1420f5b70*>(rbx)->refCount;
    }
    void* rcx2 = other->ptr;
    if (rcx2 != nullptr) {
        FUN_14210ecb0(rcx2);
    }
    other->ptr = rbx;
    if (rbx != nullptr) {
        FUN_14210ecb0(rbx);
    }
}
}   // namespace f4m_1420f5b70
