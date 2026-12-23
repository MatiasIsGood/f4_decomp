// src/f4staging/f4blk_140830000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x140839130
namespace f4m_140839130 {
// Vftables installed at each stage of the destructor chain.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142d07af8[]; // DialogueCameraState
extern "C" const unsigned char DAT_142d07a38[]; // ThirdPersonState
extern "C" const unsigned char DAT_142c5fba8[]; // BSInputEventUser

// DialogueCameraState::ClearData, BSFixedString::~BSFixedString.  // src: PDB 1.10.155
extern "C" void FUN_14083bee0(void* self);
extern "C" void FUN_141b41e60(void* self);

// Refcounted scene object: vftable at +0, refcount at +8, slot 1 deletes it.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void ReleaseRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount; // +8
};

// TESObjectREFR: its handle-refcount subobject lives at +0x20.  // src: PDB 1.10.155
struct ObjectWithHandleRef
{
    char pad[0x20];
    NiRefObject handleRef;
};

struct BSFixedString // src: PDB 1.10.155
{
    const char* m_pString;
};

// Fields used by this destructor, at their real offsets.  // src: PDB 1.10.155
struct DialogueCameraState
{
    const unsigned char* __vftable;              // 0x000
    char pad008[0x0c8 - 0x008];
    BSFixedString AnimatedBoneName;              // 0x0c8
    char pad0d0[0x0e0 - 0x0d0];
    NiRefObject* spAnimatedBone;                 // 0x0e0
    char pad0e8[0x178 - 0x0e8];
    ObjectWithHandleRef* spDialoguePlayer;       // 0x178
    ObjectWithHandleRef* spDialogueTarget;       // 0x180
    ObjectWithHandleRef* spDialogueSpeaker;      // 0x188
    ObjectWithHandleRef* spDialogueListener;     // 0x190
    ObjectWithHandleRef* spDialoguePrimary;      // 0x198
    ObjectWithHandleRef* spDialogueEventCamRef;  // 0x1a0
    ObjectWithHandleRef* spDialogueEventCamTargetRef; // 0x1a8
    NiRefObject* spDialogueMidLookAt;            // 0x1b0
    NiRefObject* spDialogueMidGround;            // 0x1b8
};

