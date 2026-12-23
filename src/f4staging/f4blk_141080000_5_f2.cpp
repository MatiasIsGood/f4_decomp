// src/f4staging/f4blk_141080000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <float.h>
#include "AITimeStamp.h"
#include "BSTSingletonSDM.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x1410855d0
namespace f4m_1410855d0 {
// src: PC_PDB_2019 0x1410855d0 (CombatManager::CheckExplosionAttack, Game/AI/Combat/CombatManager.cpp): an explosion that
// does real damage over a big enough area makes the combat manager count the actors around the targeted point.

// src: modding community (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

class Actor;

extern const float DAT_143725ac0;   // 30.0f, the smallest damage radius worth reacting to

// src: PC_PDB_2019 (BGSExplosionData, reduced to the damage fields)
struct BGSExplosionData
{
    char unk00[0x48];
    float fDamage;          // 48
    float fInnerRadius;     // 4c
    float fOuterRadius;     // 50
};

// src: PC_PDB_2019 (BGSExplosion, reduced: Data at +0xd8)
class BGSExplosion
{
public:
    char unk00[0xd8];
    BGSExplosionData Data;  // d8
};

// src: PC_PDB_2019 (CombatFormulas)
class CombatFormulas
{
public:
    static float CalcExplosionDamageDistance(float afInnerRadius, float afOuterRadius, float afDamage, float afMinDamage);
};

// src: PC_PDB_2019 (CombatManager)
class CombatManager
{
public:
    bool CheckExplosionAttack(Actor* apAttacker, BGSExplosion* apExplosion, const NiPoint3& arTargetedPoint, float afTime);
    unsigned int FindLocalActorsInRadius(NiPoint3 akPoint, float afRadius, float afTime, Actor* apActor,
        unsigned int* apNumSelf, unsigned int* apNumGroupMembers, unsigned int* apNumTargets,
        unsigned int* apNumNonTargets);
};

bool CombatManager::CheckExplosionAttack(Actor* apAttacker, BGSExplosion* apExplosion, const NiPoint3& arTargetedPoint, float afTime)
{
    if (apExplosion->Data.fDamage < 5.0f)
        return true;
    float fRadius = CombatFormulas::CalcExplosionDamageDistance(apExplosion->Data.fInnerRadius,
        apExplosion->Data.fOuterRadius, apExplosion->Data.fDamage, 5.0f);
    if (fRadius < DAT_143725ac0)
        return true;
    unsigned int inumNonTargetsInRadius;
    unsigned int inumGroupMembersInRadius;
    unsigned int inumSelfInRadius;
    FindLocalActorsInRadius(arTargetedPoint, fRadius, afTime, apAttacker, &inumSelfInRadius,
        &inumGroupMembersInRadius, 0, &inumNonTargetsInRadius);
    return true;
}
}   // namespace f4m_1410855d0

// @f4 0x1410856b0
namespace f4m_1410856b0 {
class BSIMusicType {
public:
    virtual ~BSIMusicType();
};

class BGSMusicType : public TESForm, public BSIMusicType {};

extern BGSMusicType *FUN_14082fd60();

extern const char DAT_142c4bb83[];

struct BSMusicEvent {
    BSMusicEvent(BSIMusicType *apMusicType, unsigned int auiEventType)
        : pMusicType(apMusicType), uiEventType(auiEventType), pName(DAT_142c4bb83) {}
    BSIMusicType *pMusicType;
    unsigned int uiEventType;
    const char *pName;
    static void ProcessEvent(const BSMusicEvent &arEvt);
};

extern float DAT_145ac7a08;
struct AITimer {
    float fStartTime;
    float fTargetTime;
    bool IsSet() const { return -FLT_MAX < fTargetTime; }
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
    void Start(float afTime) {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }
};
extern const float DAT_143726510;
extern const float DAT_143726528;

class BGSSaveLoadGame {
public:
    bool IsFlagSet() const { return (uiFlags >> 1) & 1; }
    unsigned char pad_000[0x360];
    unsigned int uiFlags;  // 0x360
};
extern BGSSaveLoadGame *DAT_145a73360;

class CombatManager {
public:
    bool ShouldPlayCombatMusic() const;
    void UpdateCombatMusic();

