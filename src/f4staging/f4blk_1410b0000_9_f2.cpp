// src/f4staging/f4blk_1410b0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1410b98c0
namespace f4m_1410b98c0 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd80() const throw();
};
struct EquippedItem {
    BGSObjectInstance item;
    const class BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    class EquippedItemData* spData;
};
struct EquippedIterator {
    const EquippedItem* ptr;
    EquippedIterator(const EquippedItem* p) : ptr(p) {}
    bool operator!=(const EquippedIterator& that) const { return ptr != that.ptr; }
    void operator++() { ++ptr; }
    const EquippedItem& operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
    EquippedIterator begin() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data));
    }
    EquippedIterator end() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data) + size);
    }
};
class CombatRange { public: float fMinRange, fMaxRange;  };
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance&) throw();
    static void CalculateItemRanges(Actor*,const BGSObjectInstance&,CombatRange&,TESForm*) throw();
    static bool IsActorUsingUnarmed(Actor*) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*) throw();
};
extern BSSpinLock* FUN_140e7ace0(const AIProcess*) throw();
extern const EquippedArray* FUN_140e7ad00(const AIProcess*) throw();
struct IsOffensive {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::IsOffensiveItem(item);
    }
};
struct GetMaximumRange {
    Actor* const& actor;
    static float maximum(Actor* actor,const BGSObjectInstance& item) {
        CombatRange range = {0.0f, 0.0f};
        CombatUtilities::CalculateItemRanges(actor,item,range,0);
        return range.fMaxRange;
    }
    float operator()(const BGSObjectInstance& item) const {
        return maximum(actor, item);
    }
};
template<class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
    const ItemFunctor& arItemFunctor;
    const RangeFunctor& arRangeFunctor;
    float& frange;
    __forceinline void operator()(const EquippedItem& equipped) const {
        if (arItemFunctor(equipped.item)) {
            float itemRange = arRangeFunctor(equipped.item);
            frange = frange > itemRange ? frange : itemRange;
        }
    }
};

template<class Visitor> __forceinline void ForEachEquipped(AIProcess* process,const Visitor& visit) {
    BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(process));
    const EquippedArray* items = FUN_140e7ad00(process);
    if (items) {
        for (const EquippedItem& item : *items) visit(item);
    }
}

// src: PC_PDB_2019 0x1410b98c0
template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor* apActor, Actor* apTarget, const ItemFunctor& arItemFunctor,
                          const RangeFunctor& arRangeFunctor) throw() {
    float frange = 0.0f;
    if (apActor && apActor->pCurrentProcess) {
        AIProcess* process = apActor->pCurrentProcess;
        EquippedRangeVisitor<ItemFunctor, RangeFunctor> visitor = { arItemFunctor, arRangeFunctor, frange };
        ForEachEquipped(process, visitor);
        CombatActor* actor = static_cast<CombatActor*>(apActor);
        if (frange == 0 && arItemFunctor(actor->FUN_140dffd80()) && CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(actor->FUN_140dffd80());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}

template float CalculateActorRange(Actor*, Actor*, const IsOffensive&, const GetMaximumRange&) throw();
}   // namespace f4m_1410b98c0
