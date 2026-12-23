// src/f4staging/f4blk_140070000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140079080
namespace f4m_140079080 {
class EffectItem;
namespace MagicSystem { enum Delivery { DELIVERY_SELF = 0 }; }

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
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class GetCostliestEffectFunctor : public FunctorRoot<EffectItem*>
{
public:
    GetCostliestEffectFunctor(MagicSystem::Delivery aeDelivery, bool abAreaOnly)
        : pCostliest(0), iHighestCost(-1), eDelivery(aeDelivery), bAreaOnly(abAreaOnly) {}
    virtual ~GetCostliestEffectFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);

    EffectItem* pCostliest;
    int32_t iHighestCost;
    MagicSystem::Delivery eDelivery;
    bool bAreaOnly;
};

class MagicItem
{
public:
    EffectItem* GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079080
EffectItem* MagicItem::GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const
{
    GetCostliestEffectFunctor findHighestCost(aeDelivery, abAreaOnly);
    listOfEffects.ForEach(findHighestCost);
    return findHighestCost.pCostliest;
}
}   // namespace f4m_140079080

// @f4 0x1400791e0
namespace f4m_1400791e0 {
class EffectItem;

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
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class LongestDurationFunctor : public FunctorRoot<EffectItem*>
{
public:
    virtual ~LongestDurationFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);
};

class MagicItem
{
public:
    int GetLongestDuration() const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x1400791e0
int MagicItem::GetLongestDuration() const
{
    LongestDurationFunctor functor;
    listOfEffects.ForEach(functor);
    return functor.kResult.iValue;
}
}   // namespace f4m_1400791e0

// @f4 0x140079270
namespace f4m_140079270 {
class EffectItem;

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
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class LargestAreaFunctor : public FunctorRoot<EffectItem*>
{
public:
    virtual ~LargestAreaFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);
};

class MagicItem
{
public:
    int GetLargestArea() const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079270
int MagicItem::GetLargestArea() const
{
    LargestAreaFunctor functor;
    listOfEffects.ForEach(functor);
    return functor.kResult.iValue;
}
}   // namespace f4m_140079270

// @f4 0x140079300
namespace f4m_140079300 {
class EffectItem;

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
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079300
unsigned int MagicItem::GetEffectItemIndex(EffectItem* apEffect) const
{
    FindEqualsFunctor findItem(apEffect);
    listOfEffects.ForEach(findItem);
    return findItem.kResult.uiFoundIndex;
}
}   // namespace f4m_140079300
