// src/f4staging/f4blk_140d70000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x140d72ae0
namespace f4m_140d72ae0 {
class bhkCharacterController;
class bhkNPCollisionObject;
class TESObjectREFR;

// src: PC_PDB_2019 (hknpBodyId: the body's serial and index)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

// The engine's physics world, as far as this function calls it (its read/write marks are not in the map).
class hknpBSWorld
{
public:
    void FUN_141d6d8d0();   // marks the world for reading
    void FUN_141d6d8f0();   // unmarks a read
    void FUN_141d6d8b0();   // unmarks a write
};

// Set on a thread that already holds the physics world (no read mark needed).  src: reasoned name (thread-local bool)
extern __declspec(thread) bool DAT_146a8d539;

// Holds the physics world for reading for its scope (unless the thread already holds it).  src: reasoned name; the
// constructor and destructor are the game's inlined code
class bhkWorldReadScope_140d72ae0
{
public:
    explicit bhkWorldReadScope_140d72ae0(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(0)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                pWorld->FUN_141d6d8d0();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~bhkWorldReadScope_140d72ae0()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    hknpBSWorld* FUN_141d7f860() const;   // AccessWorld
    bool IsBodyKeyframed() const;
    bool IsAddedToWorld() const;
    bool GetPreviousLinearVelocity(hkVector4f& arVelocity) const;
    hknpBodyId GetBodyId() const;
};

// src: PC_PDB_2019 (bhkCharacterController)
class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

namespace TESHavokUtilities
{
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

// Only the members this function reads (TESForm.h is flag-only).
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;                  // 0x8
    unsigned int iFormFlags;            // 0x10
    unsigned int iFormID;               // 0x14
    unsigned short sInGameFormFlags;    // 0x18
    unsigned char cFormType;            // 0x1a
};

class TESBoundObject : public TESForm
{
};

// Only the members this function reads (TESObjectREFR.h is flag-only): the base object at 0xe0 (data.pObjectReference)
class TESObjectREFR
{
public:
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    char pad000[0xe0];
    TESBoundObject* pObjectReference;   // 0xe0
};

// Speed scale and the minimum squared speed of a moving support.  src: reasoned names (float constants)
extern const float DAT_143792610;
extern const float DAT_1437925ec;

// Only the members this function reads (Actor.h is flag-only).
class Actor
{
public:
    bool IsOnMovingObject(bool aCheckMinimumSpeed) const;

    char pad000[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 0x140d72ae0
bool Actor::IsOnMovingObject(bool aCheckMinimumSpeed) const
{
    hkVector4f supportBodyPrevVel;
    supportBodyPrevVel.setZero();
    bhkCharacterController* pController = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    bhkNPCollisionObject* pSupportBody = pController ? pController->GetSupportBody() : 0;
    bool bOnMovingObject = false;
    if (pSupportBody)
    {
        hknpBSWorld* pWorld = pSupportBody->FUN_141d7f860();
        bhkWorldReadScope_140d72ae0 kReadScope(pWorld);
        const bool bKeyframed = pSupportBody->IsBodyKeyframed();
        if (pWorld && pSupportBody->IsAddedToWorld() && bKeyframed && pSupportBody->GetPreviousLinearVelocity(supportBodyPrevVel))
        {
            TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*pWorld, pSupportBody->GetBodyId());
            TESBoundObject* pBase = pRef ? pRef->GetObjectReference() : 0;
            // activators (0x1b) and statics, static collections and movable statics (0x24-0x26) count only when they
            // carry form flag 0x800; anything else under the actor is moving
            if (pBase && (pBase->cFormType == 0x1b || static_cast<unsigned char>(pBase->cFormType - 0x24) <= 2))
                bOnMovingObject = (pBase->iFormFlags & 0x800) > 0;
            else
                bOnMovingObject = true;
        }
    }
    return bOnMovingObject && (!aCheckMinimumSpeed || supportBodyPrevVel.lengthSquared<3>().getReal() * DAT_143792610 * DAT_143792610 > DAT_1437925ec);
}
}   // namespace f4m_140d72ae0

// @f4 0x140d72f20
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS10")
#pragma push_macro("SLOTS2")
#pragma push_macro("SLOTS4")
#pragma push_macro("SLOTS8")
namespace f4m_140d72f20 {
class Actor;
class ActorValueInfo;
class AIProcess;
class BGSScene;
class BGSKeyword;
class TESObjectREFR;
class TESPackage;

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" __declspec(thread) bool DAT_146a8c6f9;

class AutoMemContext {
public:
    explicit AutoMemContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return (flags >> 1) & 1; }

private:
    char saveLoadData[0x360];
    uint32_t flags;
};

class Calendar;
extern "C" float FUN_140d1dae0(const Calendar* calendar); // Elapsed game time in days.
extern "C" Calendar* DAT_1458d0ac0;
extern "C" BGSSaveLoadGame* DAT_145a73360;
extern "C" Actor* DAT_1459d6fd0;

class ExtraDataList {
public:
    void SetSceneExtra(BGSScene* scene);
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class ActorValue {
public:
    char otherActorValues[0x278];
    ActorValueInfo* packageEvaluationBlock;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    const unsigned int& EncodedValue() const { return handle.value; }

private:
    UntypedHandle handle;
};

#define SLOT(n) virtual void ReservedVirtual##n();
#define SLOTS2(n) SLOT(n##0) SLOT(n##1)
#define SLOTS4(n) SLOTS2(n) SLOT(n##2) SLOT(n##3)
#define SLOTS8(n) SLOTS4(n) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7)
#define SLOTS10(n) SLOTS8(n) SLOT(n##8) SLOT(n##9)

class TESForm {
public:
    virtual ~TESForm();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12)
    virtual bool AddChange(int change);

