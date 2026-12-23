#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "Setting.h"
#include "AIProcess.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "BSReadWriteLock.h"

class ActorKnowledge;
class BGSScene;
class BGSStoryEventManager;
class BSFaceGenAnimationData;
class BSFixedString;
class BSPathingFaceTarget;
class NiAVObject;
class PlayerCamera;
class UI;
class bhkCharacterController;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// Only the slots used in the tracking pass are named.
struct ActorVirtuals {
    void* slots000[0x4e];
    bool (*IsTalking)(const TESObjectREFR*); // slot 0x4e (+0x270)
    void* slots278[0xd];
    BGSScene* (*GetCurrentScene)(const TESObjectREFR*); // slot 0x5c (+0x2e0)
    void* slots2e8[0x1e];
    NiPoint3* (*GetLookingAtLocation)(const TESObjectREFR*,
                                      NiPoint3*); // slot 0x7b (+0x3d8), result through the hidden pointer
    void* slots3e0[0x10];
    NiAVObject* (*Get3D)(const TESObjectREFR*); // slot 0x8c (+0x460)
    void* slots468[0x33];
    bool (*IsDead)(const Actor*, bool); // slot 0xc0 (+0x600)
};
inline const ActorVirtuals* Virtuals(const TESObjectREFR* apRef) {
    return *reinterpret_cast<const ActorVirtuals* const*>(apRef);
}

struct IMovementStateVirtuals {
    void* slots00[0xd];
    float (*DoGetMovementLength)(const IMovementState*); // slot 0xd (+0x68)
};
struct AnimationGraphVirtuals {
    void* slots00[0x15];
    bool (*GetGraphVariableImplBool)(const IAnimationGraphManagerHolder*, const BSFixedString&,
                                     bool&); // slot 0x15 (+0xa8)
};
struct MovementControllerVirtuals {
    void* slots00[3];
    void* (*GetInterfaceByName)(MovementControllerNPC*, const BSFixedString&); // slot 3 (+0x18)
};
struct MovementInterfaceVirtuals {
    void* slots00[1];
    BSPathingFaceTarget* (*GetFaceTarget)(void*); // slot 1 (+0x8)
};

struct RACE_DATA {
    float fHeight[2];    // 0x0
    NiPoint3 kWeight[2]; // 0x8
    unsigned int iFlags; // 0x20 (the flag test uses a logical shift)
    float fAccelerate;   // 0x24
    float fDecelerate;   // 0x28
    int eRaceSize;       // 0x2c
};
class TESRace {
  public:
    bool AllowsHeadTracking() const { return (Data.iFlags >> 15) & 1; }
    char baseAndComponents[0x180];
    RACE_DATA Data; // 0x180
};
class TESPackage {
  public:
    char baseForm[0x20];
    unsigned int iPackFlags; // 0x20
    char cPackType;          // 0x24
};
class bhkCharacterController {
  public:
    char state[0x37c];
    float fLODDistance; // 0x37c
};
class DetectionState {
  public:
    char state[0x4c];
    short sLevel;     // 0x4c
    short sPrevLevel; // 0x4e
};
class PlayerCharacter : public Actor {
  public:
    char playerState[0xcf2 - sizeof(Actor)];
    unsigned char byCharGenFlag; // 0xcf2
};
class NiAVObjectView {
  public:
    char object[0xa0];
    NiPoint3 m_kWorldTranslate; // 0xa0 (m_kWorld.m_Translate)
};
struct BGSHelloEvent {
    char data[0x10];
};

