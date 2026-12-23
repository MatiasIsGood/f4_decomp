#include <stddef.h>
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
    void FUN_141b0f2e0(void* block, bool aligned);
    void FUN_141b0f450(unsigned* state);
};
extern SpellMemory DAT_1438cc980;
extern unsigned DAT_1438cce00;
static SpellMemory& spellMemory() {
    if (DAT_1438cce00 != 2)
        DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    return DAT_1438cc980;
}
void* AllocateDefaultAlignedBytes(size_t auiBytes);
void* operator new[](size_t auiBytes);
struct SpellListData {
    SpellItem** spells;
    TESLevSpell** leveled;
    TESShout** shouts;
    unsigned count, leveledCount, shoutCount;
    SpellListData() : spells(0), leveled(0), shouts(0), count(0), leveledCount(0), shoutCount(0) {}
    static void* operator new(size_t size) {
        return AllocateDefaultAlignedBytes(size);
    }
};
class TESSpellList {
public:
    void* vtable;
    SpellListData* pSpellData;
    bool AddSpell(TESLevSpell* apSpellIn);
};
class TESActorBase {
public:
    char pad[0xe8];
    TESSpellList spellList;
};
class Actor {
public:
    TESActorBase* GetActorBase() const;
};
extern Actor* DAT_145aa4388;
static inline TESSpellList* GetPlayerSpellList() {
    TESActorBase* base = DAT_145aa4388->GetActorBase();
    return base ? &base->spellList : 0;
}

// src: PC_PDB_2019 0x1401674b0
bool TESSpellList::AddSpell(TESLevSpell* apSpellIn) {
    if (apSpellIn) {
        bool found = false;
        if (pSpellData) {
            for (unsigned i = 0; i < pSpellData->leveledCount; ++i) {
                if (pSpellData->leveled[i] == apSpellIn) {
                    found = true;
                    i = pSpellData->leveledCount;
                }
            }
        }
        if (found || this == GetPlayerSpellList())
            return false;
        if (!pSpellData)
            pSpellData = new SpellListData();
        TESLevSpell** slots = new TESLevSpell*[pSpellData->leveledCount + 1];
        for (unsigned i = 0; i < pSpellData->leveledCount; ++i)
            slots[i] = pSpellData->leveled[i];
        slots[pSpellData->leveledCount] = apSpellIn;
        TESLevSpell** old = pSpellData->leveled;
        spellMemory().FUN_141b0f2e0(old, false);
        pSpellData->leveled = slots;
        ++pSpellData->leveledCount;
        return true;
    }
    return false;
}