    void SetHasSpokenFlag(bool spoken);

private:
    char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOTS10(2) SLOTS10(3) SLOTS10(4) SLOTS10(5) SLOTS10(6) SLOTS10(7) SLOTS10(8)
    SLOTS2(9)
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* scene);
    SLOT(94) SLOT(95) SLOT(96) SLOT(97) SLOT(98) SLOT(99)
    SLOTS10(10) SLOTS10(11) SLOTS10(12) SLOTS10(13) SLOTS10(14) SLOTS10(15)
    SLOTS10(16) SLOTS10(17) SLOTS10(18) SLOTS2(19)
    virtual bool IsDead(bool checkEssential) const;

    BSPointerHandle<TESObjectREFR> GetHandle();

protected:
    char referenceData[0x58 - 0x30];
    ActorValueOwner actorValueOwner;
    char extraListData[0x100 - 0x60];
    ExtraDataList* extraList;
    char remainingReferenceData[0x110 - 0x108];
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* pointer;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);

template <class T>
class NiPointer {
public:
    explicit NiPointer(const BSPointerHandle<T>& handle)
    {
        reference.pointer = nullptr;
        ResolveHandle_14000ac90(&handle.EncodedValue(), reference);
    }

    ~NiPointer()
    {
        if (reference.pointer)
            reference.pointer->DecRefCount();
    }

private:
    SmartPtr_14000ac90 reference;
};

namespace TESObjectREFR_Events {
void SendActorForOnPCDialogueTarget(const NiPointer<TESObjectREFR>& target);
}

template <class T, class Owner>
class NiTFlags {
public:
    bool TestBit(unsigned int shift) const { return (flags >> shift) & 1; }
    bool TestMask(T mask) const { return (flags & mask) != 0; }

    void SetBit(bool enabled, T mask)
    {
        if (enabled)
            flags |= mask;
        else
            flags &= ~mask;
    }

    void SetBit(T mask) { flags |= mask; }

private:
    T flags;
};

enum SCENE_ACTOR_FLAG {
    kIgnoreOutsideActions = 1,
    kSceneActorFlag2 = 2,
    kSceneActorFlag3 = 3
};

enum ACTOR_ACTION_TYPE {
    kCombatAction = 1,
    kDialogueAction = 2,
    kPackageAction = 3
};

extern "C" bool FUN_1402c21f0(const BGSScene* scene); // Inherited player-dialogue flag.

class BGSScene {
public:
    bool ComputeSceneActorFlagValue(const TESObjectREFR* actor, SCENE_ACTOR_FLAG flag) const;
    void EvaluateOutsideActorAction(const TESObjectREFR* actor, ACTOR_ACTION_TYPE action, bool ending);

    bool IsActive() const { return m_uFlags.TestMask(1); }
    bool EndsPlayerDialogueOnExit() const { return m_uFlags.TestBit(5); }
    bool RetainsPackageOverride() const { return (uiFlags >> 4) & 1; }
    bool UsesPlayerDialogue() const
    {
        if (pTemplateScene)
            return FUN_1402c21f0(pTemplateScene);
        return (uiFlags >> 5) & 1;
    }

private:
    char formData[0x28];
    NiTFlags<uint32_t, BGSScene> m_uFlags;
    char sceneData[0xb0 - 0x2c];
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
};

extern "C" void FUN_140717db0(TESPackage* package, bool enabled); // Toggles the package's scene flag.
extern "C" TESPackage* FUN_140e2a710(AIProcess* process); // Gets the effective package.

class TESPackage {
public:
    enum { kSceneInterruptPackage = 0x18 };