// DialogueCameraState::~DialogueCameraState  // src: PDB 1.10.155
void FUN_140839130(DialogueCameraState* self)
{
    self->__vftable = DAT_142d07af8;
    FUN_14083bee0(self);

    NiRefObject* midGround = self->spDialogueMidGround;
    if (midGround != nullptr)
    {
        long remaining = _InterlockedDecrement(&midGround->m_uiRefCount);
        if (remaining == 0)
            midGround->DeleteThis();
    }

    NiRefObject* midLookAt = self->spDialogueMidLookAt;
    if (midLookAt != nullptr)
    {
        long remaining = _InterlockedDecrement(&midLookAt->m_uiRefCount);
        if (remaining == 0)
            midLookAt->DeleteThis();
    }

    ObjectWithHandleRef* eventCamTarget = self->spDialogueEventCamTargetRef;
    if (eventCamTarget != nullptr)
    {
        NiRefObject* handle = &eventCamTarget->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* eventCam = self->spDialogueEventCamRef;
    if (eventCam != nullptr)
    {
        NiRefObject* handle = &eventCam->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* primary = self->spDialoguePrimary;
    if (primary != nullptr)
    {
        NiRefObject* handle = &primary->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* listener = self->spDialogueListener;
    if (listener != nullptr)
    {
        NiRefObject* handle = &listener->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* speaker = self->spDialogueSpeaker;
    if (speaker != nullptr)
    {
        NiRefObject* handle = &speaker->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* target = self->spDialogueTarget;
    if (target != nullptr)
    {
        NiRefObject* handle = &target->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* player = self->spDialoguePlayer;
    if (player != nullptr)
    {
        NiRefObject* handle = &player->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    NiRefObject* animatedBone = self->spAnimatedBone;
    self->__vftable = DAT_142d07a38;
    if (animatedBone != nullptr)
    {
        long remaining = _InterlockedDecrement(&animatedBone->m_uiRefCount);
        if (remaining == 0)
            animatedBone->DeleteThis();
    }

    FUN_141b41e60(&self->AnimatedBoneName);
    self->__vftable = DAT_142c5fba8;
}
}   // namespace f4m_140839130

// @f4 0x1408392e0
namespace f4m_1408392e0 {
struct NiPoint2 {
    float x, y;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x20 - 8];
};
class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
};
class NiNode;

template<class T>
class NiPointer {
public:
    T* ptr;
    NiPointer& operator=(T* p) {
        T* old = ptr;
        if (old != p) {
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

class ImageSpaceModifierInstance {
public:
    static void Stop(ImageSpaceModifierInstance* apInstance);
};
class ImageSpaceModifierInstanceForm;
class BGSCameraShot;
template<class T> class BSSimpleList;
class BGSCameraPath;
class HUDModeType;
namespace HUDMode {
const HUDModeType& QDialogueCameraMode();
}
extern void FUN_140ae1ff0(const HUDModeType& arHUDMode);
extern void FUN_1404a55c0();
namespace DialogueMenuUtils {
void SetInDialogueCameraMode(bool aFlag);
}

class BSInputEnableLayer {
public:
    unsigned uiLayerID;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputLayerPtr;
class BSInputEnableManager;
extern bool FUN_141b20c40(BSInputEnableManager* self, unsigned auiLayerID, InputLayerPtr& arpNewLayer);
extern bool FUN_141b20a70(BSInputEnableManager* self, InputLayerPtr& arpNewLayer, const char* asDebugName);
extern void FUN_141b21ea0(BSInputEnableManager* self, unsigned auiLayer, unsigned auiUserEventFlags, bool abEnable, int aeSenderID);
extern BSInputEnableManager* DAT_1458d0780;
extern InputLayerPtr DAT_145a59198;
extern unsigned DAT_14374d160;

struct PlayerCamera {
    char pad[0x1a9];
    bool bUnk1a9;
};
extern PlayerCamera* DAT_1458ceb28;
extern Actor* DAT_145aa4388;
extern NiPoint2 DAT_145c08fd8;

class ThirdPersonState {
public:
    virtual ~ThirdPersonState();
    char pad08[0xc0 - 8];
    NiPoint2 freeRotation;
    char padc8[0x138 - 0xc8];
};

class DialogueCameraState : public ThirdPersonState {
public:
    virtual void Begin();
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
    int eCameraZoom;
    unsigned uiShootActionsAvailable;
    unsigned uiShootActionsPlayed;
    NiPoint3 CamRotation;
    NiPoint3 CamTranslation;
    NiPoint3 PlayerStartingPos;
    bool bPlayerControlsReenabled;
    bool bPlayOpening;
    bool bChangedSpeakerAndListener;
    bool bEnteredFrom1stP;
    bool bAllow1stP;
    bool bPlayingEventCam;
};

// src: PC_PDB_2019 0x1408392e0
void DialogueCameraState::Begin() {
    spDialoguePlayer = DAT_145aa4388;
    spDialogueEventCamRef = 0;
    spDialogueEventCamTargetRef = 0;
    fPlaybackTimer = 0.0f;
    fDialoguePathMaxTime = 0.0f;
    if (pImagespaceMod) {
        ImageSpaceModifierInstance::Stop((ImageSpaceModifierInstance*)pImagespaceMod);
        pImagespaceMod = 0;
    }
    DAT_1458ceb28->bUnk1a9 = false;
    PlayerStartingPos = DAT_145aa4388->GetLocationOnActor();
    freeRotation = DAT_145c08fd8;
    FUN_1404a55c0();
    if (!bPlayOpening) {
        eDialogueCameraAction = 1;
        eDialogueNewCameraAction = 1;
    }
    memset(pLastCameraA, 0, sizeof(pLastCameraA));
    FUN_140ae1ff0(HUDMode::QDialogueCameraMode());
    DialogueMenuUtils::SetInDialogueCameraMode(true);
    if (DAT_14374d160 != 0x7fffffff)
        FUN_141b20c40(DAT_1458d0780, DAT_14374d160, DAT_145a59198);
    else
        FUN_141b20a70(DAT_1458d0780, DAT_145a59198, "DialogueCamera Input Layer");
    if (DAT_145a59198.ptr) {
        DAT_14374d160 = DAT_145a59198.ptr->uiLayerID;
        FUN_141b21ea0(DAT_1458d0780, DAT_145a59198.ptr->uiLayerID, 0xd40, false, 2);
    }
}
}   // namespace f4m_1408392e0

// @f4 0x1408394d0
namespace f4m_1408394d0 {
void  FUN_1412b9ec0(void* unused);
void* FUN_140a4ff00();
void  FUN_140ae2030(void* camera);
void  FUN_1409e6090(void* menu);

extern void* DAT_145a59238;  // the dialogue menu
extern bool  DAT_145a59161;  // whether the HUD may show

// src: reasoned
struct Settings_1408394d0
{
    uint8_t           unk000[0x360];
    uint32_t flags; // 0x360
    bool IsHidden() const { return (flags >> 1) & 1; }
};

extern Settings_1408394d0* DAT_145a73360;

// src: RTTI
class DialogueCameraState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void FUN_1408394d0(); // slot 10
};

// Virtual slot 10: resets the dialogue camera, updates the menu and re-enables the HUD unless flag bit 1 is set.
void DialogueCameraState::FUN_1408394d0()
{
    FUN_1412b9ec0(NULL);
    FUN_140ae2030(FUN_140a4ff00());
    FUN_1409e6090(DAT_145a59238);
    if (!DAT_145a73360->IsHidden())
    {
        DAT_145a59161 = true;
    }
}
}   // namespace f4m_1408394d0
