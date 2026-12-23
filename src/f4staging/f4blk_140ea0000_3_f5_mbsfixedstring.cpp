// src/f4staging/f4blk_140ea0000_3_f5_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include <math.h>

// @f4 0x140ea3060
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140ea3060 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

struct Handle : RefHandle {
    Handle(const RefHandle& other) { iBits = other.iBits; }
};
extern const RefHandle DAT_1438cce04;
struct RefPointer : NiPointer<TESObjectREFR> {
    explicit RefPointer(const RefHandle& h) { FUN_14000ac90(h, *this); }
};
// The movement interface dispatches sprinting through slot 31.
struct ActorMovementView : TESObjectREFR, MagicTarget {
    ActorState state;
};
struct MovementVirtuals {
    void* beforeSprint[31];
    bool (*IsSprinting)(const IMovementState*);
};
inline bool IsSprinting(const Actor* actor) {
    const IMovementState* state = &reinterpret_cast<const ActorMovementView*>(actor)->state;
    return (*reinterpret_cast<const MovementVirtuals* const*>(state))->IsSprinting(state);
}
struct ReferenceVirtuals {
    void* before3D[140];
    void* (*Get3D)(TESObjectREFR*);
    void* other;
    bool (*InCameraMode)(TESObjectREFR*);
};
inline const ReferenceVirtuals* Virtuals(TESObjectREFR* ref) {
    return *reinterpret_cast<const ReferenceVirtuals* const*>(ref);
}

class BGSScene;
class BGSAction;
class TaskQueueInterface;
class BGSCameraPathManager;
class BGSCameraPath;
class PlayerCharacter : public Actor {
  public:
    char playerState[0xa60 - sizeof(Actor)];
    unsigned uiDialogueCameraLastSceneID;
    char cameraState[0xd8c - 0xa64];
    float dialogueCameraTimer;
    char cameraControls[0xdf4 - 0xd90];
    bool inDialogue;
    char playerModes[12];
    unsigned char otherFlags : 6;
    bool forceResume : 1;
    bool TryDialogueCamera(bool abForceResume, bool abPlayerIsSpeaker);
};
class MenuTopicManager {
  public:
    char menuState[0x14];
    RefHandle hSpeaker;
    char dialogueState[0x4c - 0x18];
    bool bMenuOpen;
    char cameraState[9];
    bool b3rdPersonCameraReady;
};
class ViewCasterBase {
  public:
    RefHandle FUN_1409dddf0() const;
};
class PlayerCamera {
  public:
    char cameraData[0x28];
    struct CameraState {
        char stateData[0x20];
        unsigned id;
    }* currentState;
};
class PlayerControls {
  public:
    char controlState[0x44];
    NiPoint2 movement, look;
    static float Length(const NiPoint2& point) { return sqrtf(point.SqrLength()); }
    char povState[0x88 - 0x54];
    bool togglePOV;
};
// All four calls pass just the template scene and test a boolean result.
extern bool FUN_1402c21f0(BGSScene*);
class TESQuest {
  public:
    RefHandle FUN_1405dcf60(unsigned) const;
};
class BGSScene {
  public:
    char formHeader[0x14];
    unsigned iFormID;
    char sceneState[0x28 - 0x18];
    unsigned m_uFlags;
    char sceneData[0xa8 - 0x2c];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned uiFlags;
    bool HasFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
    __forceinline bool IsTemplateDialogue(BGSScene* source) const {
        if (source)
            return FUN_1402c21f0(source);
        return ((uiFlags >> 5) & 1) != 0;
    }
    __forceinline bool AllowsCamera(BGSScene* source) const {
        return IsTemplateDialogue(source) ? static_cast<unsigned char>(~(uiFlags >> 11)) & 1 : (uiFlags >> 11) & 1;
    }
    RefHandle FUN_14058e560();
};
struct CameraBlockState {
    char state[0x40];
    int count;
};
extern bool DAT_143796150, DAT_1437888f8, DAT_145adb0b0;
extern float DAT_143795f80;
extern MenuTopicManager* DAT_1458ceb30;
extern PlayerCamera* DAT_1458ceb28;
extern ViewCasterBase* DAT_1458e2b30;
extern PlayerCharacter* DAT_145aa4388;
extern TESObjectREFR *DAT_1459d6fd0, *DAT_145ac7ba0;
extern CameraBlockState* DAT_1458e2a30;
extern PlayerControls* DAT_1459da218;
extern TaskQueueInterface* DAT_145ac64f0;
extern BGSCameraPathManager* DAT_1459d9850;
class ActionInput {
  public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };
    virtual ~ActionInput();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
};
class ActionOutput {
  public:
    BSFixedString event, targetEvent;
    unsigned result;
    void* eventInfo;
    void* targetInfo;
    unsigned flags;
    ActionOutput() : result(0), eventInfo(0), targetInfo(0), flags(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
  public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
  public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data)
        : BGSActionData(priority, source, action, target, data) {}
};

