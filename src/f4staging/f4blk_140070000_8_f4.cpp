// src/f4staging/f4blk_140070000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140078740
namespace f4m_140078740 {
class Effect
{
public:
    bool FUN_14006d2f0() const;
};

class EffectItem : public Effect
{
};

class EffectSetting;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiRemaining = size - auiIndex - auiCount;
        uint32_t uiMove = (uiRemaining < auiCount) ? uiRemaining : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FindFunctorRoot
{
public:
    virtual ~FindFunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem);
    virtual bool Matches(T aItem) = 0;

    struct Result
    {
        uint32_t uiFoundIndex;
        uint32_t uiUnused;
    };
    FindFunctorRoot() : kResult() {}
    Result kResult;
};

template <class T>
class FindFunctorBase : public FindFunctorRoot<T>
{
public:
    FindFunctorBase() : uiCurrentIndex(0) { this->kResult.uiFoundIndex = 0xFFFFFFFF; }
    virtual ~FindFunctorBase() {}

    uint32_t uiCurrentIndex;
};

class FindEqualsFunctor : public FindFunctorBase<EffectItem*>
{
public:
    FindEqualsFunctor(EffectItem* apTarget) : pTarget(apTarget) {}
    virtual ~FindEqualsFunctor() {}
    virtual bool Matches(EffectItem* apItem);

    EffectItem* pTarget;
};

class MagicItem
{
public:
    void RemoveEffect(EffectItem* apEffect);

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
    int iHostileCount;
    EffectSetting* pAVEffectSetting;
};

// src: PC_PDB_2019 0x140078740
void MagicItem::RemoveEffect(EffectItem* apEffect)
{
    FindEqualsFunctor findItem(apEffect);
    listOfEffects.ForEach(findItem);
    uint32_t uiIndex = findItem.kResult.uiFoundIndex;
    if (uiIndex < listOfEffects.size)
    {
        BSTArray<EffectItem*>& rList = listOfEffects;
        rList.RemoveFast(uiIndex);
        if (apEffect->FUN_14006d2f0())
            --iHostileCount;
    }
    pAVEffectSetting = 0;
}
}   // namespace f4m_140078740
