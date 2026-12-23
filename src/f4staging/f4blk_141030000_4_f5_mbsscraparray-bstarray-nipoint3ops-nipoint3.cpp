// src/f4staging/f4blk_141030000_4_f5_mbsscraparray-bstarray-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <float.h>
#include <new>

// @f4 0x141034b00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141034b00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the setting globals)
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultSharedCluster;
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultDefault;
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultDoubleCluster;
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultSingleCluster;

class CombatMember;
class CombatCluster;
class ScrapHeap;

// src: PDB 1.10.155 (class struct, members and layout)
struct ClusterMember
{
    CombatMember* pMember;
    const CombatCluster* pCluster;
    NiPoint3 Location;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, destructor, operator[], Clear,
// AddN, ConstructItems, InitialReserve and SetAllocSize with their parameters); the inline members with their bodies
// as the template defines them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiAllocSize);

    template <class ItemArgument>
    BSTArray(unsigned int auiReserveSize, unsigned int auiInitialSize, ItemArgument aP0)
    {
        if (InitialReserve(auiReserveSize))
            AddN(aP0, auiInitialSize);
    }
    ~BSTArray() { Clear(true); }

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), aiAllocSize, sizeof(T));
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->data)[aiIndex]; }

    unsigned int AddN(const T& aValue, unsigned int aiHowMany)
    {
        const unsigned int uiOldSize = size;
        if (!SetAllocSize(uiOldSize + aiHowMany))
            return 0xffffffff;
        ConstructItems<const T&>(size, aiHowMany, aValue);
        size += aiHowMany;
        return uiOldSize;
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

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* pItem = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int uiItem = 0; uiItem < aiCount; ++uiItem)
        {
            new (pItem) T(aP0);
            ++pItem;
        }
    }
};

// src: PDB 1.10.155 (class template over BSTArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    template <class ItemArgument>
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize, ItemArgument aP0) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize, auiInitialSize, aP0) {}
};

// src: PDB 1.10.155 (struct, base and member)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (struct, base and members)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apBuffer) const;
};

// src: PDB 1.10.155 (struct template, base, members and constructor)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : First(aFirst), Second(aSecond) {}

    T1 First;
    T2 Second;
};

// src: PDB 1.10.155 (struct template, base, member and constructor)
template <class T1, class T2, class T3>
struct BSTTuple3 : BSTTuple<T1, T2>
{
    BSTTuple3(const T1& aFirst, const T2& aSecond, const T3& aThird) : BSTTuple<T1, T2>(aFirst, aSecond), Third(aThird) {}

    T3 Third;
};

// src: PDB 1.10.155 (class template, base, members, Page and Iterator with their members, the constructor, Allocate,
// Add, Begin and End); the inline members with their bodies as the template defines them
template <class T, class TAllocator, unsigned int uBufferCount>
class BSTObjectArena : protected TAllocator
{
    struct Page
    {
        char cBuffer[uBufferCount * sizeof(T)];
        Page* pNext;
    };

public:
    struct Iterator
    {
        Iterator() : pCurrPos(0), pCurrPage(0) {}
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        bool operator==(const Iterator& arOther) const { return pCurrPos == arOther.pCurrPos; }
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage);
            }
            return *this;
        }

        T* operator->() { return pCurrPos; }
        const T* operator->() const { return pCurrPos; }

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
    {
        pAvail = 0;
        pCurrAddPos = 0;
        pCurr = 0;
        pCurrHeadPos = 0;
        Size = 0;
        pHead = 0;
        ppTail = &pHead;
    }
    ~BSTObjectArena();

    T* Allocate()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pPage->pNext;
            }
            else
                pPage = reinterpret_cast<Page*>(TAllocator::Allocate(sizeof(Page)));

            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
                pCurr = 0;

            pCurrAddPos = reinterpret_cast<char*>(pCurr);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }

        T* pItem = reinterpret_cast<T*>(pCurrAddPos);
        ++Size;
        pCurrAddPos += sizeof(T);
        return pItem;
    }

    template <class TArg1, class TArg2, class TArg3>
    unsigned int Add(TArg1 aP0, TArg2 aP1, TArg3 aP2)
    {
        T* pItem = Allocate();
        if (pItem)
            new (pItem) T(aP0, aP1, aP2);
        return Size - 1;
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator End() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= PageEnd(pCurr))
        {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = reinterpret_cast<char*>(pNext);
        }
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