    uint8_t GetType() const { return type; }

private:
    char formData[0x24];
    uint8_t type;
};

class AIProcess {
public:
    enum { kHighProcess = 0, kNoProcess = -1 };

    void ClearDialogHeadTrackTarget(Actor* actor, bool immediate);
    void ClearScriptHeadTrackTarget(Actor* actor);
    void ClearDefaultHeadTrackTarget(Actor* actor);
    bool QBlockPackageEvalForCompanionCommand(Actor& actor);
    void SetLastTimeProcessed(float days, bool reset);
    void SetProcedureEvalTimer(float seconds);
    void SetTalkingtoPC(bool talking);

    TESPackage* GetCurrentPackage() const { return currentPackage; }
    int GetProcessLevel() const { return ucProcessLevel; }

private:
    char processData[0x20];
    TESPackage* currentPackage;
    char processTimers[0xdf - 0x28];
    uint8_t ucProcessLevel;
};

unsigned int* AIProcess_GetCurrentFurnitureHandle(void* process, unsigned int* handle);
extern "C" unsigned int DAT_1438cce04;

static inline bool HasOccupiedFurniture(AIProcess* process)
{
    unsigned int handle;
    const unsigned int* furniture = AIProcess_GetCurrentFurnitureHandle(process, &handle);
    const unsigned int invalidFurniture = DAT_1438cce04;
    return *furniture != invalidFurniture;
}

class Actor : public TESObjectREFR {
public:
    SLOT(193) SLOT(194) SLOT(195) SLOT(196) SLOT(197) SLOT(198) SLOT(199)
    SLOTS10(20) SLOTS10(21) SLOTS2(22)
    virtual void SetSceneDialogue(bool enabled);
    SLOT(223) SLOT(224) SLOT(225) SLOT(226) SLOT(227) SLOT(228) SLOT(229)
    SLOTS10(23) SLOTS4(24) SLOT(244) SLOT(245)
    virtual void EndDialogue();
    SLOT(247) SLOT(248) SLOT(249) SLOTS4(25)
    virtual bool IsInCombat() const;

    virtual void SetCurrentScene(BGSScene* scene);
    void SetFaceToArchetypeExpression();
    bool IsIgnoringCombat() const;

protected:
    enum ActorFlag {
        kInScene = 1 << 3,
        kNeedsPackageEvaluation = 1 << 16,
        kNeedsImmediateEvaluation = 1 << 17
    };
    enum RuntimeFlag {
        kForcePackageUpdate = 1 << 0,
        kScenePackageOverride = 1 << 4
    };
    enum ScheduleFlag {
        kSceneDialogue = 1 << 3,
        kRunsScenePackage = 1 << 4,
        kSceneScheduleFlag2 = 1 << 9,
        kSceneScheduleFlag3 = 1 << 13
    };

    bool IsInScene() const { return m_uFlags.TestBit(3); }
    bool HasSceneDialogue() const { return (uiMoreFlags >> 3) & 1; }
    bool RunsScenePackage() const { return (uiMoreFlags >> 4) & 1; }
    int GetCurrentProcessLevel() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessLevel() : AIProcess::kNoProcess;
    }

    void RequestPackageEvaluation(bool immediate)
    {
        NiTFlags<uint32_t, Actor> flags = m_uFlags;
        flags.SetBit(immediate, kNeedsImmediateEvaluation);
        flags.SetBit(kNeedsPackageEvaluation);
        m_uFlags = flags;
    }

    char actorData[0x2d0 - 0x110];
    NiTFlags<uint32_t, Actor> m_uFlags;
    char actorState[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
    char processData[0x310 - 0x308];
    BGSKeyword* pSpeakingAnimArchType;
    char actorRuntimeData[0x43c - 0x318];
    uint32_t uiFlags;
    uint32_t uiMoreFlags;
    char remainingActorData[0x490 - 0x444];
};

#undef SLOTS10
#undef SLOTS8
#undef SLOTS4
#undef SLOTS2
#undef SLOT

class PlayerCharacter : public Actor {
public:
    bool GetUnderAIControl();

    BGSScene* GetDialogueScene() const { return GetCurrentScene() ? GetCurrentScene() : dialogueScene; }