// These member calls pass the process or actor first. The enum arguments use 32-bit registers.
extern void FUN_140e3c5f0(AIProcess* self, Actor* apActor);
extern void FUN_140e3c6b0(AIProcess* self, Actor& arActor);
extern bhkCharacterController* FUN_140e72d50(AIProcess* self);
extern float FUN_140e3a420(const AIProcess* self);
extern void FUN_140e3a450(AIProcess* self, float afTime);
extern int FUN_140e45df0(const AIProcess* self);
// by-value handle results come back through the hidden pointer (the process pointer comes first)
extern ObjectRefHandle* FUN_140e45db0(const AIProcess* self, ObjectRefHandle* apResult, int aType);
extern ObjectRefHandle* FUN_140e45d60(const AIProcess* self, ObjectRefHandle* apResult);
extern float FUN_140e43eb0(const AIProcess* self);
extern void FUN_140e43ed0(AIProcess* self, float afTime);
extern TESPackage* FUN_140e2a710(AIProcess* self);
extern ActorKnowledge* FUN_140e46390(AIProcess* self, Actor* apOwner, Actor* apTarget);
extern DetectionState* FUN_140f5d620(ActorKnowledge* self, int aePriority);
extern bool FUN_140e3b270(const AIProcess* self);
extern bool FUN_140e3b300(const AIProcess* self);
extern void FUN_140e45440(AIProcess* self, Actor* apForActor);
extern NiAVObject* FUN_140405e50(const TESObjectREFR* self);
extern BSFaceGenAnimationData* FUN_140e703c0(AIProcess* self, Actor& arActor);
extern float FUN_14040f6f0(const TESObjectREFR* self, const TESObjectREFR* apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight);
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern void FUN_140e45b70(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
extern bool FUN_140dff2b0(const Actor* self);
extern bool FUN_1408a0ac0(const CombatController* self, NiPoint3& arViewLocation);
extern bool FUN_140e45cc0(const AIProcess* self);
extern float FUN_141b12e50(float aMin, float aMax);
extern bool FUN_140db86e0(const Actor* self);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern float FUN_140dc1460(Actor*, TESObjectREFR*);
extern bool FUN_140db62f0(Actor* self, const TESObjectREFR& arRef, bool abCheckLineOfSight);
struct ProcessLists {
    char processState[0x40];
    ActorHandle* handles;
    size_t capacity;
    unsigned count;
};
struct TargetVisitor {
    Actor* query;
    float* score;
    NiPointer<TESObjectREFR>* best;
    unsigned FUN_140dc81e0(unsigned, unsigned*);
};
struct TargetEntry {
    unsigned key, value;
    TargetEntry* next;
};
struct TargetIterator {
    static bool empty(TargetEntry* it, TargetEntry* end) { return it < end && !it->next; }
};
struct ReadGuard {
    BSReadWriteLock* held;
    ReadGuard(BSReadWriteLock& l) : held(&l) { held->LockForRead(); }
    void release() {
        if (held) {
            held->UnlockRead();
            held = 0;
        }
    }
};
struct EntryMap {
    char flags[12];
    unsigned capacity;
    char allocator[0x18];
    TargetEntry* entries;
};
struct TargetTable {
    BSReadWriteLock lock;
    EntryMap map;
};
struct TargetManager {
    char state[0x230];
    TargetTable table;
};
extern PlayerCharacter* DAT_145aa4388;
extern ProcessLists* DAT_1458cee98;
extern TargetManager* DAT_1459d64c8;
// The member receives the querying actor before the output reference.
// @f4-second-body 0x140dc2180
void FUN_140dc2180(Actor* self, NiPointer<TESObjectREFR>& aspCurrentBestTarget) {
    float fcurrentHighestTrackingScore = -1.0f;
    NiPointer<TESObjectREFR> spbest;
    if (DAT_145aa4388 && FUN_140db62f0(self, *DAT_145aa4388, true)) {
        float weight = FUN_140dc1460(self, DAT_145aa4388);
        if (weight > fcurrentHighestTrackingScore) {
            fcurrentHighestTrackingScore = weight;
            Actor* player = DAT_145aa4388;
            spbest = player;
        }
    }
    for (unsigned i = 0; i < DAT_1458cee98->count; ++i) {
        const ActorHandle& id = DAT_1458cee98->handles[i];
        NiPointer<Actor> spactor;
        FUN_140023870(id, spactor);
        Actor* resolved = spactor;
        if (resolved) {
            if (FUN_140db62f0(self, *resolved, true)) {
                float weight = FUN_140dc1460(self, resolved);
                if (weight > fcurrentHighestTrackingScore) {
                    fcurrentHighestTrackingScore = weight;
                    spbest = static_cast<Actor*>(spactor);
                }
            }
        }
    }
    TargetVisitor visit = {self, &fcurrentHighestTrackingScore, &spbest};
    TargetTable* table = &DAT_1459d64c8->table;
    ReadGuard guard(table->lock);
    EntryMap& map = table->map;
    TargetEntry *it = 0, *limit = 0;
    if (map.entries) {
        it = map.entries;
        limit = it + map.capacity;
        while (TargetIterator::empty(it, limit))
            ++it;
    }
    TargetEntry* end = map.entries ? map.entries + map.capacity : 0;
    unsigned action = 1;
    while (it != end && action == 1) {
        unsigned key = it->key;
        unsigned value = it->value;
        action = visit.FUN_140dc81e0(key, &value);
        do {
            ++it;
        } while (it < limit && !it->next);
    }
    guard.release();
    if (spbest)
        aspCurrentBestTarget = spbest;
}

extern ActorMover* FUN_140dadfb0(const Actor* self);
extern bool FUN_140f20d70(const ActorMover* self);
extern bool FUN_140d72c90(Actor* self, int aeFalloutType);
extern BGSLocation* FUN_14040eff0(const TESObjectREFR* self);
extern BGSHelloEvent* FUN_1407e7380(BGSHelloEvent* self, BGSLocation* apLocation, TESObjectREFR* apActor1,
                                    TESObjectREFR* apActor2);
extern BGSStoryEventManager& FUN_14038ad70();
extern unsigned int FUN_1407ed840(BGSStoryEventManager* self, unsigned int auiIndex, const void* apEvent);
extern void FUN_140e451f0(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
// The node is read through its world translation at offset 0xa0.
extern NiAVObjectView* FUN_1403f6ce0(const TESObjectREFR* self);
extern bool FUN_140db05a0(const Actor* self, float afMinDist, float afMaxDist, float afTimeAhead,
                          NiPoint3A& arOutLookAtPoint);
extern const BSFixedString& FUN_14204b8b0();
extern bool FUN_142042160(UI* self, const BSFixedString& aMenuName);
extern bool FUN_14124e7f0(const PlayerCamera* self, unsigned int auiState);
extern bool FUN_140e3c5b0(const AIProcess* self);
extern bool FUN_140e3c710(const AIProcess* self);
extern bool FUN_142534a00(const BSPathingFaceTarget* self, const IMovementState& arState);
extern bool FUN_140d89cd0(Actor* self);
extern void FUN_140e3c660(AIProcess* self, Actor& arActor, const NiPoint3& arTarget);
extern bool FUN_140dae940(Actor* self, NiPoint3 aTargetPoint, float afAngleTolerance);
extern void FUN_140e3c550(AIProcess* self, Actor* apActor, const NiPoint3& arTarget);

extern Actor* DAT_1459d6fd0;
extern ObjectRefHandle DAT_145aa4390;
extern ObjectRefHandle DAT_1438cce04;
extern float DAT_145b5b6d0;
extern unsigned int DAT_145ac66d4;
extern UI* DAT_1458d0898;
extern PlayerCamera* DAT_1458ceb28;
extern const BSFixedString DAT_1458d5218;
extern const BSFixedString DAT_146594890;
extern unsigned int DAT_14374ab78;
extern float DAT_14371b0d8;
extern float DAT_14371b078;
extern float DAT_14371c518;
extern float DAT_14371c530;
extern float DAT_1437929a0;
extern float DAT_1437929b8;
extern float DAT_14371b1f8;
extern bool DAT_143792970;
extern SettingT<INISettingCollection> fPathLookAtPointTimeSC;
extern SettingT<INISettingCollection> fMaxPathLookAtPointDistSC;
extern SettingT<INISettingCollection> fMinPathLookAtPointDistSC;

inline bool GetHeadTracking(const Actor* apActor) {
    return apActor->bHeadTracking;
}
inline TESRace* GetRace(const Actor* apActor) {
    return apActor->pRace;
}
inline void ClearLookAt(Actor* apActor) {
    if (GetRace(apActor)->AllowsHeadTracking())
        FUN_140e3c5f0(apActor->pCurrentProcess, apActor);
}
inline float GetHeadTrackDistance(const Actor* apActor) {
    return GetRace(apActor)->Data.eRaceSize == 3 ? DAT_14371b0d8 : DAT_14371b078;
}
inline unsigned int& Flags(Actor* apActor) {
    return *reinterpret_cast<unsigned int*>(apActor->m_uFlags);
}
inline bool IsFlagSet(unsigned flags, unsigned bit) {
    return (flags >> bit) & 1;
}
inline Actor* AsActor(TESObjectREFR* apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

inline NiAVObject* Get3D(Actor* actor, NiAVObject*& object) {
    return object ? object : (object = FUN_140405e50(actor));
}

// The shared Actor declaration omits this method. Its first argument is the actor.
// src: PC_PDB_2019 0x140dc15f0
void ProcessTracking(Actor* self, float afDelta, NiAVObject* ap3d) {
    if (!GetHeadTracking(self)) {
        ClearLookAt(self);
        FUN_140e3c6b0(self->pCurrentProcess, *self);
        return;
    }
    bool bFaceTargetSet = false;
    const float fMaxDistance = GetHeadTrackDistance(self);
    bhkCharacterController* pController = self->pCurrentProcess ? FUN_140e72d50(self->pCurrentProcess) : 0;
    if (self != DAT_1459d6fd0 && pController &&
        (pController->fLODDistance < 0.0f || pController->fLODDistance > fMaxDistance)) {
        ClearLookAt(self);
        FUN_140e3c6b0(self->pCurrentProcess, *self);
        return;
    }
    self->fUpdateTargetTimer -= afDelta;
    FUN_140e3a450(self->pCurrentProcess, FUN_140e3a420(self->pCurrentProcess) - afDelta);

    ObjectRefHandle htTarget = DAT_1438cce04;
    BGSScene* pScene = Virtuals(self)->GetCurrentScene(self);
    if (!(DAT_145aa4388->byCharGenFlag & 4) && pScene) {
        const int eType = FUN_140e45df0(self->pCurrentProcess);
        if (eType == 4) {
            ObjectRefHandle htScript;
            FUN_140e45db0(self->pCurrentProcess, &htScript, eType);
            if (htScript.iBits != DAT_1438cce04.iBits && !Virtuals(self)->IsTalking(self) &&
                !IsFlagSet(self->uiMoreFlags, 3)) {
                htTarget = htScript;
                float fTimer = FUN_140e43eb0(self->pCurrentProcess);
                if (fTimer < 0.0f) {
                    ObjectRefHandle htdefault;
                    FUN_140e45db0(self->pCurrentProcess, &htdefault, 0);
                    if (htdefault.iBits != DAT_1438cce04.iBits)
                        htTarget = htdefault;
                    if (fTimer < DAT_14371c518) {
                        FUN_140e43ed0(self->pCurrentProcess, DAT_14371c530);
                        fTimer = DAT_14371c530;
                    }
                }
                fTimer -= DAT_145b5b6d0;
                FUN_140e43ed0(self->pCurrentProcess, fTimer);
            } else {
                ObjectRefHandle htCurrent;
                htTarget = *FUN_140e45d60(self->pCurrentProcess, &htCurrent);
            }
        }
    }
    if (htTarget.iBits == DAT_1438cce04.iBits) {
        ObjectRefHandle htCurrent;
        htTarget = *FUN_140e45d60(self->pCurrentProcess, &htCurrent);
    }

    const bool bInDialogue =
        FUN_140e2a710(self->pCurrentProcess) && FUN_140e2a710(self->pCurrentProcess)->cPackType == 2;
    if (htTarget.iBits == DAT_145aa4390.iBits && DAT_145aa4388 && self->pCurrentProcess &&
        self->pCurrentProcess->ucProcessLevel == 0) {
        ActorKnowledge* pKnowledge = FUN_140e46390(self->pCurrentProcess, self, DAT_145aa4388);
        if (pKnowledge) {
            DetectionState* pDetection = FUN_140f5d620(pKnowledge, 3);
            if (pDetection) {
                short sLevel = pDetection->sPrevLevel;
                if (pDetection->sLevel > sLevel)
                    sLevel = pDetection->sLevel;
                if (sLevel <= 0 && !FUN_140e3b270(self->pCurrentProcess) && !bInDialogue &&
                    !FUN_140e3b300(self->pCurrentProcess)) {
                    FUN_140e45440(self->pCurrentProcess, self);
                    ObjectRefHandle htCurrent;
                    htTarget = *FUN_140e45d60(self->pCurrentProcess, &htCurrent);
                }
            }
        }
    }

    if (Get3D(self, ap3d)) {
        if (!IsFlagSet(Flags(self), 21))
            Flags(self) |= 1 << 21;
        if ((self->nVisFlags & 7) != 7)
            Flags(self) &= ~(1 << 21);
        BSFaceGenAnimationData* pFaceData = FUN_140e703c0(self->pCurrentProcess, *self);
        const float fDistance = GetHeadTrackDistance(self);
        if (pFaceData && FUN_14040f6f0(DAT_145aa4388, self, false, false, true) > fDistance * fDistance) {
            ClearLookAt(self);
        } else {
            NiPointer<TESObjectREFR> sphtTarget;
            FUN_14000ab60(htTarget, sphtTarget);
            Actor* pTargetActor = sphtTarget ? AsActor(sphtTarget) : 0;
            if (pTargetActor && Virtuals(pTargetActor)->IsDead(pTargetActor, true) &&
                !Virtuals(pTargetActor)->Get3D(pTargetActor)) {
                FUN_140e45b70(self->pCurrentProcess, self, pTargetActor);
                sphtTarget = 0;
            }
            // The aligned point starts at a 16-byte boundary in the frame.
            __declspec(align(16)) NiPoint3A htTargetLoc(NiPoint3::ZERO);
            bool bHasTarget = false;
            if (self->pCombatController && FUN_140dff2b0(self)) {
                bHasTarget = FUN_1408a0ac0(self->pCombatController, htTargetLoc);
                sphtTarget = 0;
            } else {
                if (self != DAT_1459d6fd0 && self->fUpdateTargetTimer <= 0.0f) {
                    ++DAT_145ac66d4;
                    if (FUN_140e45cc0(self->pCurrentProcess)) {
                        self->fUpdateTargetTimer = FUN_141b12e50(DAT_1437929a0, DAT_1437929b8);
                        NiPointer<TESObjectREFR> spcurrentBestTarget;
                        if (FUN_140db86e0(self) && sphtTarget) {
                            FUN_140e45440(self->pCurrentProcess, self);
                            FUN_140e3a450(self->pCurrentProcess, DAT_14371b1f8);
                            sphtTarget = 0;
                        } else {
                            FUN_140dc2180(self, spcurrentBestTarget);
                            if (!Virtuals(self)->GetCurrentScene(self) && spcurrentBestTarget != sphtTarget &&
                                FUN_140f20d70(FUN_140dadfb0(self)) && !FUN_140d72c90(self, 1) &&
                                spcurrentBestTarget && spcurrentBestTarget != DAT_1459d6fd0 &&
                                AsActor(spcurrentBestTarget) &&
                                !Virtuals(spcurrentBestTarget)->GetCurrentScene(spcurrentBestTarget)) {
                                BGSHelloEvent actorhelloevent;
                                FUN_1407e7380(&actorhelloevent, FUN_14040eff0(self), self, spcurrentBestTarget);
                                FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab78, &actorhelloevent);
                            }
                            if (spcurrentBestTarget) {
                                sphtTarget = spcurrentBestTarget;
                                FUN_140e451f0(self->pCurrentProcess, self, spcurrentBestTarget);
                                FUN_140e3a450(self->pCurrentProcess, DAT_14371b1f8);
                            } else if (sphtTarget && !FUN_140db62f0(self, *sphtTarget, true)) {
                                FUN_140e45440(self->pCurrentProcess, self);
                                FUN_140e3a450(self->pCurrentProcess, DAT_14371b1f8);
                                sphtTarget = 0;
                            }
                        }
                    }
                }
                htTargetLoc = sphtTarget ? sphtTarget->data.Location : NiPoint3::ZERO;
                const unsigned int uiLifeState = self->nLifeState;
                bool bDead = false;
                if (uiLifeState - 1 <= 4 || uiLifeState >= 8)
                    bDead = true;
                const bool bSkipTarget = DAT_143792970 ? true : bDead;
                TESBoundObject* pBaseObject = sphtTarget ? sphtTarget->data.pObjectReference : 0;
                if (!bSkipTarget && sphtTarget && sphtTarget != self &&
                    !(pBaseObject && reinterpret_cast<TESForm*>(pBaseObject)->cFormType == 0x20)) {
                    if (pTargetActor) {
                        NiPoint3 lookingAt;
                        htTargetLoc = *Virtuals(pTargetActor)->GetLookingAtLocation(pTargetActor, &lookingAt);
                    } else {
                        NiAVObjectView* pLookAtNode = FUN_1403f6ce0(sphtTarget);
                        if (pLookAtNode)
                            htTargetLoc = pLookAtNode->m_kWorldTranslate;
                    }
                    bHasTarget = GetRace(self)->AllowsHeadTracking();
                }
            }
            if (!bHasTarget) {
                const float timeAhead = fPathLookAtPointTimeSC.Float();
                const float maxDistance = fMaxPathLookAtPointDistSC.Float();
                IMovementState* pMovementState = self;
                const float movement = (*reinterpret_cast<const IMovementStateVirtuals* const*>(pMovementState))
                                           ->DoGetMovementLength(pMovementState);
                bHasTarget = FUN_140db05a0(self, fMinPathLookAtPointDistSC.Float() + movement, maxDistance,
                                           timeAhead, htTargetLoc);
            }
            UI* ui = DAT_1458d0898;
            const bool bLooksMenu = FUN_142042160(ui, FUN_14204b8b0());
            if (bHasTarget && (self != DAT_1459d6fd0 || FUN_14124e7f0(DAT_1458ceb28, 12) ||
                               Virtuals(self)->GetCurrentScene(self) || bLooksMenu)) {
                if (IsFlagSet(Flags(self), 22)) {
                    bool boutOfRange = false;
                    if (GetRace(self)->AllowsHeadTracking()) {
                        if (FUN_140e3c5b0(self->pCurrentProcess)) {
                            if (FUN_140e3c710(self->pCurrentProcess) && self->spMovementController.pPtr) {
                                MovementControllerNPC* pMovementController = self->spMovementController.pPtr;
                                void* pInterface = (*reinterpret_cast<const MovementControllerVirtuals* const*>(
                                                        pMovementController))
                                                       ->GetInterfaceByName(pMovementController, DAT_146594890);
                                if (pInterface) {
                                    BSPathingFaceTarget* pFaceTarget =
                                        (*reinterpret_cast<const MovementInterfaceVirtuals* const*>(pInterface))
                                            ->GetFaceTarget(pInterface);
                                    boutOfRange = !FUN_142534a00(pFaceTarget, *static_cast<IMovementState*>(self));
                                }
                            }
                            if (!boutOfRange) {
                                IAnimationGraphManagerHolder* pHolder = self;
                                (*reinterpret_cast<const AnimationGraphVirtuals* const*>(pHolder))
                                    ->GetGraphVariableImplBool(pHolder, DAT_1458d5218, boutOfRange);
                            }
                        }
                        if (boutOfRange && FUN_140d89cd0(self)) {
                            if (sphtTarget && !FUN_140f20d70(FUN_140dadfb0(self))) {
                                FUN_140e3c660(self->pCurrentProcess, *self, htTargetLoc);
                                bFaceTargetSet = true;
                            } else {
                                FUN_140dae940(self, htTargetLoc, 1.17549435e-38f);
                            }
                        }
                    }
                }
                if (GetRace(self)->AllowsHeadTracking())
                    FUN_140e3c550(self->pCurrentProcess, self, htTargetLoc);
            } else {
                ClearLookAt(self);
            }
        }
    }
    if (!bFaceTargetSet)
        FUN_140e3c6b0(self->pCurrentProcess, *self);
}
