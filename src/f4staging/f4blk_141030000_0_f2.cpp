// src/f4staging/f4blk_141030000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141030020
namespace f4m_141030020 {
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        const long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* Get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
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

class HandleManager;

// Turns handles into objects.  src: PC_PDB_2019
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor;

// src: PC_PDB_2019 (DetectionLevels)
class DetectionLevels
{
public:
    DetectionLevels() : sVisualLevel(-1000), sSoundLevel(-1000) {}
    DetectionLevels(short asVisualLevel, short asSoundLevel) : sVisualLevel(asVisualLevel), sSoundLevel(asSoundLevel) {}
    bool Merge(DetectionLevels aLevels);
    void Reset()
    {
        sVisualLevel = -1000;
        sSoundLevel = -1000;
    }

    short sVisualLevel;
    short sSoundLevel;
};

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_COMBAT = 3
};

// src: PC_PDB_2019 (DetectionState)
class DetectionState
{
public:
    char pad000[0x4c];
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    DetectionState* RequestDetectionState(Actor* asptarget, DETECTION_PRIORITY aePriority);
};

// Actor::GetProcessLevel.  src: PC_PDB_2019
int FUN_140db8920(const Actor* apActor);

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apA, const TESObjectREFR* apB);
};

// src: PC_PDB_2019 (CombatFlagsT<int>)
template <class T> struct CombatFlagsT
{
    void SetFlag(T aFlag, bool abSet)
    {
        if (abSet) Flags |= aFlag;
        else Flags &= ~aFlag;
    }
    void ClearFlag(T aFlag) { Flags &= ~aFlag; }

    T Flags;
};

// src: PC_PDB_2019 (CombatActor)
struct CombatActor
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 (CombatTarget)
class CombatTarget : public CombatActor
{
public:
    DetectionLevels DetectionLevel;
    char pad014[0xb0];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
};

// src: PC_PDB_2019 (CombatMember)
struct CombatMember : public CombatActor
{
    void* spCluster;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// The range at which grouped low-process members share detection.
extern const float DAT_1437238b8;
static inline bool IsWithinShareRange(const Actor* apMember, const Actor* asptarget)
{
    const float fShareRange = DAT_1437238b8;
    return !(CombatUtilities::CalculateDistanceSquared(apMember, asptarget) >= fShareRange * fShareRange);
}

template <class T> struct CombatHandlePtr
{
    NiPointer<T> sp;
    T* pPtr;
};

// The null actor handle.
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    void CalculateDetectionLevel(CombatTarget* apCombatTarget) const;

    unsigned int uiGroupID;
    char pad004[0x1c];
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
};

// src: PC_PDB_2019 0x141030020
void CombatGroup::CalculateDetectionLevel(CombatTarget* apCombatTarget) const
{
    apCombatTarget->DetectionLevel.Reset();
    apCombatTarget->hDetectingMember = DAT_1438cce04;
    apCombatTarget->Flags.ClearFlag(0xc0000);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget = apCombatTarget->hActor;
    CombatHandlePtr<Actor> spt;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spt.sp);
    spt.pPtr = spt.sp.Get();
    NiPointer<Actor>& sptarget = spt.sp;
    if (sptarget)
    {
        for (unsigned int i = 0; i < MemberArray.size; ++i)
        {
            const CombatMember& rMember = this->MemberArray[i];
            BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMember = rMember.hActor;
            CombatHandlePtr<Actor> spmember;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spmember.sp);
            spmember.pPtr = spmember.sp.Get();
            Actor* const pMember = spmember.pPtr;
            if (pMember)
            {
                if (FUN_140db8920(pMember) == 0)
                {
                    DetectionState* pState = pMember->RequestDetectionState(sptarget, DETECTION_PRIORITY_COMBAT);
                    if (apCombatTarget->DetectionLevel.Merge(pState ? pState->DetectionLevel : DetectionLevels()))
                    {
                        bool b360LOS = pState ? pState->b360LOS : false;
                        bool bLOS = pState ? pState->bLOS : false;
                        apCombatTarget->hDetectingMember = rMember.hActor;
                        apCombatTarget->Flags.SetFlag(0x40000, bLOS);
                        apCombatTarget->Flags.SetFlag(0x80000, b360LOS);
                    }
                }
                else
                {
                    DetectionLevels levels = (FUN_140db8920(sptarget) != 0 && IsWithinShareRange(pMember, sptarget))
                                                 ? DetectionLevels(100, 100)
                                                 : DetectionLevels();
                    if (apCombatTarget->DetectionLevel.Merge(levels))
                    {
                        apCombatTarget->hDetectingMember = rMember.hActor;
                        apCombatTarget->Flags.SetFlag(0x40000, levels.sVisualLevel > 0);
                        apCombatTarget->Flags.SetFlag(0x80000, levels.sVisualLevel > 0);
                    }
                }
                pMember->DecRefCount();
            }
        }
        sptarget->DecRefCount();
    }
}
}   // namespace f4m_141030020

// @f4 0x141030c90
namespace f4m_141030c90 {
// src: PDB 1.10.155
struct BGSWorldLocation {
    NiPoint3 Point;     // 0x00
    void* pSpace;       // 0x10
};

// src: PDB 1.10.155
struct AITimeStamp {
    float fTimeStamp;
};

// src: PDB 1.10.155
struct BSPointerHandle {
    uint32_t iBits;
};

// src: PDB 1.10.155
struct DetectionLevels {
    int16_t sVisualLevel;
    int16_t sSoundLevel;
};

// src: PDB 1.10.155
struct HandleRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;             // 0x08
};

