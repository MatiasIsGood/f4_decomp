// src/f4staging/f4blk_140aa0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140aac000
namespace f4m_140aac000 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it.  src: PC_PDB_2019 (size N + 8)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return uiLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        RemoveFast(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

// The effect a radiation entry comes from (class name and layout reasoned: only its flags word is read here).
class ActiveEffect
{
public:
    bool IsActive() const { return !((uiFlags >> 15) & 1); }

    char cPad00[0x84];
    unsigned int uiFlags;   // 0x84
};

// src: PC_PDB_2019 (PlayerRadiationDamageData, 8 bytes; field name reasoned)
struct PlayerRadiationDamageData
{
    float GetDamageAmount() const;

    ActiveEffect* pEffect;
};

// The lambda HUDRadiationModel.cpp hands to ConditionalRemove (the map names its type
// lambda_dccd904088c8ebc7c1a4bf7f55f5db88): adds up the damage of the active entries and drops the rest.
struct lambda_dccd904088c8ebc7c1a4bf7f55f5db88
{
    BSContainer::ForEachResult operator()(PlayerRadiationDamageData& arData, bool& arbShouldDelete) const
    {
        const float fDamage = arData.GetDamageAmount();
        if (arData.pEffect->IsActive() && fDamage > 0.0f)
            rfTotalDamage += fDamage;
        else
            arbShouldDelete = true;
        return BSContainer::kContinue;
    }

    float& rfTotalDamage;
};

// src: PC_PDB_2019 0x140aac000
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::ConditionalRemove<lambda_dccd904088c8ebc7c1a4bf7f55f5db88>(
    lambda_dccd904088c8ebc7c1a4bf7f55f5db88& aFunctor, bool abRemoveFast);
}   // namespace f4m_140aac000
