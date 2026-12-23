// src/f4staging/f4blk_141020000_d_f5_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>

// @f4 0x14102d5a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14102d5a0 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14102d5a0   CombatGroup::InvestigatedSearchLocation

// Q14: static const float makes the compiler emit movss from .rdata (0x142c48d68) rather than an immediate dword store
static const float g_fMaxTimeStamp = FLT_MAX;

class TESForm;
class Actor;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatMember;
class CombatSearchDoor;

extern SettingT<GameSettingCollection> fCombatSearchLocationInvestigateDistance;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSWorldLocation
{
public:
    float GetModifiedDistanceSquared(const BGSWorldLocation& arOther, const NiPoint3& arMult) const;

    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatSearchLocation
{
public:
    BGSWorldLocation WorldLoc;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int32_t eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    int32_t Flags;
};

class CombatTarget
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
    int32_t DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
    uint16_t usAttackerCount;
};

template <class T, class Alloc>
inline T* BSTArray_Begin(BSTArray<T, Alloc>& arArray)
{
    if (arArray.size == 0)
        return nullptr;
    return static_cast<T*>(arArray.data);
}

template <class T, class Alloc>
inline T* BSTArray_End(BSTArray<T, Alloc>& arArray)
{
    if (arArray.size == 0)
        return nullptr;
    return static_cast<T*>(arArray.data) + arArray.size;
}

template <class T, class Alloc, class Func>
inline BSContainer::ForEachResult BSTArray_ForEach(BSTArray<T, Alloc>& arArray, const Func& arFunc)
{
    T* pCur = BSTArray_Begin(arArray);
    T* pEnd = BSTArray_End(arArray);
    for (; pCur != pEnd; ++pCur)
    {
        if (arFunc(*pCur) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

class CombatGroup
{
public:
    void InvestigatedSearchLocation(const BGSWorldLocation& arLocation);

    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    CombatGroupDetectionListener* spDetectionListener;
    BSTArray<CombatCluster*, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    void* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    uint32_t uiSearchCount;
    void* spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

// Q14: returns AITimeStamp by value to match the stack copy in the original assignment
static inline AITimeStamp MakeTimeStamp(float afTime)
{
    AITimeStamp ts;
    ts.fTimeStamp = afTime;
    return ts;
}

// src: PC_PDB_2019 0x14102d5a0
void CombatGroup::InvestigatedSearchLocation(const BGSWorldLocation& arLocation)
{
    NiPoint3 coordMult(1.0f, 1.0f, 0.25f);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);

    for (uint32_t i = 0; i < SearchLocations.size; ++i)
    {
        CombatSearchLocation& loc = static_cast<CombatSearchLocation*>(SearchLocations.data)[i];
        if (loc.WorldLoc.GetModifiedDistanceSquared(arLocation, coordMult) <
            fCombatSearchLocationInvestigateDistance.Float() * fCombatSearchLocationInvestigateDistance.Float())
        {
            loc.fTimeStamp = MakeTimeStamp(g_fMaxTimeStamp);
        }
    }

    BSTArray_ForEach(TargetArray, [&](CombatTarget& arTarget) -> BSContainer::ForEachResult
    {
        // Q14: copy timestamps to value locals to match the stack temporaries from value-returned getters
        AITimeStamp knownTs = arTarget.fLastKnownTimeStamp;
        AITimeStamp attackTs = arTarget.fLastAttackTimeStamp;
        const BGSWorldLocation& targetLoc = (knownTs.fTimeStamp > attackTs.fTimeStamp)
            ? arTarget.LastKnownLocation
            : arTarget.LastAttackLocation;
        if (targetLoc.GetModifiedDistanceSquared(arLocation, coordMult) <
            fCombatSearchLocationInvestigateDistance.Float() * fCombatSearchLocationInvestigateDistance.Float())
        {
            arTarget.Flags |= 0x400000;
        }
        return BSContainer::kContinue;
    });
}
}   // namespace f4m_14102d5a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