    unsigned char pad_000[0x40];
    float fCombatMusicStartedTimeStamp;  // 0x40
    AITimer CombatMusicStopTimer;        // 0x44
    AITimer CombatMusicUpdateTimer;      // 0x4c
};

// src: PC_PDB_2019 0x1410856b0
void CombatManager::UpdateCombatMusic() {
    bool bPlaying = fCombatMusicStartedTimeStamp != -FLT_MAX;
    if (CombatMusicUpdateTimer.Elapsed() && !DAT_145a73360->IsFlagSet()) {
        CombatMusicUpdateTimer.Start(DAT_143726510);
        bool bShouldPlay = ShouldPlayCombatMusic();
        if (bPlaying != bShouldPlay) {
            if (bShouldPlay) {
                CombatMusicStopTimer.fStartTime = -FLT_MAX;
                CombatMusicStopTimer.fTargetTime = -FLT_MAX;
                fCombatMusicStartedTimeStamp = DAT_145ac7a08;
                BSMusicEvent evt(FUN_14082fd60(), 0);
                BSMusicEvent::ProcessEvent(evt);
            } else {
                if (!CombatMusicStopTimer.IsSet()) {
                    CombatMusicStopTimer.Start(DAT_143726528);
                    return;
                }
                if (!CombatMusicStopTimer.Elapsed())
                    return;
                fCombatMusicStartedTimeStamp = -FLT_MAX;
                CombatMusicStopTimer.fStartTime = -FLT_MAX;
                CombatMusicStopTimer.fTargetTime = -FLT_MAX;
                BSMusicEvent evt(FUN_14082fd60(), 1);
                BSMusicEvent::ProcessEvent(evt);
            }
        }
    }
}
}   // namespace f4m_1410856b0

// @f4 0x141085810
namespace f4m_141085810 {
// src: PC_PDB_2019 0x141085810




template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};


enum DETECTION_PRIORITY { kDetectionPriority3 = 3 };
class Actor : public TESObjectREFR
{
public:
    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct CombatMember
{
    ActorHandle hMember;
    unsigned char unknown04[0x14];
};

class CombatGroup;
class CombatTarget;

// The lambda of this function, written out as the closure the compiler generates (its captures), because the checker binds only placeholders.
struct PlayerCombatStrengthCapture
{
    PlayerCombatStrengthCapture(bool& requireDetection, float& totalHealth, float& groupCombatStrength, float& playerCombatStrength)
        : bRequireDetection(requireDetection), fTotalHealth(totalHealth), fgroupCombatStrength(groupCombatStrength), fplayerCombatStrength(playerCombatStrength)
    {
    }
    bool& bRequireDetection;
    float& fTotalHealth;
    float& fgroupCombatStrength;
    float& fplayerCombatStrength;
};

extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_143726540;
extern float DAT_143726558;
extern float DAT_143726570;
extern float DAT_1437265d0;
extern Actor* DAT_145aa4388;

struct PlayerDetectedCapture
{
    PlayerDetectedCapture() {}
};

int FUN_141088010(CombatGroup* pGroup, const PlayerCombatStrengthCapture& capture, Actor* pExcludedActor); // CombatGroup::ForEachMemberT<CalculatePlayerCombatStrength::__l6::<lambda_f5130914b85e2d6b857f944847d67ac5> const> (src: PC_PDB_2019 0x141088010)
int FUN_141087f40(CombatGroup* pGroup, const PlayerDetectedCapture& capture, Actor* pExcludedActor); // CombatGroup::ForEachMemberT<CombatManager::ShouldPlayCombatMusic::__l38::<lambda_92949aaf4739d17d87c5d31b2909f0a5> const> (src: PC_PDB_2019 0x141087f40)

template <class T>
class NiTPrimitiveArray
{
public:
    T operator[](unsigned int index) const { return m_pBase[index]; }
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class CombatGroup
{
public:
    bool IsFleeing() const;
    bool IsTarget(Actor* actor) const;
    bool GetTargetLost(Actor* actor) const;
    Actor* FindMemberNearActor(Actor* actor, float distance) const;
    unsigned int GetTargetCount() const { return TargetArray.size; }

    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    uint8_t unknown038[0x60];
    unsigned int uiSearchCount;
    uint8_t unknown09C[0x80];
    char cCombatMusicState;
};

// Visitor call operator inferred from the strength walk at 0x141088010.
int FUN_1410874c0(const PlayerCombatStrengthCapture* capture, Actor* actor);

int FUN_141087f40(CombatGroup* pGroup, const PlayerDetectedCapture& capture, Actor* pExcludedActor)
{
    int result = 1;
    for (unsigned int i = 0; i < pGroup->MemberArray.size && result == 1; ++i)
    {
        ActorHandle handle = static_cast<CombatMember*>(pGroup->MemberArray.data)[i].hMember;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);
        if (actor && actor.m_pObject != pExcludedActor)
            result = DAT_145aa4388->RequestDetectionLevel(actor, kDetectionPriority3) > 0 ? 0 : 1;
    }
    return result;
}

int FUN_141088010(CombatGroup* pGroup, const PlayerCombatStrengthCapture& capture, Actor* pExcludedActor)
{
    int result = 1;
    for (unsigned int i = 0; i < pGroup->MemberArray.size && result == 1; ++i)
    {
        ActorHandle handle = static_cast<CombatMember*>(pGroup->MemberArray.data)[i].hMember;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);
        if (actor && actor.m_pObject != pExcludedActor)
            result = FUN_1410874c0(&capture, actor);
    }
    return result;
}

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool ShouldPlayCombatMusic() const;

    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    uint8_t unknown020[0x20];
    AITimeStamp fCombatMusicStartedTimeStamp;
};

