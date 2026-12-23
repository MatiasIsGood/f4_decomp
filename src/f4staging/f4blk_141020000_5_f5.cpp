// src/f4staging/f4blk_141020000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>

// @f4 0x141025c00
namespace f4m_141025c00 {
// The engine's reader/writer lock (CombatGroup::Lock, 8 bytes at +0x120; field names are guesses).
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;     // name is a guess
    uint32_t uiLock;             // name is a guess
};

// Write-lock policy for BSAutoLock (name from the symbol map: BSAutoLockWriteLockPolicy<BSReadWriteLock>).
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

extern float DAT_145ac7a08;  // current AI time

// AI timer: start time and duration; a duration of -FLT_MAX means not started (field names inferred).
class AITimer
{
public:
    float fStartTime;   // name inferred
    float fDuration;    // name inferred

    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fDuration; }

    void Start(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fDuration = afDuration;
    }
};

class AITimeStamp
{
public:
    float fTimeStamp;   // src: PC_PDB_2019 (AITimeStamp)
};

class CombatTarget;
class CombatMember;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatBlackboard;
class CombatSearchLocation;
class CombatSearchDoor;
class BSPathingLOSGridMap;
class TESForm;

// The engine's array template (no members are used here).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// NiPointer: the engine's ref-counting smart pointer (not used here).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (class BGSWorldLocation, 24 bytes)
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +00
    TESForm* pSpace;  // +10
};

extern SettingT<GameSettingCollection> fCombatGroupUpdateTime;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax;

// src: PC_PDB_2019 (class CombatGroup, 296 bytes)
class CombatGroup
{
public:
    void Update();
    void UpdateClusters();
    void UpdateCombatStrength();
    void UpdateSearch();

private:
    void UpdateCounts();
    void UpdateAttackerCounts();
    void UpdateTargets();
    void UpdateMembers();
    void UpdateStealthPoints();

    uint32_t uiGroupID;                  // +00
    uint32_t uiGroupNum;                 // +04
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;               // +08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;               // +20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;            // +38
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;  // +40
    AITimer CombatStrengthTimer;         // +58
    AITimer UpdateTimer;                 // +60
    AITimer CombatMusicUpdateTimer;      // +68
    AITimer StealthPointUpdateTimer;     // +70
    CombatBlackboard* pCombatBlackboard; // +78
    float fMemberTotalHealth;            // +80
    float fMemberWeightedDPS;            // +84
    float fMemberCombatStrength;         // +88
    float fTargetTotalHealth;            // +8C
    float fTargetWeightedDPS;            // +90
    float fTargetCombatStrength;         // +94
    uint32_t uiSearchCount;              // +98
    BSPathingLOSGridMap* spPathingLOSGridMap;  // +A0 BSTSmartPointer (not used here)
    AITimer SearchUpdateTimer;           // +A8
    AITimer SearchAreaUpdateTimer;       // +B0
    AITimeStamp fSearchStartedTimeStamp; // +B8
    uint32_t hSearchingMember;           // +BC BSPointerHandle<Actor> (handle bits; not used here)
    BGSWorldLocation SearchCenter;       // +C0
    float fSearchRadius;                 // +D8
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;   // +E0
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;  // +F8
    uint32_t uiInitializedMemberCount;   // +110
    uint32_t uiFleeingMemberCount;       // +114
    uint32_t uiNonFleeingMemberCount;    // +118
    char cCombatMusicState;              // +11C
    BSReadWriteLock Lock;                // +120
};

// src: PC_PDB_2019 0x141025c00
void CombatGroup::Update()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(Lock);

    UpdateCounts();

    if (UpdateTimer.IsExpired())
    {
        UpdateAttackerCounts();
        UpdateTargets();
        UpdateMembers();
        UpdateClusters();
        UpdateTimer.fDuration = fCombatGroupUpdateTime.uValue.f + DAT_145ac7a08 - UpdateTimer.fStartTime;
    }

    UpdateStealthPoints();
    UpdateSearch();

    if (CombatStrengthTimer.fDuration <= -FLT_MAX)
    {
        UpdateCombatStrength();
    }

    if (cCombatMusicState == -1)
    {
        if (CombatMusicUpdateTimer.fDuration <= -FLT_MAX)
        {
            // Written as <= 0: == 0 compiles to a different branch than the game's.
            if (uiSearchCount <= 0)
            {
                CombatMusicUpdateTimer.Start(fCombatMusicGroupThreatRatioTimer.uValue.f);
            }
        }
        else if (CombatMusicUpdateTimer.IsExpired())
        {
            cCombatMusicState = 0;
            UpdateCombatStrength();
            if (fTargetCombatStrength > 0.0f)
            {
                float fRatio = fMemberCombatStrength / fTargetCombatStrength;
                if (fRatio > fCombatMusicGroupThreatRatioMin.uValue.f && fRatio < fCombatMusicGroupThreatRatioMax.uValue.f)
                {
                    cCombatMusicState = 1;
                }
            }
        }
    }
}
}   // namespace f4m_141025c00
