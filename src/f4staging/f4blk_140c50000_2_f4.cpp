// src/f4staging/f4blk_140c50000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "havok_base.h"
#include <bitset>

// @f4 0x140c52c60
namespace f4m_140c52c60 {
class Actor;
class ActorMagicCaster;
class ActorValueInfo;
class EffectItem;
class MagicItemTraversalFunctor;
class MagicTarget;
class TESForm;
class TESObjectCELL;

namespace MagicSystem {
enum CastingSource : int;
enum CastingType { kConcentration = 2 };
enum Delivery { kAimed = 2 };
}

namespace BSContainer {
enum ForEachResult : int;
}

typedef void (*VirtualSlot)();

class MagicItem {
public:
    struct SkillUsageData {
        EffectItem* effect;
        const ActorValueInfo* skill;
        float magnitude;
        bool customSkillUse;
    };

    MagicSystem::CastingType GetCastingType() const { return vtable->GetCastingType(this); }
    MagicSystem::Delivery GetDelivery() const { return vtable->GetDelivery(this); }
    bool GetSkillUsageData(SkillUsageData& data) const { return vtable->GetSkillUsageData(this, data); }
    float GetChargeTime() const { return vtable->GetChargeTime(this); }
    void Traverse(MagicItemTraversalFunctor& functor) const;

private:
    struct VTable {
        VirtualSlot prefix[0x348 / 8];
        MagicSystem::CastingType (*GetCastingType)(const MagicItem*);
        VirtualSlot hasFixedDelivery;
        MagicSystem::Delivery (*GetDelivery)(const MagicItem*);
        VirtualSlot restBeforeSkillUsage[8];
        bool (*GetSkillUsageData)(const MagicItem*, SkillUsageData&);
        VirtualSlot restBeforeChargeTime[3];
        float (*GetChargeTime)(const MagicItem*);
    };
    const VTable* vtable;
};

class ActorValueOwner {
public:
    enum Modifier { kDamage = 2 };

    float GetActorValue(const ActorValueInfo& value) const { return vtable->GetActorValue(this, value); }
    void ModActorValue(Modifier modifier, const ActorValueInfo& value, float amount) {
        vtable->ModActorValue(this, modifier, value, amount);
    }

private:
    struct VTable {
        VirtualSlot destructor;
        float (*GetActorValue)(const ActorValueOwner*, const ActorValueInfo&);
        VirtualSlot otherAccessors[4];
        void (*ModActorValue)(ActorValueOwner*, Modifier, const ActorValueInfo&, float);
    };
    const VTable* vtable;
};

class Actor {
public:
    void UseSkill(const ActorValueInfo* skill, float magnitude, TESForm* source) {
        vtable->UseSkill(this, skill, magnitude, source);
    }

    const struct VTable {
        VirtualSlot prefix[0x840 / 8];
        void (*UseSkill)(Actor*, const ActorValueInfo*, float, TESForm*);
    }* vtable;
    unsigned char otherComponents[0x50];
    ActorValueOwner actorValues;
};

class PlayerCharacter {
public:
    static bool IsGodMode();
};

class VATS {
public:
    void ProcessSpell(ActorMagicCaster& caster);
};

namespace MagicUtilities {
const ActorValueInfo* GetAssociatedResource(const MagicItem* spell, MagicSystem::CastingSource source);
bool UsesResourceWhileCasting(const MagicItem* spell, MagicSystem::CastingSource source);
bool UsesResourceWhileCharging(const MagicItem* spell, MagicSystem::CastingSource source);
}

class __declspec(align(16)) bhkPickData {
public:
    bhkPickData();
    ~bhkPickData() {
        if (shape) {
            shape->removeReference();
        }
    }
    bool HasHit() const;

    unsigned char queryAndHit[0xC0];
    hkReferencedObject* shape;
    unsigned char collectorsAndFlags[0x16];
    bool invalidPlacement;
};

extern "C" void FUN_141b10fc0(BSTArrayBase*);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    T operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem*) = 0;

private:
    void* traversalContext;
};

class MagicItemDataCollector : public MagicItemTraversalFunctor {
public:
    enum CollectionFlag { kSkipCostliest = 0, kSkipArea = 2 };

    void GatherPlacementEffects(const MagicItem& spell) {
        collectionFlags.set(kSkipCostliest).set(kSkipArea);
        spell.Traverse(*this);
    }

    explicit MagicItemDataCollector(MagicItem& spell);
    virtual ~MagicItemDataCollector() {}
    virtual BSContainer::ForEachResult operator()(EffectItem*);

    BSTArray<EffectItem*, BSTArrayHeapAllocator> placementEffects;
    EffectItem* costliestEffect;
    int costliestEffectIndex;
    EffectItem* largestAreaEffect;
    float largestArea;
    std::bitset<32> collectionFlags;
    bool hasTerrainEffect;
};

struct BSAnimationUpdateData {
    float deltaTime;
    void* updateContext;
    void* visitor;
    bool updateBounds;
    bool isVisible;
    bool forceUpdate;
    bool updateAnimation;
    bool updateTransforms;
    bool updateAttachments;
};

class IAnimationGraphManagerHolder {
public:
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& updateData);

