// src/f4staging/f4blk_140ff0000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140ffad90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140ffad90 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its assignment)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);

    void* pData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    // Destroys the items and empties the array, keeping its block.
    void Clear()
    {
        if (Allocator::QBuffer())
        {
            DestroyItems();
            size = 0;
        }
    }

    void DestroyItems()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(Allocator::QBuffer());
        for (uint32_t i = 0; i < uiCount; ++i, ++pItem)
            pItem->~T();
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData, 32 bytes)
    struct UtilsClipData
    {
        ~UtilsClipData();

        char cData[0x20];
    };
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PC_PDB_2019 (TESIdleForm: its animation event name at 0x50)
class TESIdleForm
{
public:
    char cData00[0x50];
    BSFixedString AnimEventName;   // 0x50
};

// src: PC_PDB_2019 (BGSActionData)
class BGSActionData
{
public:
    char cData00[0x28];
    BSFixedString strAnimEvent;   // 0x28: the animation event the action plays
    char cData30[0x30];
};

// src: PC_PDB_2019 (TESActionData, 96 bytes)
class TESActionData : public BGSActionData
{
};

// src: PC_PDB_2019 (TESIdleManager::CollectIdles)
class TESIdleManager
{
public:
    bool CollectIdles(BGSActionData& arAction, BSScrapArray<const TESIdleForm*>& arIdles);
};

extern TESIdleManager* DAT_1458d0aa0;   // TESIdleManager::pinstanceS

// src: PC_PDB_2019 (CombatAnimation, 136 bytes)
class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE = 0,
    };

    template <class F>
    bool FindAnimation(const F& arFunctor);

    bool LoadClipData();

    TESActionData ActionData;                                     // 0x00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // 0x60
    STATE eState;                                                 // 0x80
};

// The lambda CombatAnimation::FindAnimation is used with: tries one idle and reports whether its clip data loads.
class lambda_0dd91ace56884174836ae4572f3998c9
{
public:
    bool operator()(CombatAnimation& arAnimation, const TESIdleForm* apIdle) const
    {
        arAnimation.ActionData.strAnimEvent = apIdle->AnimEventName;
        arAnimation.ClipData.Clear();
        arAnimation.eState = CombatAnimation::STATE_NONE;
        return arAnimation.LoadClipData();
    }
};

// Collects the action's idles, shuffles them and tries them in that order until the functor accepts one.
// src: PC_PDB_2019 0x140ffad90
template <class F>
bool CombatAnimation::FindAnimation(const F& arFunctor)
{
    bool bFound = false;
    BSScrapArray<const TESIdleForm*> idleArray;
    if (DAT_1458d0aa0->CollectIdles(ActionData, idleArray))
    {
        if (idleArray.QSize() > 1)
        {
            for (uint32_t i = idleArray.QSize() - 1; i > 0; --i)
            {
                const uint32_t j = BSRandom::UnsignedInt(i + 1);
                const TESIdleForm*& rpFirst = idleArray[i];
                const TESIdleForm*& rpSecond = idleArray[j];
                const TESIdleForm* pIdle = rpFirst;
                rpFirst = rpSecond;
                rpSecond = pIdle;
            }
        }
        for (uint32_t i = 0; i < idleArray.QSize() && !bFound; ++i)
            bFound = arFunctor(*this, idleArray[i]);
    }
    return bFound;
}

template bool CombatAnimation::FindAnimation<lambda_0dd91ace56884174836ae4572f3998c9>(const lambda_0dd91ace56884174836ae4572f3998c9& arFunctor);
}   // namespace f4m_140ffad90
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
