// src/f4staging/f4blk_141020000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x141028db0
namespace f4m_141028db0 {
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_143723870;
extern "C" float DAT_143723888;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t m_uiThreadID;
    volatile uint32_t m_uiLockValue;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        pCell = 0;
        kPos.x = DAT_145c08da0.x;
        kPos.y = DAT_145c08da0.y;
        kPos.z = DAT_145c08da0.z;
    }

    NiPoint3 kPos;
    uint32_t uiPad0C;
    void* pCell;
};

template <uint32_t T_BITS, uint32_t T_AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther)
    {
        this->uiHandle = arOther.uiHandle;
    }
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class CombatTarget
{
public:
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiFlags;

    bool IsLocationSuspected() const
    {
        return ((uiFlags >> 21) & 1) != 0;
    }
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const BGSWorldLocation& arLocation);
};

class CombatGroup
{
public:
    bool IsTargetLocationSuspected(Actor& arTarget) const;
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget) const;
    bool GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;

    const CombatTarget* GetTarget(Actor* apTarget) const
    {
        if (apTarget)
            return GetCombatTargetForActor(apTarget->GetActorHandle());
        return 0;
    }

    uint8_t m_kData[0x120];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141028db0
bool CombatGroup::IsTargetLocationSuspected(Actor& arTarget) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(Lock);
    bool bSuspected = false;
    BGSWorldLocation lastSuspectedLocation;
    const CombatTarget* pTarget = GetTarget(&arTarget);
    const bool bHasSuspected = pTarget ? pTarget->IsLocationSuspected() : false;
    if (bHasSuspected)
    {
        if (GetTargetLastSuspectedLocation(&arTarget, lastSuspectedLocation, DAT_143723870))
        {
            const float fMaxDist = DAT_143723888;
            bSuspected = CombatUtilities::CalculateDistanceSquared(&arTarget, lastSuspectedLocation) < (fMaxDist * fMaxDist);
        }
    }
    return bSuspected;
}
}   // namespace f4m_141028db0
