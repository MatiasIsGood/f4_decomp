// src/f4staging/f4blk_140340000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140348370
namespace f4m_140348370 {
struct Cls_140348370 {
    uint64_t unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" bool FUN_140348370(const Cls_140348370* self, const Cls_140348370* other)
{
    if (self->unk08 == other->unk08 &&
        self->unk0c == other->unk0c &&
        self->unk10 == other->unk10 &&
        self->unk14 == other->unk14 &&
        self->unk18 == other->unk18 &&
        self->unk1c == other->unk1c &&
        self->unk20 == other->unk20 &&
        self->unk2c == other->unk2c &&
        self->unk00 == other->unk00 &&
        self->unk28 == other->unk28 &&
        self->unk24 == other->unk24)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140348370

// @f4 0x140348cd0
namespace f4m_140348cd0 {
class ActorValueInfo;
class BGSAimModel;
class BGSBlockBashData;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSKeywordForm;
class BGSSoundDescriptorForm;
class BGSZoomData;
class SpellItem;
class TESAmmo;
class TESLevItem;
class EnchantmentItem;
class BGSMaterialSwap;
class TESForm;
struct BGSTypedFormValuePair { union SharedVal; };
template<class First, class Second> struct BSTTuple;
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray;

struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    unsigned referenceCount;
};
class TESObjectWEAP {
public:
    struct RangedData {
        bool FUN_140348370(const RangedData& rhs) const;
    };
    struct InstanceData : TBO_InstanceData {
        BGSSoundDescriptorForm* attackSound;
        BGSSoundDescriptorForm* attackSound2D;
        BGSSoundDescriptorForm* attackLoop;
        BGSSoundDescriptorForm* attackFailSound;
        BGSSoundDescriptorForm* idleSound;
        BGSSoundDescriptorForm* equipSound;
        BGSSoundDescriptorForm* unEquipSound;
        BGSSoundDescriptorForm* fastEquipSound;
        BGSBlockBashData* blockBashData;
        BGSImpactDataSet* impactDataSet;
        TESLevItem* npcAddAmmoList;
        TESAmmo* ammo;
        BGSEquipSlot* equipSlot;
        SpellItem* effect;
        BGSKeywordForm* keywords;
        BGSAimModel* aimModel;
        BGSZoomData* zoomData;
        RangedData* rangedData;
        BSTArray<EnchantmentItem*>* enchantments;
        BSTArray<BGSMaterialSwap*>* materialSwaps;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* damageTypes;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* actorValues;
        float attackSeconds;
        float reloadSpeed;
        float speed;
        float reach;
        float minRange;
        float maxRange;
        float attackDelaySec;
        float damageToWeaponMult;
        float outOfRangeDamageMult;
        float secondaryDamage;
        float criticalChargeBonus;
        float weight;
        float soundLevelMult;
        float attackActionPointCost;
        float fullPowerSeconds;
        float minPowerPerShot;
        float colorRemappingIndex;
        float criticalDamageMult;
        int32_t staggerValue;
        uint32_t value;
        uint32_t flags;
        int32_t soundLevel;
        int32_t hitBehavior;
        ActorValueInfo* skill;
        ActorValueInfo* resistance;
        uint16_t ammoCapacity;
        uint16_t attackDamage;
        uint16_t rank;
        int8_t accuracyBonus;
        uint8_t type;
        bool operator==(const InstanceData& rhs) const;
    };
};

// src: RTTI and modding community, TESObjectWEAP::InstanceData fields
bool TESObjectWEAP::InstanceData::operator==(const InstanceData& rhs) const {
    return attackSound == rhs.attackSound &&
           attackSound2D == rhs.attackSound2D &&
           attackLoop == rhs.attackLoop &&
           attackFailSound == rhs.attackFailSound &&
           idleSound == rhs.idleSound &&
           equipSound == rhs.equipSound &&
           unEquipSound == rhs.unEquipSound &&
           fastEquipSound == rhs.fastEquipSound &&
           blockBashData == rhs.blockBashData &&
           impactDataSet == rhs.impactDataSet &&
           npcAddAmmoList == rhs.npcAddAmmoList &&
           ammo == rhs.ammo &&
           equipSlot == rhs.equipSlot &&
           effect == rhs.effect &&
           keywords == rhs.keywords &&
           aimModel == rhs.aimModel &&
           zoomData == rhs.zoomData &&
           attackSeconds == rhs.attackSeconds &&
           reloadSpeed == rhs.reloadSpeed &&
           speed == rhs.speed &&
           reach == rhs.reach &&
           minRange == rhs.minRange &&
           maxRange == rhs.maxRange &&
           attackDelaySec == rhs.attackDelaySec &&
           damageToWeaponMult == rhs.damageToWeaponMult &&
           outOfRangeDamageMult == rhs.outOfRangeDamageMult &&
           secondaryDamage == rhs.secondaryDamage &&
           criticalChargeBonus == rhs.criticalChargeBonus &&
           weight == rhs.weight &&
           soundLevelMult == rhs.soundLevelMult &&
           accuracyBonus == rhs.accuracyBonus &&
           attackActionPointCost == rhs.attackActionPointCost &&
           fullPowerSeconds == rhs.fullPowerSeconds &&
           minPowerPerShot == rhs.minPowerPerShot &&
           value == rhs.value &&
           flags == rhs.flags &&
           soundLevel == rhs.soundLevel &&
           hitBehavior == rhs.hitBehavior &&
           skill == rhs.skill &&
           resistance == rhs.resistance &&
           ammoCapacity == rhs.ammoCapacity &&
           criticalDamageMult == rhs.criticalDamageMult &&
           attackDamage == rhs.attackDamage &&
           rank == rhs.rank &&
           type == rhs.type &&
           staggerValue == rhs.staggerValue &&
           colorRemappingIndex == rhs.colorRemappingIndex &&
           ((!rangedData && !rhs.rangedData) ||
            (rangedData && rhs.rangedData && rangedData->FUN_140348370(*rhs.rangedData)));
}
}   // namespace f4m_140348cd0
