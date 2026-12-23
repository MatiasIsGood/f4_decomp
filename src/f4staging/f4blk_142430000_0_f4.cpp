// src/f4staging/f4blk_142430000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142430f20
namespace f4m_142430f20 {
struct RefBase_142430f20 {
    virtual void v0();
    virtual void AddRef();
    virtual void Release();
};

struct VGS_142430f20 {
    uint8_t unk00[0x10];
    RefBase_142430f20 refBase;
    __forceinline void AddRef() { refBase.AddRef(); }
    __forceinline void Release() { refBase.Release(); }
};

struct Ptr_142430f20 {
    VGS_142430f20* pObject;
    __forceinline Ptr_142430f20() {}
    __forceinline Ptr_142430f20(VGS_142430f20* p) {
        if (p) { p->AddRef(); }
        pObject = p;
    }
    __forceinline Ptr_142430f20(const Ptr_142430f20& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        pObject = o.pObject;
    }
    __forceinline ~Ptr_142430f20() {
        if (pObject) { pObject->Release(); }
    }
    __forceinline Ptr_142430f20& operator=(const Ptr_142430f20& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr_142430f20& operator=(VGS_142430f20* p) {
        if (p) { p->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = p;
        return *this;
    }
};

struct Entry_142430f20;
extern void FUN_142431530(Entry_142430f20* dst, const Entry_142430f20& src);

struct Entry_142430f20 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Ptr_142430f20 Value;

    __forceinline Entry_142430f20(const Entry_142430f20& e) {
        FUN_142431530(this, e);
    }
    __forceinline Entry_142430f20(const Ptr_142430f20& v, intptr_t next) : NextInChain(next), Value(v) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetCachedHash(uintptr_t h) { CachedHash = h; }
};

struct TableType_142430f20 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142430f20 {
    TableType_142430f20* pTable;

    __forceinline Entry_142430f20& E(uintptr_t index) {
        return *(((Entry_142430f20*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, VGS_142430f20* const& key, uintptr_t hashValue);
};

extern void FUN_14243a600(HashSetBase_142430f20* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142430f20
void HashSetBase_142430f20::add(void* pmemAddr, VGS_142430f20* const& key, uintptr_t hashValue) {
    if (pTable == 0) {
        FUN_14243a600(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_14243a600(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_142430f20* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_142430f20(Ptr_142430f20(key), -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_142430f20* blankEntry = &E((uintptr_t)blankIndex);
        if (naturalEntry->CachedHash == (uintptr_t)index) {
            new (blankEntry) Entry_142430f20(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)naturalEntry->CachedHash;
            for (;;) {
                Entry_142430f20* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_142430f20(*naturalEntry);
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
}   // namespace f4m_142430f20