private:
    const VirtualSlot* vtable;
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    void* graphManager;
    void* graphContext;
};

class MagicCaster {
public:
    virtual void Update(float deltaTime);
    float GetCurrentSpellCost();
    void InterruptCast(bool refund);

protected:
    MagicTarget* FindPickTarget(NiPoint3& position, TESObjectCELL** cell, bhkPickData& pick);
    static bool TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pick);

    enum State { kCharging = 2, kCasting = 6 };
    unsigned char castingSounds[0x20];
    MagicItem* currentSpell;
    State state;
    float castingTime;
    float currentSpellCost;
    float effectDuration;
    float targetUpdateTime;
    float projectileTimer;
};

class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder {
public:
    virtual void Update(float deltaTime);

private:
    void CheckAttachCastingArt();

    enum CastingFlagBit { kSkipResourceUse = 1 };

    bool SkipsResourceUse() const {
        return (static_cast<uint8_t>(flags >> kSkipResourceUse) & 1) != 0;
    }

    unsigned char eventSinkAndCastingNodes[0x58];
    Actor* actor;
    unsigned char castingArtState[0x20];
    void* castingArt;
    void* castingLight;
    float consumedCharge;
    MagicSystem::CastingSource castingSource;
    uint32_t flags;
};

struct PlacementSources {
    uint32_t capacity;
    union {
        MagicSystem::CastingSource local[2];
        MagicSystem::CastingSource* heap;
    } storage;
    uint32_t count;

    const MagicSystem::CastingSource* data() const {
        return capacity & 0x80000000 ? storage.local : storage.heap;
    }
};

extern Actor* DAT_1459d6fd0;
extern VATS* DAT_1458e2a30;
extern PlacementSources DAT_143786528;
extern uint64_t DAT_143786540;
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// src: PC_PDB_2019 0x140c52c60
void ActorMagicCaster::Update(float deltaTime) {
    CheckAttachCastingArt();
    MagicItem* spell = currentSpell;
    if (spell && actor) {
        bool isPlayer = actor == DAT_1459d6fd0;
        if (spell->GetCastingType() == MagicSystem::kConcentration && state == kCasting) {
            if (spell->GetDelivery() == MagicSystem::kAimed) {
                if (!(projectileTimer - deltaTime > 0.0f) && isPlayer) {
                    DAT_1458e2a30->ProcessSpell(*this);
                }
            } else {
                MagicItem::SkillUsageData use = { 0, 0, 0.0f, false };
                if (spell->GetSkillUsageData(use) && !use.customSkillUse) {
                    use.magnitude *= deltaTime;
                    actor->UseSkill(use.skill, use.magnitude, 0);
                }
            }
        }

        const ActorValueInfo* resource = MagicUtilities::GetAssociatedResource(spell, castingSource);
        if (resource && (!isPlayer || !PlayerCharacter::IsGodMode()) && !SkipsResourceUse()) {
            const bool usesResourceWhileCasting = MagicUtilities::UsesResourceWhileCasting(spell, castingSource);
            float drain = 0.0f;
            if (usesResourceWhileCasting && state == kCasting) {
                drain = GetCurrentSpellCost() * deltaTime;
                const float available = actor->actorValues.GetActorValue(*resource);
                if (drain >= available) {
                    drain = available;
                }
            } else if (MagicUtilities::UsesResourceWhileCharging(spell, castingSource) && state == kCharging) {
                const float cost = GetCurrentSpellCost();
                drain = cost * deltaTime;
                if (!usesResourceWhileCasting) {
                    drain /= spell->GetChargeTime();
                }
                consumedCharge += drain;
                if (!usesResourceWhileCasting && consumedCharge > cost) {
                    const float excess = consumedCharge - cost;
                    consumedCharge -= excess;
                    drain -= excess;
                }
                const float available = actor->actorValues.GetActorValue(*resource);
                if (cost - consumedCharge > available) {
                    InterruptCast(false);
                    drain = 0.0f;
                }
            }
            if (drain > 0.0f) {
                actor->actorValues.ModActorValue(ActorValueOwner::kDamage, *resource, -drain);
            }
        }

        if (isPlayer) {
            const MagicSystem::CastingSource source = castingSource;
            if (DAT_143786528.count && DAT_143786528.data()[0] == source &&
                GetTickCount64() >= DAT_143786540) {
                DAT_143786540 = GetTickCount64() + 200;
                bhkPickData pick;
                NiPoint3 position;
                TESObjectCELL* cell;
                FindPickTarget(position, &cell, pick);
                MagicItemDataCollector collector(*spell);
                collector.GatherPlacementEffects(*spell);
                bool canPlace = !pick.invalidPlacement && pick.HasHit();
                for (uint32_t i = 0; canPlace && i < collector.placementEffects.size; ++i) {
                    canPlace = TestProjectilePlacement(*collector.placementEffects[i], pick);
                }
            }
        }
    }

    if (!castingArt) {
        BSAnimationUpdateData animationUpdate = { deltaTime, 0, 0, false, false, false, true, true, true };
        UpdateAnimationGraphManager(animationUpdate);
    }
    MagicCaster::Update(deltaTime);
}
}   // namespace f4m_140c52c60