extern bool FUN_140ca3ed0(MenuTopicManager* self, Actor*& arpActor);
extern bool FUN_140daa4c0(Actor* self, Actor* apTarget, int aePriority);
extern bool FUN_14124e7f0(PlayerCamera const* self, unsigned int auiState);
extern bool FUN_140d72ae0(Actor const* self, bool aCheckMinimumSpeed);
extern BGSScene* FUN_140595de0(PlayerCharacter* self);
extern bool FUN_1402c2150(BGSScene const* self);
extern unsigned int FUN_14058cb60(BGSScene const* self);
typedef BSTArray<unsigned, BSTArrayHeapAllocator> SceneAliases;
extern const SceneAliases& FUN_14058cb40(BGSScene const* self);
extern void FUN_14124c050(PlayerCamera* self, bool abAllow1stP);
extern bool FUN_14124c020(PlayerCamera* self);
extern BGSCameraPath* FUN_1404a21f0(BGSCameraPathManager* self, TESObjectREFR* apActionRef,
                                    TESObjectREFR* apTargetRef, float& afMaxTime);
extern void FUN_140d5d3f0(TaskQueueInterface* self, bool abShow1stPerson);
extern bool FUN_140d72290(Actor const* self);
extern void FUN_140d72510(Actor* self);
extern void FUN_140d72540(Actor* self);
extern void FUN_140f437a0(PlayerControls* self);
extern void FUN_140befe30(bool aAllowReentry);
extern void FUN_140e45380(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
extern BGSAction* FUN_140802cf0();
extern bool FUN_140f92190(Actor& arActor, TESActionData& arActionData, bool abAllowActiveButReleasedRoots);
namespace PlayerInDialogueChanged {
struct Event {
    bool inDialogue;
};
} // namespace PlayerInDialogueChanged
typedef BSTEventSource<PlayerInDialogueChanged::Event> DialogueEvents;
extern DialogueEvents& FUN_140ec3500();
extern void FUN_140eea0f0(DialogueEvents* self, const PlayerInDialogueChanged::Event& arEvent);
extern void FUN_14124ac60(PlayerCamera* self, bool abIsResume);

// src: PC_PDB_2019 0x140ea3060
bool PlayerCharacter::TryDialogueCamera(bool abForceResume, bool abPlayerIsSpeaker) {
    if (!DAT_143796150)
        return false;
    bool result = false;
    bool allow = true;
    RefHandle speakerHandle = DAT_1458ceb30 ? Handle(DAT_1458ceb30->hSpeaker) : Handle(DAT_1438cce04);
    RefPointer spspeaker(speakerHandle);
    TESObjectREFR* speaker = spspeaker;
    if (speaker && DAT_1458ceb30->bMenuOpen) {
        if (DAT_1437888f8 && Virtuals(speaker)->Get3D(speaker))
            Virtuals(speaker)->Get3D(speaker);
        {
            RefPointer sppickRef(DAT_1458e2b30->FUN_1409dddf0());
            Actor* pact = 0;
            FUN_140ca3ed0(DAT_1458ceb30, pact);
            if (pact) {
                if (DAT_1437888f8 && (pact->nVisFlags & 1) && FUN_140daa4c0(DAT_145aa4388, pact, 3))
                    allow = true;
                else
                    allow = false;
            }
        }
    }

    if (allow && (DAT_143796150 || abForceResume) && DAT_1458ceb28 && !FUN_14124e7f0(DAT_1458ceb28, 12) &&
        !IsSprinting(this) && !DAT_145adb0b0 && !FUN_140d72ae0(this, false)) {

        bool thirdPerson = DAT_1458ceb28->currentState ? DAT_1458ceb28->currentState->id >= 8 : false;
        BGSScene* scene = FUN_140595de0(this);
        if (scene && !scene->HasFlag(9)) {
            BGSScene* source = scene->pTemplateScene;
            if (!scene->IsTemplateDialogue(source) ||
                (scene->AllowsCamera(source) && DAT_1458ceb30->b3rdPersonCameraReady)) {
                RefPointer spprevSceneSpeaker(scene->FUN_14058e560());
                MenuTopicManager* topics = DAT_1458ceb30;
                if (!spprevSceneSpeaker ||
                    (spprevSceneSpeaker == DAT_1459d6fd0 && scene->IsTemplateDialogue(scene->pTemplateScene) &&
                     topics->hSpeaker.iBits))
                    spprevSceneSpeaker = RefPointer(Handle(topics->hSpeaker));

                TESObjectREFR* cameraSpeaker = DAT_145ac7ba0;
                bool useCamera = false;
                if (abPlayerIsSpeaker || (spprevSceneSpeaker && spprevSceneSpeaker == cameraSpeaker)) {
                    useCamera = true;
                    if (!scene->IsTemplateDialogue(scene->pTemplateScene) && spprevSceneSpeaker &&
                        spprevSceneSpeaker != cameraSpeaker)
                        useCamera = false;
                }
                if (DAT_1458e2a30->count)
                    useCamera = false;
                if (cameraSpeaker && FUN_1402c2150(scene) && !useCamera && scene->FUN_14058e560().iBits) {
                    unsigned count = FUN_14058cb60(scene);
                    const SceneAliases& aliases = FUN_14058cb40(scene);
                    TESQuest* quest = scene->pParentQuest;
                    for (unsigned i = 0; i < count && !useCamera; ++i) {
                        RefPointer spref(quest->FUN_1405dcf60(static_cast<const unsigned*>(aliases.data)[i]));
                        if (spref && spref == DAT_145ac7ba0)
                            useCamera = true;
                    }
                }

                if (useCamera && spprevSceneSpeaker) {
                    DAT_145ac7ba0 = 0;
                    bool sameScene = uiDialogueCameraLastSceneID == scene->iFormID;
                    if (!sameScene) {
                        forceResume = abForceResume;
                        if (!thirdPerson)
                            FUN_14124c050(DAT_1458ceb28, true);
                    }
                    if ((thirdPerson || FUN_14124c020(DAT_1458ceb28)) && (!sameScene || forceResume)) {
                        if (sameScene && !abForceResume &&
                            (PlayerControls::Length(DAT_1459da218->movement) > 0.0f ||
                             PlayerControls::Length(DAT_1459da218->look) > 0.0f)) {
                            dialogueCameraTimer = DAT_143795f80;
                        } else if ((!sameScene || abForceResume || dialogueCameraTimer == -1.0f) &&
                                   this != spprevSceneSpeaker) {
                            float fmaxTime = 0.f;
                            if (FUN_1404a21f0(DAT_1459d9850, this, spprevSceneSpeaker, fmaxTime)) {
                                if (!thirdPerson || !Virtuals(this)->InCameraMode(this))
                                    FUN_140d5d3f0(DAT_145ac64f0, false);

                                bool running = FUN_140d72290(this);
                                *reinterpret_cast<unsigned*>(m_uFlags) |= 0x400000;
                                FUN_140d72510(this);
                                FUN_140d72540(this);
                                inDialogue = true;
                                DAT_1459da218->togglePOV = false;
                                FUN_140f437a0(DAT_1459da218);
                                FUN_140befe30(false);
                                if (spspeaker)
                                    FUN_140e45380(DAT_145aa4388->pCurrentProcess, DAT_145aa4388, spspeaker);

                                if (running) {
                                    TESActionData actionData(ActionInput::Normal, this, FUN_140802cf0(), 0, 0.f);
                                    FUN_140f92190(*this, actionData, false);
                                }

                                PlayerInDialogueChanged::Event event = {true};
                                FUN_140eea0f0(&FUN_140ec3500(), event);
                                FUN_14124ac60(DAT_1458ceb28, forceResume);
                                uiDialogueCameraLastSceneID = scene->iFormID;
                                result = true;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ea3060
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
