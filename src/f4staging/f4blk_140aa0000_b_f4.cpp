// src/f4staging/f4blk_140aa0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140aab080
namespace f4m_140aab080 {
class Actor;
class PlayerCharacter;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

extern PlayerCharacter* DAT_145aa4388;
extern const float DAT_143776640;

class ActiveEffect
{
public:
    char pad00[0x84];
    unsigned int uiFlags;
};

struct PlayerRadiationDamageData
{
    float GetDamageAmount() const;

    ActiveEffect* pEffect;
};

template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndLocal;
    void* pBuffer;
    char LocalBuffer[SIZE - sizeof(void*)];

    void* GetBuffer() throw() { return (uiCapacityAndLocal & 0x80000000) ? &pBuffer : pBuffer; }
};

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() throw() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    explicit BSTArrayIterator(T* apCurrent) throw() : pCurrent(apCurrent) {}
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex) throw()
    {
        if (!arArray.size)
            pCurrent = 0;
        else
            pCurrent = arArray.GetData() + auiIndex;
    }

    T& operator*() const throw() { return *pCurrent; }
    T* operator->() const throw() { return pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline T* GetData() throw() { return static_cast<T*>(this->GetBuffer()); }
    __forceinline iterator begin() throw()
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = GetData();
        return iterator(pFirst);
    }
    __forceinline iterator end() throw()
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = GetData() + size;
        return iterator(pLast);
    }

    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany);

    __forceinline iterator RemoveFast(iterator aWhere) throw()
    {
        uint32_t uiIndex = (uint32_t)(aWhere.pCurrent - GetData());
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
    void RemoveAt(uint32_t aiIndex, uint32_t aiHowMany);
    __forceinline iterator RemoveAt(iterator aWhere) throw()
    {
        uint32_t uiIndex = (uint32_t)(aWhere.pCurrent - GetData());
        RemoveAt(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    template <class F>
    __forceinline void ConditionalRemove(const F& aFunctor, bool abRemoveFast) throw()
    {
        iterator curr = begin();
        while (true && curr != end())
        {
            if (aFunctor(*curr))
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

class HUDRadiationModel
{
public:
    float CalculateEnvironmentalDamage();

    char pad00[0xf8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;
    char pad218[0x54];
    BSSpinLock RadiationDamageArrayLock;
};

// stands in for the lambda that sums the active damage and asks for the rest to be removed
struct SumEnvironmentalDamage
{
    explicit SumEnvironmentalDamage(float& arTotal) throw() : rTotal(arTotal) {}

    bool operator()(const PlayerRadiationDamageData& arData) const throw()
    {
        float fDamage = arData.GetDamageAmount();
        if (((unsigned char)~(arData.pEffect->uiFlags >> 15) & 1) && fDamage > 0.0f)
        {
            rTotal += fDamage;
            return false;
        }
        return true;
    }

    float& rTotal;
};

// src: PC_PDB_2019 0x140aab080
float HUDRadiationModel::CalculateEnvironmentalDamage()
{
    BSAutoLock<BSSpinLock> locker(RadiationDamageArrayLock);
    float environmentalDamage = 0.0f;
    EnvironmentalDamageA.ConditionalRemove(SumEnvironmentalDamage(environmentalDamage), true);
    if (PowerArmor::QActorInPowerArmor(*(Actor*)DAT_145aa4388))
        environmentalDamage *= DAT_143776640;
    return environmentalDamage;
}
}   // namespace f4m_140aab080