private:
    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(apPage) + sizeof(apPage->cBuffer); }
    static const T* PageEndT(const Page* apPage) { return reinterpret_cast<const T*>(PageEnd(apPage)); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// Q14: the lambda of CombatGroup::UpdateClusters written out as the closure type the compiler generates for it (it
// captures nothing; its call operator is the distance between two members)
class lambda_fb071d15305f99fe457dc0efc0aaa28b
{
public:
// src: PDB 1.10.155 (the lambda's call operator and its parameters)
    float operator()(const ClusterMember& arClusterMember1, const ClusterMember& arClusterMember2) const
    {
        float fDistanceMult;
        if (arClusterMember1.pCluster == arClusterMember2.pCluster)
            fDistanceMult = arClusterMember1.pCluster ? fCombatClusterDistanceMultSharedCluster.Float() : fCombatClusterDistanceMultDefault.Float();
        else if (arClusterMember1.pCluster && arClusterMember2.pCluster)
            fDistanceMult = fCombatClusterDistanceMultDoubleCluster.Float();
        else
            fDistanceMult = fCombatClusterDistanceMultSingleCluster.Float();

        NiPoint3 kDifference = arClusterMember1.Location - arClusterMember2.Location;
        return kDifference.Dot(kDifference) * fDistanceMult * fDistanceMult;
    }
};

// Q14: the remapping step of one element as an inline helper
inline unsigned int RemapCluster(BSScrapArray<unsigned int>& arRemapClusterArray, unsigned int auiCluster, unsigned int& auiClusterCount)
{
    if (auiCluster == 0xffffffff)
        return 0xffffffff;
    unsigned int uiRemappedCluster = arRemapClusterArray[auiCluster];
    if (uiRemappedCluster == 0xffffffff)
    {
        arRemapClusterArray[auiCluster] = auiClusterCount;
        uiRemappedCluster = auiClusterCount;
        ++auiClusterCount;
    }
    return uiRemappedCluster;
}

namespace CombatMathUtilities
{
// src: PC_PDB_2019 0x141034b00 (function name, parameter and local names)
template <class TDataArray, class TDistanceFunctor>
unsigned int FindClusters(const TDataArray& arDataArray, const TDistanceFunctor& arDistanceFunctor, float afThreshold, BSScrapArray<unsigned int>& arClusterIndexArray, float afFindClosestThreshold)
{
    arClusterIndexArray.Clear(false);
    arClusterIndexArray.AddN(0xffffffff, arDataArray.size);

    BSScrapArray<unsigned int> remapClusterArray(arDataArray.size, arDataArray.size, 0xffffffff);
    BSScrapArray<float> distanceArray(arDataArray.size, arDataArray.size, FLT_MAX);

    BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128> closestClusterArena;

    unsigned int uiClusterCount = 0;

    for (unsigned int uiIndex = 1; uiIndex < arDataArray.size; ++uiIndex)
    {
        for (unsigned int uiIndex2 = 0; uiIndex2 < uiIndex; ++uiIndex2)
        {
            const float fDistance = arDistanceFunctor(arDataArray[uiIndex], arDataArray[uiIndex2]);

            if (fDistance <= afThreshold)
            {
                const unsigned int uiClusterIndex1 = arClusterIndexArray[uiIndex];
                const unsigned int uiClusterIndex2 = arClusterIndexArray[uiIndex2];
                if (uiClusterIndex1 != 0xffffffff)
                {
                    if (uiClusterIndex2 == 0xffffffff)
                        arClusterIndexArray[uiIndex2] = uiClusterIndex1;
                    else if (uiClusterIndex1 != uiClusterIndex2)
                    {
                        const unsigned int uiHighestCluster = uiClusterIndex1 > uiClusterIndex2 ? uiClusterIndex1 : uiClusterIndex2;
                        const unsigned int uiLowestCluster = uiClusterIndex1 < uiClusterIndex2 ? uiClusterIndex1 : uiClusterIndex2;
                        arClusterIndexArray[uiIndex] = uiLowestCluster;
                        for (unsigned int uiIndex3 = 0; uiIndex3 < uiIndex; ++uiIndex3)
                            arClusterIndexArray[uiIndex3] = arClusterIndexArray[uiIndex3] == uiHighestCluster ? uiLowestCluster : arClusterIndexArray[uiIndex3];
                    }
                }
                else if (uiClusterIndex2 != 0xffffffff)
                    arClusterIndexArray[uiIndex] = uiClusterIndex2;
                else
                {
                    arClusterIndexArray[uiIndex2] = uiClusterCount;
                    arClusterIndexArray[uiIndex] = uiClusterCount;
                    ++uiClusterCount;
                }
            }
            else if (fDistance <= afFindClosestThreshold)
                closestClusterArena.Add(uiIndex, uiIndex2, fDistance);
        }
    }

    uiClusterCount = 0;

    for (unsigned int uiIndex = 0; uiIndex < arClusterIndexArray.size; ++uiIndex)
    {
        arClusterIndexArray[uiIndex] = RemapCluster(remapClusterArray, arClusterIndexArray[uiIndex], uiClusterCount);
    }

    for (BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator iter = closestClusterArena.Begin(), iterEnd = closestClusterArena.End(); iter != iterEnd; ++iter)
    {
        const unsigned int uiIndex1 = iter->First;
        const unsigned int uiIndex2 = iter->Second;
        const unsigned int uiCluster1 = arClusterIndexArray[uiIndex1];
        const unsigned int uiCluster2 = arClusterIndexArray[uiIndex2];

        if (uiCluster1 >= uiClusterCount && uiCluster2 < uiClusterCount && iter->Third < distanceArray[uiIndex1])
        {
            distanceArray[uiIndex1] = iter->Third;
            arClusterIndexArray[iter->First] = uiCluster2 + uiClusterCount;
        }
        else if (uiCluster2 >= uiClusterCount && uiCluster1 < uiClusterCount && iter->Third < distanceArray[uiIndex2])
        {
            distanceArray[uiIndex2] = iter->Third;
            arClusterIndexArray[iter->Second] = uiCluster1 + uiClusterCount;
        }
    }

    return uiClusterCount;
}

template unsigned int FindClusters<BSScrapArray<ClusterMember>, lambda_fb071d15305f99fe457dc0efc0aaa28b>(const BSScrapArray<ClusterMember>&, const lambda_fb071d15305f99fe457dc0efc0aaa28b&, float, BSScrapArray<unsigned int>&, float);
}
}   // namespace f4m_141034b00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
