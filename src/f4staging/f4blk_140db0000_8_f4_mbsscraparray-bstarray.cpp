// src/f4staging/f4blk_140db0000_8_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>

// @f4 0x140db8a90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140db8a90 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string with its out-of-line constructors and destructor)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

extern unsigned int DAT_1458d4178;      // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // the shared empty string
extern const char DAT_142c4bb83[];      // ""
void FUN_142b57d10();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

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
            Clear();
            Allocator::Deallocate();
            size = 0;
        }
    }

    void Clear()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(Allocator::QBuffer());
        for (uint32_t i = 0; i < uiCount; ++i, ++pItem)
            pItem->~T();
    }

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

namespace InteractionUtils
{
    // src: PC_PDB_2019 (InteractionUtils::InteractionData, 56 bytes)
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> kClips;   // 0x00
        char cData20[0x8];
        BSFixedString strEvent;                                     // 0x28
        char cData30[0x8];
    };
}

// src: PC_PDB_2019 (TESIdleForm, 112 bytes: the animation file name at 0x58)
class TESIdleForm : public TESForm
{
public:
    char cConditionsToAnimEvent[0x38];   // Conditions, data, pChildIdles, pParentIdle, pPrevIdle, BehaviorGraphName, AnimEventName
    BSFixedString AnimFileName;          // 0x58
};

// src: PC_PDB_2019 (IdleMovementData)
struct IdleMovementData
{
    IdleMovementData();

    char cData[0xd0];
};

// src: PC_PDB_2019 (IdleResultMovementData)
struct IdleResultMovementData
{
    IdleResultMovementData() : uiFlags(0) {}

    IdleMovementData kMovement;   // 0x00
    BSFixedString strEvent;       // 0xd0
    unsigned int uiFlags;         // 0xd8
};

namespace InteractionUtils
{
    bool GetInteractionDataForIdle(const TESObjectREFR& arRef, const TESIdleForm& arIdle, const BSFixedString& arEvent, BSScrapArray<InteractionData>& arData);
}

namespace MovementTweenerAnimationUtils
{
    bool GetAnimationMovementData(const TESObjectREFR& arRef, unsigned int auiIdleID, const BSFixedString& arEvent, const BSScrapArray<AnimationSystemUtils::UtilsClipData>& arClips, IdleResultMovementData& arResult, bool abFlag);
}

// src: PC_PDB_2019 (Actor, 1168 bytes: TESObjectREFR is its first base)
class Actor : public TESObjectREFR
{
public:
    bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& arIdle, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient);
    bool SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData* apIdleData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient);
};

// Prepares the movement tweener for the idle's target location and orientation.
// src: PC_PDB_2019 0x140db8a90
bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& arIdle, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient)
{
    IdleResultMovementData idleData;
    BSScrapArray<InteractionUtils::InteractionData> interactionDataA;
    return InteractionUtils::GetInteractionDataForIdle(*this, arIdle, QEmptyString(), interactionDataA)
        && MovementTweenerAnimationUtils::GetAnimationMovementData(*this, arIdle.iFormID, arIdle.AnimFileName, interactionDataA[0].kClips, idleData, true)
        && SetupTweenerForNextIdleTargetLocAndOrient(&idleData, arTargetLocation, arTargetOrient);
}
}   // namespace f4m_140db8a90
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
