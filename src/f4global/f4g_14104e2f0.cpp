#include "f4_common.h"

// MemoryManager singleton and its init-state flags.
extern uint8_t DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(void* memoryManager, int32_t* flags);
void* FUN_141b0efd0(void* memoryManager, uint64_t size, uint32_t alignment, bool flag);
void FUN_14104da80(void* dest, const void* src);

// The engine's allocation path behind the item's operator new.
inline void* operator new(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}
inline void operator delete(void*) {}

// src: RTTI.
struct __declspec(novtable) CombatInventoryItem {
    virtual void Unk00() {}

    uint8_t unk08[0x30];

    CombatInventoryItem() {}
    CombatInventoryItem(const CombatInventoryItem& other) {
        FUN_14104da80(this, &other);
    }
};

struct CombatInventoryItemMelee : CombatInventoryItem {
    uint32_t unk38;

    virtual void Unk00() {}
};

CombatInventoryItemMelee* FUN_14104e2f0(CombatInventoryItemMelee* other) {
    return new CombatInventoryItemMelee(*other);
}
