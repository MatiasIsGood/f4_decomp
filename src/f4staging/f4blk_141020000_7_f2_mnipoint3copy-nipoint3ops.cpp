// src/f4staging/f4blk_141020000_7_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <float.h>

// @f4 0x141027800
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141027800 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatTarget;
class CombatMember;
class CombatState;
class CombatDialogueManager;
class Pathing;
class PlayerCharacter;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5
};

extern float DAT_145ac7a08;                          // the AI timer's current time
extern PlayerCharacter* DAT_1459d6fd0;               // the player
extern CombatDialogueManager* DAT_145a5c978;         // CombatDialogueManager singleton
extern Pathing* DAT_1458cd038;                       // Pathing singleton

extern SettingT<GameSettingCollection> iCombatStealthPointDetectionVisualThreshold;
extern SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionVisualThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointDetectionSoundThresholdRadius;
extern SettingT<GameSettingCollection> iCombatStealthPointDetectionSoundThreshold;
extern SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionSoundThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit;
extern SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance;
extern SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateTimeThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointAttackedMaxValue;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius;
extern SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointDetectedEventMaxValue;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventSeenRadius;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventHeardRadius;
extern SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime;
extern SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance;
extern SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject* pObject;
    bool IsValid(unsigned int aiHandleBits) const {
        return (iHandleEntryBits & 0x4000000) != 0 && ((iHandleEntryBits ^ aiHandleBits) & 0x3e00000) == 0;
    }
};
extern HandleEntry DAT_1438cd030[];

static inline bool IsHandleValid(ActorHandle ahHandle) {
    const unsigned int iIndex = ahHandle.iBits & 0x1fffff;
    const HandleEntry& rEntry = DAT_1438cd030[iIndex];
    if (!rEntry.IsValid(ahHandle.iBits))
        return false;
    return (rEntry.pObject->m_uiRefCount >> 11) == iIndex;
}

class BGSWorldLocation {
public:
    BGSWorldLocation() {}
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) {}
    BGSWorldLocation& operator=(const BGSWorldLocation& arOther) {
        Point = arOther.Point;
        pSpace = arOther.pSpace;
        return *this;
    }
    NiPoint3 Point;
    TESForm* pSpace;
};

class DetectionLevels {
public:
    static short MaxLevel(short a, short b) { return a > b ? a : b; }
    short Highest() const { return MaxLevel(sVisualLevel, sSoundLevel); }
    void Clear() {
        sVisualLevel = -1000;
        sSoundLevel = -1000;
    }
    short sVisualLevel;
    short sSoundLevel;
};

class DetectionState : public NiRefObject {
public:
    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp fLast360LOSTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fDetectionRunTimeStamp;
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
    bool GetLOS() const { return bLOS; }
    bool Get360LOS() const { return b360LOS; }
};

// the kit Actor and TESObjectREFR declare no member functions; these give the two by-value getters their member shape
class ActorCalls {
public:
    ActorHandle FUN_140d89690();                    // Actor::GetActorHandle
};
class RefCalls {
public:
    BGSWorldLocation FUN_14040bcb0() const;         // TESObjectREFR::GetWorldLocation
};
inline ActorHandle GetActorHandle(Actor* apActor) { return ((ActorCalls*)apActor)->FUN_140d89690(); }
inline BGSWorldLocation GetWorldLocation(const TESObjectREFR* apRef) { return ((const RefCalls*)apRef)->FUN_14040bcb0(); }
extern bool FUN_140f5f440(DetectionLevels* self, DetectionLevels aDetectionLevel);             // DetectionLevels::Merge
extern bool FUN_1400243e0(const Actor* self);                                                  // Actor::IsSneaking
extern bool FUN_140db4e50(const Actor* self);                                                  // Actor::IsInvisible
extern bool FUN_140dff2b0(const Actor* self);                                                  // Actor::IsInActiveCombat
extern float FUN_1410b6a90(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);          // CombatUtilities::CalculateDistanceSquared
extern float FUN_1410b6ad0(const TESObjectREFR* apRef, const BGSWorldLocation& arWorldLoc);    // CombatUtilities::CalculateDistanceSquared
extern float FUN_140390da0(const BGSWorldLocation* self, const BGSWorldLocation& arWorldLocation);   // BGSWorldLocation::GetDistanceSquared
extern BSPathingLocation* FUN_140768570(Pathing* self, BSPathingLocation* apRet, const Actor* apActor);   // Pathing::MakePathingLocation
extern bool FUN_1410b4720(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation);  // CombatUtilities::CheckNavmeshLineOfSight
extern void FUN_1424891c0(BSPathingLocation* self);                                            // BSPathingLocation::~BSPathingLocation
extern NiPoint3 FUN_141031a00(const Actor* apObserver, const CombatTarget* apTarget, const NiPoint3& aEventLocation, bool abSeen);   // GetCombatDetectionAttackLocation
extern bool FUN_141022e80(const CombatDialogueManager* self, Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType,
                          int aiDialogueTopic, bool abInterrupt, float afOverrideTimer);       // CombatDialogueManager::StartDialogue
