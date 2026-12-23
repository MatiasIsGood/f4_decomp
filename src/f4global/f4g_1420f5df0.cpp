#include "f4_common.h"
#include <new>

extern void FUN_14210ebf0(void* p);
extern void FUN_14210ec90(void* p);

struct StatePtr_1420f5df0 {
    void* pObject;
    __forceinline StatePtr_1420f5df0() {}
    __forceinline StatePtr_1420f5df0(const StatePtr_1420f5df0& o) {
        if (o.pObject) { FUN_14210ebf0(o.pObject); }
        pObject = o.pObject;
    }
    __forceinline StatePtr_1420f5df0& operator=(const StatePtr_1420f5df0& o) {
        if (o.pObject) { FUN_14210ebf0(o.pObject); }
        if (pObject) { FUN_14210ec90(pObject); }
        pObject = o.pObject;
        return *this;
    }
};

struct Entry_1420f5df0 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    StatePtr_1420f5df0 Value;

    __forceinline Entry_1420f5df0(const Entry_1420f5df0& e)
        : NextInChain(e.NextInChain), CachedHash(e.CachedHash), Value(e.Value) {}
    __forceinline Entry_1420f5df0(const StatePtr_1420f5df0& v, intptr_t next)
        : NextInChain(next), Value(v) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetCachedHash(uintptr_t h) { CachedHash = h; }
};

struct TableType_1420f5df0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_1420f5df0 {
    TableType_1420f5df0* pTable;

    __forceinline Entry_1420f5df0& E(uintptr_t index) {
        return *(((Entry_1420f5df0*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const StatePtr_1420f5df0& key, uintptr_t hashValue);
};

extern void FUN_14210cc50(HashSetBase_1420f5df0* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x1420f5df0
void HashSetBase_1420f5df0::add(void* pmemAddr, const StatePtr_1420f5df0& key, uintptr_t hashValue) {
    if (pTable == 0) {
        FUN_14210cc50(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_14210cc50(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_1420f5df0* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_1420f5df0(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_1420f5df0* blankEntry = &E((uintptr_t)blankIndex);
        if (naturalEntry->CachedHash == (uintptr_t)index) {
            new (blankEntry) Entry_1420f5df0(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)naturalEntry->CachedHash;
            for (;;) {
                Entry_1420f5df0* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_1420f5df0(*naturalEntry);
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
