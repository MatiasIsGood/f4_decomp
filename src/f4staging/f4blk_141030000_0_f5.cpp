// src/f4staging/f4blk_141030000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x141030e60
namespace f4m_141030e60 {
// src: PC_PDB_2019 0x141030e60   CombatGroup::UpdateMembers

class HandleManager;
class CombatBlackboard;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatSearchDoor;
class CombatSearchLocation;
class BSPathingLOSGridMap;

extern SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance;

enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0
};

// Actor::GetProcessLevel (src: PC_PDB_2019 0x140db8920; not yet bound in the shared map)
extern PROCESS_TYPE FUN_140db8920(const Actor* apActor);

enum DETECTION_TYPE
{
    DETECTION_TYPE_NORMAL = 0
};

enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_HEAD = 2
};

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

    TObject* m_pObject;
};

template <class TObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: models interprocedural non-escape of &spSmartPointerOut from the template body in BSPointerHandle.h
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<TObject>& spSmartPointerOut);
};

template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : spObject(), pObject(0) {}
    CombatHandlePtr(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject;
    TObject* pObject;
};

class CombatMember
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
    NiPointer<CombatCluster> spCluster;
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
    NiPoint3 LastKnownPoint;
    TESForm* pLastKnownSpace;
    NiPoint3 LastDetectedPoint;
    TESForm* pLastDetectedSpace;
    NiPoint3 LastSeenPoint;
    TESForm* pLastSeenSpace;
    NiPoint3 LastVisiblePoint;
    TESForm* pLastVisibleSpace;
    NiPoint3 LastAttackPoint;
    TESForm* pLastAttackSpace;
    NiPoint3 LastDetectedEventPoint;
    TESForm* pLastDetectedEventSpace;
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

class DetectionLevels
{
public:
    DetectionLevels(int aiVisualLevel, int aiSoundLevel)
        : sVisualLevel(static_cast<short>(aiVisualLevel))
        , sSoundLevel(static_cast<short>(aiSoundLevel))
    {}

    short sVisualLevel;
    short sSoundLevel;
};

class DetectionState : public NiRefObject
{
public:
    DetectionState();
    virtual ~DetectionState();
    void SetDetectionData(
        DetectionLevels aDetectionLevel,
        DETECTION_TYPE aeDetectionType,
        bool abLOS,
        bool ab360LOS,
        ACTOR_LOS_LOCATION aeLOSLocation,
        const NiPoint3& arTargetLocation,
        const NiPoint3& arDetectedLocation,
        const NiPoint3& arVisibleLocation);

    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp LastLOSTimeStamp;
    AITimeStamp LastDetectedTimeStamp;
    AITimeStamp LastUpdatedTimeStamp;
    DetectionLevels DetectionLevel;
    uint32_t uiFlags;
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatGroup
{
public:
    DETECTION_PRIORITY UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState);

private:
    void UpdateMembers();

public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    uint32_t uiSearchCount;
    BSPathingLOSGridMap* spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    NiPoint3 SearchCenterPoint;
    TESForm* pSearchCenterSpace;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

static_assert(sizeof(CombatMember) == 0x18, "CombatMember size");
static_assert(sizeof(CombatTarget) == 0xd0, "CombatTarget size");
static_assert(sizeof(DetectionLevels) == 0x4, "DetectionLevels size");
static_assert(sizeof(DetectionState) == 0x58, "DetectionState size");
static_assert(sizeof(CombatGroup) == 0x128, "CombatGroup size");

// src: PC_PDB_2019 0x141030e60
void CombatGroup::UpdateMembers()
{
    for (unsigned int uiMember = 0; uiMember < MemberArray.size; ++uiMember)
    {
        CombatHandlePtr<Actor> spmember(static_cast<CombatMember*>(MemberArray.data)[uiMember].hActor);
        if (spmember && FUN_140db8920(spmember) != PROCESS_TYPE_HIGH)
        {
            for (unsigned int uiTarget = 0; uiTarget < TargetArray.size; ++uiTarget)
            {
                CombatHandlePtr<Actor> sptarget(static_cast<CombatTarget*>(TargetArray.data)[uiTarget].hActor);
                if (sptarget)
                {
                    DetectionState detectionState;
                    // Q14: split CalculateDistanceSquared across uiTarget != 0 so pre-RA weighting seats
                    // spmember in rsi and uiTarget in edi before post-RA tail-merging collapses the branch.
                    float fLowDetectionDistance = fCombatDetectionLowDetectionDistance.Float();
                    float fDistSq = (uiTarget != 0)
                        ? CombatUtilities::CalculateDistanceSquared(spmember, sptarget)
                        : CombatUtilities::CalculateDistanceSquared(spmember, sptarget);
                    if (fDistSq < fLowDetectionDistance * fLowDetectionDistance)
                    {
                        detectionState.SetDetectionData(
                            DetectionLevels(100, 100),
                            DETECTION_TYPE_NORMAL,
                            true,
                            true,
                            ACTOR_LOS_LOCATION_HEAD,
                            sptarget->data.Location,
                            sptarget->data.Location,
                            sptarget->data.Location);
                    }
                    UpdateDetection(spmember, sptarget, &detectionState);
                }
            }
        }
    }
}
}   // namespace f4m_141030e60
