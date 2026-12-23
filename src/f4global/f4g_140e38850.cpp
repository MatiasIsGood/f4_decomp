#include "AIProcess.h"
#include "Actor.h"

class BGSKeyword;
class ProcessLists;
class TES;
class TESFurniture;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum IO_TASK_PRIORITY {};
enum SIT_SLEEP_STATE { kSleeping = 7 };

struct SubgraphHandle {
    uint64_t handle;
};

template <> class BSTSmallArray<SubgraphHandle, 2> {
    uint32_t capacity;
    union {
        SubgraphHandle* heapData;
        SubgraphHandle inlineData[2];
    };
    uint32_t size;
};

// src: modding community (MiddleHighProcessData fields used here)
struct MiddleHighProcessData {
    unsigned char otherAIData[0x2b8];
    BSTSmallArray<SubgraphHandle, 2>* pSubgraphHandles;
    unsigned char otherAnimationData[0x3a8 - 0x2c0];
    ObjectRefHandle occupiedFurniture;
    unsigned char otherFurnitureData[0x4b8 - 0x3ac];
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
};

struct SitSleepQueries {
    void* otherFunctions[36];
    SIT_SLEEP_STATE (*GetSitSleepState)(const ActorState*);
};

struct FurnitureKeywordQueries {
    void (*Destroy)(IKeywordFormBase*, unsigned int);
    bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
};

class RetainedFurniture {
public:
    explicit RetainedFurniture(TESObjectREFR* apFurniture) : pFurniture(apFurniture) {}
    ~RetainedFurniture()
    {
        if (pFurniture) {
            static_cast<BSHandleRefObject*>(pFurniture)->DecRefCount();
        }
    }
private:
    TESObjectREFR* pFurniture;
};

extern TES* DAT_145aa4288;
extern ProcessLists* DAT_1458cee98;
extern const unsigned int DAT_1438cce04;
extern const float DAT_142c66a44;

IO_TASK_PRIORITY FUN_1400f8b00(TES*, const TESObjectCELL*, NiPoint3*);
ActorHandle* FUN_140d89690(Actor*, ActorHandle*);
bool FUN_140f11090(const ProcessLists*, const ActorHandle&);
bool FUN_140f91e50(const Actor&, const BSTSmallArray<SubgraphHandle, 2>&, const IO_TASK_PRIORITY&);
bool FUN_14000ab60(ObjectRefHandle&, TESObjectREFR*&);
void FUN_140e7ac10(AIProcess*, Actor&, TESObjectREFR*);
bool FUN_140f925f0(Actor&, bool);
bool FUN_14047c9a0(const TESObjectREFR*);
bool FUN_140315110(TESFurniture*);
void FUN_140e78c70(AIProcess*, Actor&);
void FUN_140e768d0(AIProcess*, float);
const BGSKeyword* FUN_1401e29d0();
ObjectRefHandle* FUN_1409cb3b0(ObjectRefHandle*, const Actor&);
bool FUN_14040c750(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
void FUN_140e63a00(Actor&, TESObjectREFR* const&);
void FUN_140e0eaa0(Actor*, bool, bool, bool);

inline TESFurniture* GetFurnitureBase(const TESObjectREFR& arObject)
{
    return reinterpret_cast<TESFurniture*>(arObject.data.pObjectReference);
}

inline bool IsInInteractionSetupQueue(Actor& arActor)
{
    // Q14: Read the process lists before acquiring the actor handle.
    const ProcessLists* pProcessLists = DAT_1458cee98;
    ActorHandle hActor;
    const ActorHandle& rHandle = *FUN_140d89690(&arActor, &hActor);
    return FUN_140f11090(pProcessLists, rHandle);
}

// src: PC_PDB_2019 0x140e38850
bool FUN_140e38850(AIProcess* apProcess, Actor& arActor, bool abAlwaysPerform)
{
    bool bPerformed = false;
    const IO_TASK_PRIORITY ePriority = FUN_1400f8b00(DAT_145aa4288, arActor.pParentCell, nullptr);
    if (apProcess->pMiddleHigh && (abAlwaysPerform || apProcess->pMiddleHigh->queuedInstantInteractionAnimation)) {
        if (abAlwaysPerform || !IsInInteractionSetupQueue(arActor)) {
            enum { kInteractionSubgraph = 5 };
            if (FUN_140f91e50(arActor, apProcess->pMiddleHigh->pSubgraphHandles[kInteractionSubgraph], ePriority)) {
                TESObjectREFR* pResolved = nullptr;
                TESFurniture* pBed = nullptr;
                FUN_14000ab60(apProcess->pMiddleHigh->occupiedFurniture, pResolved);
                TESObjectREFR* const pFurniture = pResolved;
                // The event helper borrows the resolved pointer. Keep ownership in the scoped reference.
                const RetainedFurniture retainFurniture(pFurniture);
                if (!pFurniture || pFurniture->eModelState != 1) {
                    apProcess->pMiddleHigh->queuedInstantInteractionAnimation = false;
                    if (pFurniture) {
                        FUN_140e7ac10(apProcess, arActor, pFurniture);
                        enum { kInstantInteractionFlags = 0x20000 };
                        arActor.uiFlags |= kInstantInteractionFlags;
                        if (FUN_140f925f0(arActor, true)) {
                            pBed = FUN_14047c9a0(pFurniture) ? GetFurnitureBase(*pFurniture) : nullptr;
                            if (pBed && FUN_140315110(pBed)) {
                                FUN_140e78c70(apProcess, arActor);
                            }
                            const ActorState& rState = arActor;
                            const auto* pSleepQueries = *reinterpret_cast<const SitSleepQueries* const*>(&rState);
                            if (pSleepQueries->GetSitSleepState(&rState) == kSleeping) {
                                FUN_140e768d0(apProcess, DAT_142c66a44);
                            }
                            bPerformed = true;
                            const BGSKeyword* pKeyword = FUN_1401e29d0();
                            const IKeywordFormBase& rKeywords = *pFurniture;
                            const auto* pQueries = *reinterpret_cast<const FurnitureKeywordQueries* const*>(&rKeywords);
                            if (pQueries->HasKeyword(&rKeywords, pKeyword, nullptr)) {
                                ObjectRefHandle hArmor;
                                if (FUN_1409cb3b0(&hArmor, arActor)->iBits != DAT_1438cce04) {
                                    FUN_14040c750(pFurniture, &arActor, nullptr, 1, false, false, false);
                                }
                            }
                            apProcess->pMiddleHigh->queuedModifyInitialAnimationPose = false;
                            FUN_140e63a00(arActor, pResolved);
                        }
                    }
                    if (!bPerformed) {
                        FUN_140e0eaa0(&arActor, true, true, true);
                    }
                }
            }
        }
    }
    return bPerformed;
}


