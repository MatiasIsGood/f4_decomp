// src/f4staging/f4blk_1410b0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1410ba080
namespace f4m_1410ba080 {
class AIProcess;
class TESObjectREFR : public TESForm {};
class TESObjectWEAP : public TESForm {
public:
    signed char WeaponType() const {
        return reinterpret_cast<const signed char*>(this)[0x2cf];
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatRange {
public:
    float minimum;
    float maximum;
};

class CombatUtilities {
public:
    static bool IsActorUsingUnarmed(Actor*);
    static void CalculateItemRanges(Actor*, const BGSObjectInstance&, CombatRange&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

// src: reasoned name; this instance's item test: any weapon whose type is not 8.
struct WeaponItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return item.object->cFormType == 43 &&
            static_cast<TESObjectWEAP*>(item.object)->WeaponType() != 8;
    }
};

struct WeaponRangeFunctor {
    Actor*& actor;

    float operator()(const BGSObjectInstance& item) const {
        Actor* currentActor = actor;
        CombatRange range;
        range.minimum = 0.0f;
        range.maximum = 0.0f;
        CombatUtilities::CalculateItemRanges(currentActor, item, range, 0);
        return range.maximum;
    }
};

struct EquippedRangeVisitor {
    const WeaponItemFilter& filter;
    const WeaponRangeFunctor& calculate;
    float& range;
};

class EquippedItem;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void FUN_1410bd2e0(const EquippedRangeVisitor&);
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00();
};

// src: PC_PDB_2019 0x1410ba080 (the CalculateActorRange instance with this filter; sibling 0x1410b9df0 is the melee one)
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const WeaponItemFilter& arItemFunctor,
                          const WeaponRangeFunctor& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->CurrentProcess()) {
        AIProcess* process = apActor->CurrentProcess();
        {
            EquippedRangeVisitor visitor = {arItemFunctor, arRangeFunctor, frange};
            BSAutoLock<BSSpinLock> guard(process->FUN_140e7ace0());
            if (auto items = process->FUN_140e7ad00())
                items->FUN_1410bd2e0(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace f4m_1410ba080