extern void FUN_14108e730(CombatState* self, Actor* apTarget, const DetectionState* apDetectionState);   // CombatState::UpdateDetection
extern void FUN_141b10930(BSReadWriteLock* self);                                              // BSReadWriteLock::LockForRead
extern void FUN_141b10bf0(BSReadWriteLock* self);                                              // BSReadWriteLock::UnlockRead

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            FUN_141b10bf0(pLock);
    }
    BSReadWriteLock* pLock;
};

class CombatActor {
public:
    enum {
        kKnown = 0x10000,
        kLost = 0x20000,
        kLOS = 0x40000,
        k360LOS = 0x80000,
        kSuspected = 0x100000,
        kConfirmed = 0x200000,
        kSearching = 0x400000
    };
    bool QFlag(unsigned int aiBit) const { return ((Flags >> aiBit) & 1) != 0; }
    void SetFlag(unsigned int aiFlag, bool abValue) {
        if (abValue)
            Flags |= aiFlag;
        else
            Flags &= ~aiFlag;
    }
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    unsigned int Flags;
};

inline AITimeStamp AITimeNow() {
    AITimeStamp stamp;
    stamp.fTimeStamp = DAT_145ac7a08;
    return stamp;
}
inline AITimeStamp AITimeNever() {
    AITimeStamp stamp;
    stamp.fTimeStamp = -FLT_MAX;
    return stamp;
}

class CombatTarget : public CombatActor {
public:
    bool IsKnown() const { return QFlag(16); }
    bool IsLost() const { return QFlag(17); }
    bool IsSuspected() const { return QFlag(20); }
    bool IsConfirmed() const { return QFlag(21); }
    void SetSuspected(bool abValue);
    void SetConfirmed(bool abValue) {
        const unsigned int uiFlags = Flags;
        if (abValue)
            Flags = uiFlags | kConfirmed;
        else
            Flags = uiFlags & ~kConfirmed;
    }
    void SetLost(bool abLost) {
        if (IsLost() != abLost) {
            SetFlag(kLost, abLost);
            fLostTimeStamp = abLost ? AITimeNow() : AITimeNever();
            SetFlag(kKnown, abLost ? false : IsKnown());
        }
    }
    void SetLastSeen(const BGSWorldLocation& arSeen, const BGSWorldLocation& arVisible) {
        fLastSeenTimeStamp.fTimeStamp = DAT_145ac7a08;
        LastSeenLocation = arSeen;
        LastVisibleLocation = arVisible;
    }
    void SetLastAttack(const BGSWorldLocation& arLocation) {
        fLastAttackTimeStamp.fTimeStamp = DAT_145ac7a08;
        LastAttackLocation = arLocation;
        SetFlag(kSearching, false);
    }
    void SetLastDetectedEvent(const BGSWorldLocation& arLocation) {
        fLastDetectedEventTimeStamp.fTimeStamp = DAT_145ac7a08;
        LastDetectedEventLocation = arLocation;
    }
    void SetLastKnown(const BGSWorldLocation& arLocation) {
        fLastKnownTimeStamp.fTimeStamp = DAT_145ac7a08;
        LastKnownLocation = arLocation;
        SetFlag(kSearching, false);
    }
    void SetDetectingMember(const ActorHandle& ahMember, const bool& abLOS, const bool& ab360LOS) {
        hDetectingMember = ahMember;
        SetFlag(kLOS, abLOS);
        SetFlag(k360LOS, ab360LOS);
    }

