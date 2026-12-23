#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AIProcess.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <type_traits>

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

class Actor;
class SpellItem;
typedef BSSimpleList<SpellItem*> SpellList;

// src: PC_PDB_2019 0x14031eb20
class TESLevSpell {
public:
    SpellList* GetLeveledSpells(Actor* actor);
};

// src: modding community (actor base spell-list storage)
struct SpellListData {
    SpellItem** spells;
    TESLevSpell** leveledSpells;
    class TESShout** shouts;
    unsigned int spellCount;
    unsigned int leveledSpellCount;
};

class TESActorBase {
public:
    // src: PC_PDB_2019 TESActorBase: TESSpellList is at 0xe8, and its pSpellData is at +8.
    std::aligned_storage<0xf0, 8>::type precedingComponents;
    SpellListData* pSpellData;

    TESLevSpell* GetLeveledSpell(size_t index) const
    {
        return pSpellData && static_cast<unsigned int>(index) < pSpellData->leveledSpellCount
                   ? pSpellData->leveledSpells[index]
                   : 0;
    }
};

struct HighProcessData {
    // src: PC_PDB_2019 HighProcessData: pLeveledSpellList is at 0x480.
    std::aligned_storage<0x480, 8>::type precedingProcessData;
    SpellList* pLeveledSpellList;
};

// src: modding community (spell type values)
enum SpellType {
    Disease = 1,
    Ability = 4
};

class SpellItem : public TESForm {
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual SpellType GetSpellType() const; // src: modding community
};

TESActorBase* FUN_140d702a0(const Actor* actor);
void FUN_14031f430(SpellList* list);

// src: PC_PDB_2019 0x140e44500 (AIProcess::GetLeveledSpells)
SpellList* FUN_140e44500(AIProcess* process, Actor* apActor, bool abIncludeDiseases)
{
    if (!process->pHigh || !apActor || !FUN_140d702a0(apActor))
        return 0;

    if (!process->pHigh->pLeveledSpellList) {
        for (size_t index = 0;
             TESLevSpell* leveled = FUN_140d702a0(apActor)->GetLeveledSpell(index);
             index = static_cast<unsigned int>(index + 1)) {
            SpellList* node = leveled->GetLeveledSpells(apActor);
            SpellList* spells = node;
            if (spells) {
                do {
                    if (!node->m_pkNext && !node->m_item)
                        break;

                    SpellItem* spell = node->m_item;
                    if (spell && spell->GetSpellType() != Ability &&
                        (spell->GetSpellType() != Disease || abIncludeDiseases)) {
                        if (!process->pHigh->pLeveledSpellList) {
                            process->pHigh->pLeveledSpellList = new SpellList(nullptr);
                        }

                        process->pHigh->pLeveledSpellList->AddHead(spell, nullptr, nullptr);
                    }
                    node = node->m_pkNext;
                } while (node);

                while (spells->m_pkNext) {
                    SpellList* following = spells->m_pkNext->m_pkNext;
                    spells->m_pkNext->m_pkNext = 0;
                    SpellList* discard = spells->m_pkNext;
                    if (discard) {
                        FUN_14031f430(discard);
                        MemoryManager::Instance().Deallocate(discard, false);
                    }
                    spells->m_pkNext = following;
                }
                spells->m_item = 0;
                FUN_14031f430(spells);
                MemoryManager::Instance().Deallocate(spells, false);
            }
        }
    }
    return process->pHigh->pLeveledSpellList;
}