// src: PDB 1.10.155
struct Actor {
    char pad00[0x20];
    HandleRefObject handleRef;          // 0x20
};

// src: PDB 1.10.155
struct CombatActor {
    BSPointerHandle hActor;             // 0x00
    float fWeightedDPS;                 // 0x04
    float fCombatStrength;              // 0x08
    int Flags;                          // 0x0c
};

// src: PDB 1.10.155
struct CombatTarget : CombatActor {
    DetectionLevels DetectionLevel;             // 0x10
    float fStealthPoints;                       // 0x14
    BGSWorldLocation LastKnownLocation;         // 0x18
    BGSWorldLocation LastDetectedLocation;      // 0x30
    BGSWorldLocation LastSeenLocation;          // 0x48
    BGSWorldLocation LastVisibleLocation;       // 0x60
    BGSWorldLocation LastAttackLocation;        // 0x78
    BGSWorldLocation LastDetectedEventLocation; // 0x90
    AITimeStamp fLastSeenTimeStamp;             // 0xa8
    AITimeStamp fLastDetectedTimeStamp;         // 0xac
    AITimeStamp fLastKnownTimeStamp;            // 0xb0
    AITimeStamp fLastAttackTimeStamp;           // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;    // 0xb8
    AITimeStamp fSuspectedTimeStamp;            // 0xbc
    AITimeStamp fLostTimeStamp;                 // 0xc0
    BSPointerHandle hDetectingMember;           // 0xc4
    uint16_t usAttackerCount;                   // 0xc8
};

// src: PDB 1.10.155
struct NiPointerActor {
    Actor* m_pObject;                   // 0x00
};

// src: PDB 1.10.155
struct CombatHandlePtr {
    NiPointerActor spObject;            // 0x00
    Actor* pObject;                     // 0x08
};

// The element array of a combat group (BSTArray, data and count).  src: PDB 1.10.155
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Only the two leading members and the target array are read here.  src: PDB 1.10.155
class CombatGroup {
public:
    uint32_t uiGroupID;                 // 0x00
    uint32_t uiGroupNum;                // 0x04
    CombatTargetArray TargetArray;      // 0x08

private:
    void UpdateTargets();
};

// src: PDB 1.10.155 (pPlayer.m_pObject and CombatDialogueManager's singleton instance pointer)
struct CombatDialogueManager;
extern Actor* DAT_145aa4388;
extern CombatDialogueManager* DAT_145a5c978;

void FUN_140023740(uint32_t* apHandle, NiPointerActor* apOut);
BGSWorldLocation* FUN_14040bcb0(Actor* apRef, BGSWorldLocation* apLocation);
void FUN_141022e80(CombatDialogueManager* apManager, Actor* apSpeaker, Actor* apTarget, int aiPriority,
                   int aiDialogueTopic, bool abUnknown, float afDuration);
Actor* FUN_14102a0c0(CombatGroup* apGroup, const BGSWorldLocation* apLocation, Actor* apSkip, float afMaxDistance);
void FUN_141030770(CombatGroup* apGroup, uint32_t aiIndex);
bool FUN_141030850(CombatGroup* apGroup, const CombatTarget* apTarget);

// src: PC_PDB_2019 0x141030c90
void CombatGroup::UpdateTargets()
{
    uint32_t iSize = TargetArray.size;
    for (uint32_t i = 0; i < iSize; ++i) {
        CombatTarget* target = static_cast<CombatTarget*>(TargetArray.data) + i;
        if (FUN_141030850(this, target)) {
            if (iSize == 1) {
                CombatHandlePtr sptarget;
                BGSWorldLocation result;
                BGSWorldLocation targetLocation;
                sptarget.spObject.m_pObject = nullptr;
                uint32_t handle = target->hActor.iBits;
                FUN_140023740(&handle, &sptarget.spObject);
                Actor* member = sptarget.spObject.m_pObject;
                sptarget.pObject = member;

                Actor* closest;
                if ((member != nullptr
                     && (closest = FUN_14102a0c0(this, FUN_14040bcb0(member, &result), nullptr, 1000000.0f)) != nullptr)
                    || (closest = FUN_14102a0c0(this, FUN_14040bcb0(DAT_145aa4388, &targetLocation), nullptr,
                                                1000000.0f)) != nullptr) {
                    // A target detected or attacked at least once gets the engaged dialogue topic.
                    int nEngaged = -FLT_MAX != target->fLastDetectedTimeStamp.fTimeStamp
                                || -FLT_MAX != target->fLastAttackTimeStamp.fTimeStamp;
                    char bEngaged = nEngaged;
                    int aiDialogueTopic = bEngaged ? 72 : 68;
                    FUN_141022e80(DAT_145a5c978, closest, member, 5, aiDialogueTopic, true, -1.0f);
                }
                if (member != nullptr) {
                    HandleRefObject* ref = &member->handleRef;
                    long newRefCount = _InterlockedDecrement(&ref->refCount);
                    if ((newRefCount & 0x3ff) == 0)
                        ref->DeleteThis();
                }
            }
            FUN_141030770(this, i--);
            --iSize;
        }
    }
}
}   // namespace f4m_141030c90