    DetectionLevels DetectionLevel;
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
    ActorHandle hDetectingMember;
    unsigned short usAttackerCount;
};

class CombatController {
public:
    char pad_0000[0x48];
    CombatState* pCombatState;
    char pad_0050[0x1c];
    ActorHandle hTarget;
};

class CombatSearchLocation {
public:
    enum TYPE { TYPE_0, TYPE_1, TYPE_EVENT, TYPE_ATTACK };
};

template <class T> inline T NiMin(const T& a, const T& b) { return a < b ? a : b; }

inline bool IsWithinDistance(const BGSWorldLocation& arA, const BGSWorldLocation& arB, float afDistance) {
    return FUN_140390da0(&arA, arB) < afDistance * afDistance;
}
inline float DistanceSquared(const NiPoint3& arA, const NiPoint3& arB) {
    const NiPoint3 d = arA - arB;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

class CombatGroup {
public:
    DETECTION_PRIORITY UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState);
    CombatTarget* FUN_14102b6d0(const ActorHandle& ahActor);   // CombatGroup::GetCombatTargetForActor
    void AddSearchLocation(Actor* apActor, const BGSWorldLocation& arLocation, CombatSearchLocation::TYPE aeType,
                           float afRadius, float afTime);

private:
    // Q14: throw() drops the read-lock guard's unwind frame so the accepted /EHsc /fp:fast set builds the game's frameless shape (L0499)
    const CombatMember* GetCombatMemberForActor(Actor* apActor) const throw();
    void CalculateDetectionLevel(CombatTarget* apCombatTarget) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    char TargetArray[24];
    char MemberArrayData[16];
    unsigned int uiMemberCount;
    char pad_0034[0x64];
    unsigned int uiSearchCount;
    char pad_009c[0x84];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141027800
DETECTION_PRIORITY CombatGroup::UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState) {
    DETECTION_PRIORITY ePriority = DETECTION_PRIORITY_NONE;
    if (apTarget) {
        CombatTarget* pTarget = FUN_14102b6d0(((ActorCalls*)apTarget)->FUN_140d89690());
        if (pTarget) {
            bool bMember;
            {
                BSAutoReadLock lock(Lock);
                bMember = GetCombatMemberForActor(apMember) != 0;
            }
            if (bMember) {
                BGSWorldLocation targetWorldLoc = GetWorldLocation(apTarget);
                const bool bPreviouslyDetected = pTarget->fLastDetectedTimeStamp.fTimeStamp != -FLT_MAX ||
                                                 pTarget->fLastAttackTimeStamp.fTimeStamp != -FLT_MAX;
                ActorHandle hmember = ((ActorCalls*)apMember)->FUN_140d89690();

                if (FUN_140f5f440(&pTarget->DetectionLevel, apDetectionState->DetectionLevel)) {
                    pTarget->SetDetectingMember(hmember, apDetectionState->GetLOS(), apDetectionState->Get360LOS());
                } else if (hmember.iBits == pTarget->hDetectingMember.iBits || !IsHandleValid(pTarget->hDetectingMember)) {
                    if (uiMemberCount > 1) {
                        CalculateDetectionLevel(pTarget);
                    } else {
                        pTarget->DetectionLevel = apDetectionState->DetectionLevel;
                        pTarget->SetDetectingMember(hmember, apDetectionState->GetLOS(), apDetectionState->Get360LOS());
                    }
                }

                DetectionLevels newDetectionLevel = pTarget->DetectionLevel;
                if (newDetectionLevel.Highest() > 0 && pTarget->fStealthPoints > 0.0f) {
                    const bool bSneaking = FUN_1400243e0(apTarget);
                    const int iVisualThreshold = bSneaking ? iCombatStealthPointSneakDetectionVisualThreshold.uValue.i
                                                           : iCombatStealthPointDetectionVisualThreshold.uValue.i;
                    const float fSoundRadius = fCombatStealthPointDetectionSoundThresholdRadius.uValue.f;
                    int iSoundThreshold;
                    if (FUN_1410b6a90(apMember, apTarget) > fSoundRadius * fSoundRadius)
                        iSoundThreshold = 0x7fffffff;
                    else
                        iSoundThreshold = bSneaking ? iCombatStealthPointSneakDetectionSoundThreshold.uValue.i
                                                    : iCombatStealthPointDetectionSoundThreshold.uValue.i;
                    if (newDetectionLevel.sVisualLevel > iVisualThreshold ||
                        newDetectionLevel.sSoundLevel > iSoundThreshold)
                        pTarget->fStealthPoints = 0.0f;
                    else
                        newDetectionLevel.Clear();
                }

                if (newDetectionLevel.Highest() > 0) {
                    pTarget->fLastDetectedTimeStamp.fTimeStamp = DAT_145ac7a08;
                    pTarget->LastDetectedLocation = targetWorldLoc;
                    pTarget->SetFlag(CombatActor::kKnown, true);
                    pTarget->SetFlag(CombatActor::kConfirmed, true);
                    if (apDetectionState->Get360LOS()) {
                        pTarget->SetLastSeen(targetWorldLoc, BGSWorldLocation(apDetectionState->LastVisibleLocation,
                                                                              targetWorldLoc.pSpace));
                    }
                }

                if (pTarget->IsKnown()) {
                    if (DAT_145ac7a08 - pTarget->fLastDetectedTimeStamp.fTimeStamp <
                            fCombatDetectionKnownTimeLimit.uValue.f &&
                        IsWithinDistance(targetWorldLoc, pTarget->LastDetectedLocation,
                                         fCombatDetectionKnownDistanceLimit.uValue.f)) {
                        pTarget->SetLastKnown(targetWorldLoc);
                    } else {
                        if (targetWorldLoc.pSpace != pTarget->LastKnownLocation.pSpace) {
                            pTarget->SetLastKnown(targetWorldLoc);
                            pTarget->SetFlag(CombatActor::kKnown, false);
                        } else {
                            pTarget->SetFlag(CombatActor::kKnown, false);
                        }
                    }
                }

                if (pTarget->DetectionLevel.sVisualLevel > 0 && newDetectionLevel.sVisualLevel <= 0) {
                    pTarget->SetLastKnown(targetWorldLoc);
                    pTarget->SetLost(true);
                }

                const bool bWasLost = pTarget->IsLost();
                if (!pTarget->IsLost() &&
                    DAT_145ac7a08 - pTarget->fLastKnownTimeStamp.fTimeStamp > fCombatDetectionLostTimeLimit.uValue.f)
                    pTarget->SetLost(true);
                else if (pTarget->IsKnown())
                    pTarget->SetLost(false);

                if (newDetectionLevel.Highest() < 0 && !pTarget->IsLost()) {
                    if (apDetectionState->GetLOS() && (!pTarget->IsKnown() || FUN_140db4e50(apTarget))) {
                        pTarget->SetLost(true);
                    } else if (!pTarget->IsKnown()) {
                        const float fCheckDistance = fCombatDetectionLostCheckKnownDistance.uValue.f;
                        if (FUN_1410b6ad0(apMember, pTarget->LastKnownLocation) < fCheckDistance * fCheckDistance) {
                            BSPathingLocation memberPathingLocation;
                            FUN_140768570(DAT_1458cd038, &memberPathingLocation, apMember);
                            if (FUN_1410b4720(memberPathingLocation, pTarget->LastKnownLocation.Point))
                                pTarget->SetLost(true);
                            FUN_1424891c0(&memberPathingLocation);
                        }
                    }
                }

                if (apDetectionState->DetectionLevel.Highest() == 0) {
                    if (apDetectionState->nDetectionType == 1) {
                        if (DAT_145ac7a08 - pTarget->fLastAttackTimeStamp.fTimeStamp >
                                fCombatDetectionAttackDuplicateTimeThreshold.uValue.f ||
                            DistanceSquared(pTarget->LastAttackLocation.Point, apDetectionState->DetectedEventLocation) >
                                fCombatDetectionAttackDuplicateDistanceThreshold.uValue.f *
                                    fCombatDetectionAttackDuplicateDistanceThreshold.uValue.f) {
                            pTarget->SetLastAttack(BGSWorldLocation(
                                FUN_141031a00(apMember, pTarget, NiPoint3(apDetectionState->DetectedEventLocation),
                                              apDetectionState->DetectionLevel.sVisualLevel >= 0),
                                targetWorldLoc.pSpace));
                            pTarget->fStealthPoints =
                                NiMin(pTarget->fStealthPoints, fCombatStealthPointAttackedMaxValue.uValue.f);
                            if (uiSearchCount > 0)
                                AddSearchLocation(apTarget, pTarget->LastAttackLocation,
                                                  CombatSearchLocation::TYPE_ATTACK,
                                                  apDetectionState->DetectionLevel.sVisualLevel >= 0
                                                      ? fCombatSearchLocationAttackSeenRadius.uValue.f
                                                      : fCombatSearchLocationAttackHeardRadius.uValue.f,
                                                  -FLT_MAX);
                        }
                    } else {
                        if (DAT_145ac7a08 - pTarget->fLastDetectedEventTimeStamp.fTimeStamp >
                                fCombatDetectionEventDuplicateTimeThreshold.uValue.f ||
                            DistanceSquared(pTarget->LastDetectedEventLocation.Point,
                                            apDetectionState->DetectedEventLocation) >
                                fCombatDetectionEventDuplicateDistanceThreshold.uValue.f *
                                    fCombatDetectionEventDuplicateDistanceThreshold.uValue.f) {
                            pTarget->SetLastDetectedEvent(
                                BGSWorldLocation(apDetectionState->DetectedEventLocation, targetWorldLoc.pSpace));
                            pTarget->fStealthPoints =
                                NiMin(pTarget->fStealthPoints, fCombatStealthPointDetectedEventMaxValue.uValue.f);
                            if (uiSearchCount > 0)
                                AddSearchLocation(apTarget, pTarget->LastDetectedEventLocation,
                                                  CombatSearchLocation::TYPE_EVENT,
                                                  apDetectionState->DetectionLevel.sVisualLevel >= 0
                                                      ? fCombatSearchLocationEventSeenRadius.uValue.f
                                                      : fCombatSearchLocationEventHeardRadius.uValue.f,
                                                  -FLT_MAX);
                        }
                    }
                }

                pTarget->SetSuspected(DAT_145ac7a08 - pTarget->fLastKnownTimeStamp.fTimeStamp <
                                          fCombatDetectionSuspectedKnownTimeLimit.uValue.f ||
                                      DAT_145ac7a08 - pTarget->fLastAttackTimeStamp.fTimeStamp <
                                          fCombatDetectionSuspectedAttackTimeLimit.uValue.f);
                pTarget->SetConfirmed(pTarget->IsConfirmed() || pTarget->fLastDetectedTimeStamp.fTimeStamp != -FLT_MAX ||
                                     (pTarget->IsSuspected() &&
                                      pTarget->fLastAttackTimeStamp.fTimeStamp - pTarget->fSuspectedTimeStamp.fTimeStamp >
                                          fCombatDetectionConfirmedAttackTime.uValue.f));

                if (uiSearchCount > 0 && bWasLost && !pTarget->IsLost() && apMember != (Actor*)DAT_1459d6fd0 &&
                    FUN_140dff2b0(apMember))
                    FUN_141022e80(DAT_145a5c978, apMember, apTarget, 5, bPreviouslyDetected ? 0x49 : 0x45, true, -1.0f);

                ePriority = DETECTION_PRIORITY_NORMAL;
                CombatController* pCombatController = (CombatController*)apMember->pCombatController;
                if (pCombatController && pCombatController->hTarget.iBits == pTarget->hActor.iBits) {
                    FUN_14108e730(pCombatController->pCombatState, apTarget, apDetectionState);
                    ePriority = apTarget == (Actor*)DAT_1459d6fd0 ? DETECTION_PRIORITY_CRITICAL : DETECTION_PRIORITY_HIGH;
                } else if (apTarget != (Actor*)DAT_1459d6fd0 && hmember.iBits != pTarget->hDetectingMember.iBits) {
                    const float fDistanceSquared = FUN_1410b6a90(apMember, apTarget);
                    if (fDistanceSquared >
                        fCombatDetectionLowPriorityDistance.uValue.f * fCombatDetectionLowPriorityDistance.uValue.f)
                        ePriority = DETECTION_PRIORITY_LOW;
                    else if (fDistanceSquared > fCombatDetectionVeryLowPriorityDistance.uValue.f *
                                                    fCombatDetectionVeryLowPriorityDistance.uValue.f)
                        ePriority = DETECTION_PRIORITY_VERY_LOW;
                }
            }
        }
    }
    return (DETECTION_PRIORITY)ePriority;
}
}   // namespace f4m_141027800
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
