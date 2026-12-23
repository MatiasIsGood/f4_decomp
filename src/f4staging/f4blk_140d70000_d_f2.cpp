// src/f4staging/f4blk_140d70000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include <math.h>
#include <float.h>

// @f4 0x140d7d980
namespace f4m_140d7d980 {
class bhkCharacterController
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45();
    virtual bool RemoveFromCurrentWorld();

    bool TestFlag(unsigned int aiBit) const { return (iFlags >> aiBit) & 1; }

    char pad_008[0x300 - 0x8];
    unsigned int iFlags;
    char pad_304[0x328 - 0x304];
    float fFallStartHeight;
    float fFallTime;
};

extern bhkCharacterController* FUN_140e72d50(AIProcess* self);
extern bhkCharacterController* FUN_140d8cd80(Actor* self, float afDeltaTime, const NiPoint3& arDeltaMove, bool abDefer);
extern float FUN_140d86f30(const Actor* self, const NiPoint3& arPoint, TESObjectCELL* apCell,
                           BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterHandle);
extern void FUN_140dc8410(bhkCharacterController& arCon);
extern const NiPoint3 DAT_145c08da0;
extern const float DAT_142c97370;
extern const float DAT_142c4b198;

// src: PC_PDB_2019 0x140d7d980
// Actor::SettleActorAtLocation
bool FUN_140d7d980(Actor* self)
{
    TESObjectCELL* pCell = self->pParentCell;
    bhkCharacterController* pController = self->pCurrentProcess ? FUN_140e72d50(self->pCurrentProcess) : 0;
    bool bSettled = false;
    if (pController)
    {
        bool bWasInWorld = pController->RemoveFromCurrentWorld();
        for (int i = 0; i < 100 && !bSettled; ++i)
        {
            FUN_140d8cd80(self, DAT_142c97370, DAT_145c08da0, false);
            pController->fFallStartHeight = 0.0f;
            pController->fFallTime = 0.0f;
            const NiPoint3& rLocation = self->data.Location;
            bSettled = FUN_140d86f30(self, rLocation, pCell, 0) >= 0.7f ||
                       (pController->TestFlag(8) && fabsf(rLocation.z - self->data.Location.z) < DAT_142c4b198);
        }
        if (bWasInWorld)
            FUN_140dc8410(*pController);
    }
    return bSettled;
}
}   // namespace f4m_140d7d980

// @f4 0x140d7dba0
namespace f4m_140d7dba0 {
class Actor;
class BGSSoundOutput;
class DialogueResponse;

class TESTopicInfo {
public:
    bool QHasCustomOutputModel() const;
    BGSSoundOutput* GetSoundOutputModel() const;
};
class DialogueItem {
public:
    char itemData[0x18];
    TESTopicInfo* pInfo;
    DialogueResponse* GetCurrentResponse() const;
};
struct ReplayDelayArray {
    char arrayData[0x18];
    unsigned size;
};
class AIProcess {
public:
    void UpdateKnockState(Actor& arActor);
    bool IsPCapLineFired() const;
    void SetPCapVoiceFailsafeTimer(float afTime);
    DialogueItem* GetGreetingInfo();
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall);
    void SetPlayingPCap(bool abPlaying);
};
struct UpdateReplayDelay {};
extern void FUN_140dd0640(ReplayDelayArray* self, UpdateReplayDelay* apFunctor, void* apArg);
extern float DAT_145b5b6d0;
extern ReplayDelayArray* FUN_140e352b0(AIProcess* self);
extern float FUN_140e43ef0(const AIProcess* self);

struct NiAVObject {
    char objectData[0x28];
    void* pParent;
};

class TESObjectREFR {
public:
    virtual void UpdateAnimation(float afDelta);
    NiAVObject* Get3D() const {
        typedef NiAVObject* (*Fn)(const TESObjectREFR*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void* const* const*>(this))[0x460 / 8])(this);
    }
    bool IsPlayingScene() const {
        typedef bool (*Fn)(const TESObjectREFR*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void* const* const*>(this))[0x270 / 8])(this);
    }
    char refrData[0x2f8];
};
class Actor : public TESObjectREFR {
public:
    AIProcess* currentProcess;
    virtual void UpdateAnimation(float afDelta);
    void UpdateAnimationMovement(float afDelta);
    bool UpdateSkyCellSkin();
};

// src: PC_PDB_2019 0x140d7dba0
void Actor::UpdateAnimation(float afDelta)
{
    if (Get3D() && Get3D()->pParent && currentProcess) {
        TESObjectREFR::UpdateAnimation(afDelta);
        if (currentProcess) {
            ReplayDelayArray* pDelays = FUN_140e352b0(currentProcess);
            if (pDelays && pDelays->size > 0) {
                UpdateReplayDelay functor;
                FUN_140dd0640(pDelays, &functor, 0);
            }
        }
        currentProcess->UpdateKnockState(*this);
        UpdateAnimationMovement(afDelta);
        UpdateSkyCellSkin();
    }
    if (currentProcess && !currentProcess->IsPCapLineFired()) {
        if (FUN_140e43ef0(currentProcess) == FLT_MAX)
            currentProcess->SetPCapVoiceFailsafeTimer(0.0f);
        float fTimeDelta = DAT_145b5b6d0;
        currentProcess->SetPCapVoiceFailsafeTimer(FUN_140e43ef0(currentProcess) + fTimeDelta);
        if (FUN_140e43ef0(currentProcess) >= 2.0f && !IsPlayingScene()) {
            DialogueItem* pItem = currentProcess->GetGreetingInfo();
            if (pItem) {
                DialogueResponse* pResponse = pItem->GetCurrentResponse();
                if (pResponse) {
                    BGSSoundOutput* pOutputModel = 0;
                    TESTopicInfo* pInfo = pItem->pInfo;
                    if (pInfo->QHasCustomOutputModel())
                        pOutputModel = pInfo->GetSoundOutputModel();
                    currentProcess->PlayVoiceFile(pResponse, this, pOutputModel, true);
                }
            }
            currentProcess->SetPlayingPCap(true);
            currentProcess->SetPCapVoiceFailsafeTimer(FLT_MAX);
        }
    }
}
}   // namespace f4m_140d7dba0
