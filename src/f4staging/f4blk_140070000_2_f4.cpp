// src/f4staging/f4blk_140070000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140072d40
namespace f4m_140072d40 {
class ActorValueInfo;
namespace MagicSystem { enum CastingType { FireAndForget }; enum Delivery { Self }; }
class TESDataHandler;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern TESDataHandler *DAT_1458cf080;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, unsigned __int64, unsigned, bool);

class TESForm {
public:
    struct Table {
        void *base[0x3b];
        bool (*SetEditorID)(TESForm *, const char *);
        void *other[5];
        void (*SetFormID)(TESForm *, unsigned, bool);
    } *table;
};
class EffectSetting : public TESForm {
public:
    char baseData[0x68];
    unsigned flags;
    float baseCost;
    void *associatedItem;
    ActorValueInfo *associatedSkill, *resistVariable;
    char effectData[0x3c];
    float secondaryAVWeight;
    char archetypeData[8];
    ActorValueInfo *primaryAV;
    char artData[0x10];
    MagicSystem::CastingType castingType;
    MagicSystem::Delivery delivery;
    ActorValueInfo *secondaryAV;
    char remaining[0xb0];
    EffectSetting();
    static void *operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 0, false);
    }
};
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_14006f8f0(EffectSetting *, const char *);
extern void FUN_14006fc80(EffectSetting *, int);
extern bool FUN_14010e850(TESDataHandler *, TESForm *);
class EffectSettingCollection {
    static EffectSetting *CreateDefaultEffect(unsigned, const char *, const char *, ActorValueInfo *, float,
        ActorValueInfo *, ActorValueInfo *, float, unsigned, ActorValueInfo *, int, MagicSystem::CastingType, MagicSystem::Delivery);
};

// src: PC_PDB_2019 0x140072d40
EffectSetting *EffectSettingCollection::CreateDefaultEffect(unsigned aiFormID, const char *acEditorID,
    const char *apEffectName, ActorValueInfo *apAssociatedSkill, float afBaseCost,
    ActorValueInfo *apPrimaryAV, ActorValueInfo *apSecondaryAV, float afSecondaryAVWeight,
    unsigned aiFlags, ActorValueInfo *apResistVariable, int aiEffectArchetype,
    MagicSystem::CastingType aeCastingType, MagicSystem::Delivery aeDelivery) {
    if (FUN_140152c90(aiFormID))
        return 0;
    EffectSetting *effect = new EffectSetting;
    effect->table->SetFormID(effect, aiFormID, true);
    effect->table->SetEditorID(effect, acEditorID);
    effect->flags = aiFlags;
    FUN_14006f8f0(effect, apEffectName);
    effect->baseCost = afBaseCost;
    effect->primaryAV = apPrimaryAV;
    effect->secondaryAV = apSecondaryAV;
    effect->secondaryAVWeight = apSecondaryAV ? afSecondaryAVWeight : 0.0f;
    effect->associatedSkill = apAssociatedSkill;
    effect->resistVariable = apResistVariable;
    FUN_14006fc80(effect, aiEffectArchetype);
    effect->castingType = aeCastingType;
    effect->delivery = aeDelivery;
    FUN_14010e850(DAT_1458cf080, effect);
    return effect;
}
}   // namespace f4m_140072d40