static float CalculatePlayerCombatStrength(CombatGroup* pGroup, bool bRequireDetection, float& fgroupCombatStrength, float& fplayerCombatStrength)
{
    float fTotalHealth = 0.0f;
    FUN_141088010(pGroup, PlayerCombatStrengthCapture(bRequireDetection, fTotalHealth, fgroupCombatStrength, fplayerCombatStrength), nullptr);
    return fTotalHealth;
}

// src: PC_PDB_2019 0x141085810
bool CombatManager::ShouldPlayCombatMusic() const
{
    bool bShouldPlayCombatMusic = false;
    bool bCombatMusicStarted = DAT_142c4b1f4 != fCombatMusicStartedTimeStamp.fTimeStamp;
    float fCombatStrength = 0.0f;
    bool bPlayerDetected = false;
    for (unsigned int i = 0; i < CombatGroups.m_usSize; ++i)
    {
        if (bShouldPlayCombatMusic)
            break;
        CombatGroup* pGroup = CombatGroups[i];
        if (pGroup == nullptr)
            continue;
        if (pGroup->uiSearchCount > 0 || pGroup->GetTargetCount() == 0 || pGroup->IsFleeing())
            continue;
        if (pGroup->IsTarget(DAT_145aa4388))
        {
            if (pGroup->GetTargetLost(DAT_145aa4388))
                continue;
            if (bCombatMusicStarted)
            {
                bShouldPlayCombatMusic = true;
                continue;
            }
            float fplayerCombatStrength = 0.0f;
            float fgroupCombatStrength = 0.0f;
            float fTotalHealth = CalculatePlayerCombatStrength(pGroup, true, fgroupCombatStrength, fplayerCombatStrength); // Q14: total health returned by the member walk, kept for the bytes (the PDB lists no such local)
            float fStrengthRatio;
            if (fTotalHealth > 0.0f)
                fStrengthRatio = fplayerCombatStrength / fTotalHealth;
            else
                fStrengthRatio = 0.0f;
            if (fgroupCombatStrength > 0.0f)
                fStrengthRatio /= fgroupCombatStrength;
            else
                fStrengthRatio = DAT_142c48d68;
            if (fStrengthRatio < DAT_143726570)
                bShouldPlayCombatMusic = true;
        }
        else if (pGroup->cCombatMusicState == 1)
        {
            if (bCombatMusicStarted)
            {
                if (pGroup->FindMemberNearActor(DAT_145aa4388, DAT_143726558) != nullptr)
                    bShouldPlayCombatMusic = true;
            }
            else if (pGroup->FindMemberNearActor(DAT_145aa4388, DAT_143726540) != nullptr)
            {
                if (!bPlayerDetected)
                    bPlayerDetected = FUN_141087f40(pGroup, PlayerDetectedCapture(), nullptr) == 0;
                float fplayerCombatStrength = 0.0f;
                float fgroupCombatStrength = 0.0f;
                float fTotalHealth = CalculatePlayerCombatStrength(pGroup, false, fgroupCombatStrength, fplayerCombatStrength); // Q14: total health returned by the member walk, kept for the bytes (the PDB lists no such local)
                float fContribution;
                fplayerCombatStrength = fTotalHealth > 0.0f ? fplayerCombatStrength / fTotalHealth : 0.0f;
                if (fplayerCombatStrength > 0.0f)
                    fContribution = fgroupCombatStrength / (fplayerCombatStrength * DAT_1437265d0);
                else
                    fContribution = 0.0f;
                fCombatStrength += fContribution;
                if (bPlayerDetected && fCombatStrength > 1.0f)
                    bShouldPlayCombatMusic = true;
            }
        }
    }
    return bShouldPlayCombatMusic;
}
}   // namespace f4m_141085810
