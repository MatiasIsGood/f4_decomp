// src/f4staging/f4blk_141040000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141045050
namespace f4m_141045050 {
extern "C" float FUN_141044770(void* self, void* obj);
extern "C" float DAT_14371ea70;
extern "C" float DAT_142c48d68;

struct Cls_141045050 {
    uint8_t unk00[0x1bc];
    float unk1bc;
    uint8_t unk1c0[0x14];
    float unk1d4;
    uint8_t unk1d8[0x10];
    int16_t unk1e8;
};

struct Vtbl_141045050 {
    uint8_t unk00[0x30];
    float (*unk30)(void* self);
};

extern "C" bool FUN_141045050(Cls_141045050* self, void* obj)
{
    Vtbl_141045050* vtbl = *reinterpret_cast<Vtbl_141045050**>(obj);
    float xmm0 = vtbl->unk30(obj);
    if (xmm0 > 0.0f) {
        if (xmm0 < DAT_14371ea70) {
            int eax = self->unk1e8;
            eax = static_cast<unsigned int>(eax) >> 1;
            if ((static_cast<unsigned char>(eax) & 1) != 0) {
                xmm0 = FUN_141044770(self, obj);
            }
        }
        xmm0 += self->unk1bc;
    } else {
        xmm0 = DAT_142c48d68;
    }
    return xmm0 > self->unk1d4;
}
}   // namespace f4m_141045050

// @f4 0x1410451d0
namespace f4m_1410451d0 {
class Actor;
class ActorValueInfo;
class CombatController;
class ScrapHeap;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class CombatInventoryItemResource {
public:
    CombatInventoryItemResource() : actorValue(0), cost(0.0f) {}
    const ActorValueInfo* actorValue;
    float cost;
};

class CombatInventoryItem {
public:
    // The magic-item vtable binds slot 13 to the named GetResource override.
    bool GetResource(CombatController* controller, CombatInventoryItemResource& resource) const {
        typedef bool (*Query)(const CombatInventoryItem*, CombatController*, CombatInventoryItemResource&);
        const Query* table = *reinterpret_cast<const Query* const*>(this);
        return table[13](this, controller, resource);
    }
};

class CombatInventory {
public:
    CombatController* controller;
};

class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        const ActorValueInfo* actorValue;
        float initialValue;
        float remainingValue;
        float restoreRate;
    };

    ActorValueEntry& GetActorValueEntry(CombatInventoryItem* item, const ActorValueInfo* actorValue);
    bool CheckResourceUnused(CombatInventoryItem* item);

private:
    BSTArray<ActorValueEntry, BSScrapArrayAllocator> entries;
    Actor* actor;
    CombatInventory* inventory;
};

// src: PC_PDB_2019 0x1410451d0
bool CombatInventoryResourceManager::CheckResourceUnused(CombatInventoryItem* item)
{
    CombatInventoryItemResource resource;
    if (item->GetResource(inventory->controller, resource)) {
        ActorValueEntry& entry = GetActorValueEntry(item, resource.actorValue);
        if (entry.remainingValue == entry.initialValue)
            entry.remainingValue -= resource.cost;
        else
            return false;
    }
    return true;
}
}   // namespace f4m_1410451d0
