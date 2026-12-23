// src/f4staging/f4blk_142050000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420575e0
namespace f4m_1420575e0 {
struct ASStringNode_1420575e0;
extern void FUN_1421aca00(ASStringNode_1420575e0* node);

struct ASStringNode_1420575e0 {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct ASString_1420575e0 {
    ASStringNode_1420575e0* pNode;
    __forceinline ASString_1420575e0() {}
    __forceinline ASString_1420575e0& operator=(const ASString_1420575e0& o) {
        ASStringNode_1420575e0* n = o.pNode;
        ++n->refCount;
        ASStringNode_1420575e0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = n;
        return *this;
    }
};

struct Value_1420575e0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    void* p1;
    void* p2;
};

extern void FUN_142080fd0(Value_1420575e0* dst, const Value_1420575e0& src);

struct NodeRef_1420575e0 {
    const ASString_1420575e0* pFirst;
    const Value_1420575e0* pSecond;
};

struct HashNode_1420575e0;
extern void FUN_14205b2b0(HashNode_1420575e0* dst, const NodeRef_1420575e0& src);
extern void FUN_14205b220(HashNode_1420575e0* dst, const HashNode_1420575e0& src);

struct HashNode_1420575e0 {
    ASString_1420575e0 First;
    Value_1420575e0 Second;

    __forceinline HashNode_1420575e0(const NodeRef_1420575e0& r) {
        FUN_14205b2b0(this, r);
    }
    __forceinline HashNode_1420575e0(const HashNode_1420575e0& o) {
        FUN_14205b220(this, o);
    }
    __forceinline HashNode_1420575e0& operator=(const NodeRef_1420575e0& r) {
        First = *r.pFirst;
        FUN_142080fd0(&Second, *r.pSecond);
        return *this;
    }
};

struct Entry_1420575e0 {
    intptr_t NextInChain;
    HashNode_1420575e0 Value;

    __forceinline Entry_1420575e0(const Entry_1420575e0& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline Entry_1420575e0(const NodeRef_1420575e0& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_1420575e0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_1420575e0 {
    TableType_1420575e0* pTable;

    __forceinline Entry_1420575e0& E(uintptr_t index) {
        return *(((Entry_1420575e0*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const NodeRef_1420575e0& key, uintptr_t hashValue);
};

extern void FUN_1420ef710(HashSetBase_1420575e0* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x1420575e0
void HashSetBase_1420575e0::add(void* pmemAddr, const NodeRef_1420575e0& key, uintptr_t hashValue) {
    if (pTable == 0) {
        FUN_1420ef710(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1420ef710(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_1420575e0* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        naturalEntry->NextInChain = -1;
        FUN_14205b2b0(&naturalEntry->Value, key);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_1420575e0* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->Value.First.pNode->hashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry_1420575e0(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.First.pNode->hashFlags & pTable->SizeMask);
            for (;;) {
                Entry_1420575e0* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_1420575e0(*naturalEntry);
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
}   // namespace f4m_1420575e0
