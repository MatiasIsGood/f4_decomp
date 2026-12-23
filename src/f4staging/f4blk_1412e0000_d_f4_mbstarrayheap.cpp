// src/f4staging/f4blk_1412e0000_d_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1412edc80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1412edc80 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412edc80 (function name and parameters)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, lambda parameter and capture names, and layouts of the stand-in types)

class TESObjectREFR;
class EffectSetting;

namespace BSScript
{
    struct IObjectHandlePolicy;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: member, protected constructor, copy constructor, destructor, operator!=, operator*, operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, protected constructor, copy constructor, destructor, operator*, operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

public:
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, RemoveAt, RemoveFast, Remove, Clear, ConditionalRemove, private GetIndex)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        unsigned int uiMove = size - aiIndex - aiHowMany;
        uiMove = uiMove < aiHowMany ? uiMove : aiHowMany;
        MoveItems(this->QBuffer(), aiIndex, size - uiMove, uiMove, sizeof(T));
        size -= aiHowMany;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            Clear(false);
        }
        else
        {
            MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast)
    {
        BSTArrayIterator<T> iter = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (iter != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*iter, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    iter = RemoveFast(iter);
                else
                    iter = RemoveAt(iter);
            }
            else
            {
                ++iter;
            }
        }
    }

private:
    unsigned int GetIndex(BSTArrayIterator<T> aIter) { return static_cast<unsigned int>(&(*aIter) - static_cast<T*>(this->QBuffer())); }
};

namespace GameScript
{
    namespace
    {
        // src: PDB 1.10.155 (class MagicEffectApplyFilter: members, PassesFilter; size 0x10)
        class MagicEffectApplyFilter
        {
        public:
            // src: PC_PDB_2019 0x1412ed870
            bool PassesFilter(const TESObjectREFR& aCaster,
                              const EffectSetting* apEffect,
                              const BSScript::IObjectHandlePolicy& aHandlePolicy) const;

            unsigned __int64 hCasterHandle;  // 00
            unsigned int uiEffectFormID;     // 08
            bool bMatchFilter;               // 0c
        };

        // src: PDB 1.10.155 (class MagicEffectApplyFilterSet: base, member, CheckFilterAndRemove; size 0x20)
        class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted
        {
        public:
            bool CheckFilterAndRemove(const TESObjectREFR& aCaster,
                                      const EffectSetting* apEffect,
                                      const BSScript::IObjectHandlePolicy& aHandlePolicy);

            BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator> Filters;  // 08
        };

        // src: PC_PDB_2019 0x1412edc80
        bool MagicEffectApplyFilterSet::CheckFilterAndRemove(const TESObjectREFR& aCaster,
                                                             const EffectSetting* apEffect,
                                                             const BSScript::IObjectHandlePolicy& aHandlePolicy)
        {
            bool bretVal = false;
            Filters.ConditionalRemove(
                [&bretVal, &aCaster, &apEffect, &aHandlePolicy](const MagicEffectApplyFilter& aFilter, bool& arbRemove) -> BSContainer::ForEachResult
                {
                    const bool bFound = aFilter.PassesFilter(aCaster, apEffect, aHandlePolicy);
                    bretVal = bFound;
                    arbRemove = bFound;
                    return bFound ? BSContainer::Stop : BSContainer::Continue;
                },
                true);
            return bretVal;
        }
    }
}
}   // namespace f4m_1412edc80
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