    char playerData[0xd70 - sizeof(Actor)];
    BGSScene* dialogueScene;
};

extern "C" PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140d72f20
void Actor::SetCurrentScene(BGSScene* scene)
{
    AutoMemContext context(0x70);
    if (!DAT_145a73360->IsLoading() && !DAT_146a8c6f9)
        uiFlags &= ~kForcePackageUpdate;

    if (!scene) {
        if (pSpeakingAnimArchType) {
            SetFaceToArchetypeExpression();
            pSpeakingAnimArchType = nullptr;
        }

        BGSScene* previousScene = GetCurrentScene();
        if (this == DAT_1459d6fd0) {
            DAT_145aa4388->pCurrentProcess->ClearDialogHeadTrackTarget(DAT_145aa4388, false);
            if (previousScene == DAT_145aa4388->GetDialogueScene())
                DAT_145aa4388->dialogueScene = nullptr;
        }

        if (pCurrentProcess) {
            if (!RunsScenePackage()) {
                pCurrentProcess->ClearScriptHeadTrackTarget(this);
                pCurrentProcess->ClearDefaultHeadTrackTarget(this);
                if (!IsDead(true)) {
                    const ActorValueInfo& value = *BSTSingletonImplicit<ActorValue>::QInstance().packageEvaluationBlock;
                    if (!(actorValueOwner.GetActorValue(value) > 0.0f) &&
                        !(pCurrentProcess && pCurrentProcess->QBlockPackageEvalForCompanionCommand(*this)) &&
                        (this != DAT_1459d6fd0 ||
                         (DAT_145aa4388->GetUnderAIControl() &&
                          (!pCurrentProcess || !HasOccupiedFurniture(pCurrentProcess))))) {
                        AIProcess* const& process = pCurrentProcess;
                        RequestPackageEvaluation(false);
                        if (process)
                            process->SetLastTimeProcessed(FUN_140d1dae0(DAT_1458d0ac0) - 1.0f, false);
                    }
                }
                pCurrentProcess->SetProcedureEvalTimer(0.0f);
            } else if (TESPackage* package = pCurrentProcess->GetCurrentPackage()) {
                FUN_140717db0(package, false);
            }
        }

        if (IsInScene() && GetCurrentScene()->EndsPlayerDialogueOnExit()) {
            EndDialogue();
        } else if (pCurrentProcess && IsInScene() && GetCurrentScene()->UsesPlayerDialogue()) {
            pCurrentProcess->SetTalkingtoPC(false);
            SetHasSpokenFlag(true);
        }
        SetSceneDialogue(false);
        uiMoreFlags &= ~(kSceneScheduleFlag2 | kSceneScheduleFlag3);
    } else {
        if (scene->ComputeSceneActorFlagValue(this, kSceneActorFlag2))
            uiMoreFlags |= kSceneScheduleFlag2;
        if (scene->ComputeSceneActorFlagValue(this, kSceneActorFlag3))
            uiMoreFlags |= kSceneScheduleFlag3;

        if (scene->UsesPlayerDialogue()) {
            SetSceneDialogue(true);
            TESObjectREFR_Events::SendActorForOnPCDialogueTarget(NiPointer<TESObjectREFR>(GetHandle()));
        }

        if (IsInCombat() && !IsIgnoringCombat() && GetCurrentProcessLevel() == AIProcess::kHighProcess &&
            !scene->ComputeSceneActorFlagValue(this, kIgnoreOutsideActions)) {
            scene->EvaluateOutsideActorAction(this, kCombatAction, false);
        } else if (HasSceneDialogue() && !scene->UsesPlayerDialogue() &&
                   !scene->ComputeSceneActorFlagValue(this, kIgnoreOutsideActions)) {
            scene->EvaluateOutsideActorAction(this, kDialogueAction, false);
        } else if (pCurrentProcess) {
            const TESPackage* package = FUN_140e2a710(pCurrentProcess);
            if (package && package->GetType() == TESPackage::kSceneInterruptPackage &&
                !scene->ComputeSceneActorFlagValue(this, kIgnoreOutsideActions))
                scene->EvaluateOutsideActorAction(this, kPackageAction, false);
        }

        if (!scene->IsActive())
            return;
        if (!scene->RetainsPackageOverride())
            uiFlags &= ~kScenePackageOverride;
    }

    m_uFlags.SetBit(scene != nullptr, kInScene);
    extraList->SetSceneExtra(scene);
    const int kSceneChange = INT32_MIN;
    AddChange(kSceneChange);
}
}   // namespace f4m_140d72f20
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS10")
#pragma pop_macro("SLOTS2")
#pragma pop_macro("SLOTS4")
#pragma pop_macro("SLOTS8")
