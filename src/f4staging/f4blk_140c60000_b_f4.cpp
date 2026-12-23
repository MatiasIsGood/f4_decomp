// src/f4staging/f4blk_140c60000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c6bdd0
namespace f4m_140c6bdd0 {
class BGSKeyword;
class MagicItem;
class ActiveEffect;
class TESObjectREFR;
struct Effect;
class EffectItem;

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class MagicItemTraversalFunctor {
public:
    MagicItemTraversalFunctor() : result() {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* effect) = 0;
    union Result {
        void* pointer;
        uint32_t index;
    } result;
};

class MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    MagicItemFindFunctor() : currentIndex(0) { result.index = UINT32_MAX; }
    virtual BSContainer::ForEachResult operator()(EffectItem* effect);
    virtual bool Matches(const Effect* effect) const = 0;
private:
    uint32_t currentIndex;
};

class MagicItemFindKeywordFunctor : public MagicItemFindFunctor {
public:
    explicit MagicItemFindKeywordFunctor(const BGSKeyword* keyword) : keyword(keyword) {}
    virtual bool Matches(const Effect* effect) const;
private:
    const BGSKeyword* keyword;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { T* ptr; };

class FindEffectKeywordOnTargetFunctor : public MagicItemFindKeywordFunctor {
public:
    explicit FindEffectKeywordOnTargetFunctor(const BGSKeyword* keyword)
        : MagicItemFindKeywordFunctor(keyword), magicItem(0) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& activeEffect);
    MagicItem* magicItem;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Functor> BSContainer::ForEachResult ForEach(Functor& functor);
};

class ActiveEffectList {
public:
    template <class Functor> void ForEach(Functor& functor)
    {
        ++iterationDepth;
        effects.ForEach(functor);
        --iterationDepth;
    }
private:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> effects;
    uint8_t iterationDepth;
};

class MagicTarget {
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor() const;
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* effect);
    virtual bool CanAddActiveEffect() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
    bool HasEffectWithKeyword(const BGSKeyword* keyword, MagicItem** item);
};

// src: PC_PDB_2019 0x140c6bdd0
bool MagicTarget::HasEffectWithKeyword(const BGSKeyword* keyword, MagicItem** item)
{
    FindEffectKeywordOnTargetFunctor find(keyword);
    ActiveEffectList* list = GetActiveEffectList();
    if (list)
        list->ForEach(find);
    if (item)
        *item = find.magicItem;
    return find.result.index < UINT32_MAX;
}
}   // namespace f4m_140c6bdd0
