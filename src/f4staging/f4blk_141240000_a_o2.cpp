// src/f4staging/f4blk_141240000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPointerHandle.h"
#include <cstddef>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14124a040
namespace f4m_14124a040 {
struct ScaleSettings;
extern ScaleSettings* DAT_145aa4388;
extern float DAT_143804da0;
float FUN_1403f8540(ScaleSettings* settings);

struct ScaleData
{
    uint8_t scaleState[0x68];
    float multiplier;
};

struct ScaleSource
{
    uint8_t sourceState[0xd0];
    ScaleData* scale;
};

struct ScaledObject
{
    uint8_t objectState[0x120];
    ScaleSource* source;

    float FUN_14124a040() const;
};

float ScaledObject::FUN_14124a040() const
{
    if (source)
    {
        const ScaleData* scale = source->scale;
        if (scale)
            return FUN_1403f8540(DAT_145aa4388) * scale->multiplier;
    }
    return DAT_143804da0;
}
}   // namespace f4m_14124a040

// @f4 0x14124a190
namespace f4m_14124a190 {
extern void* DAT_145aa4388;
extern uint32_t DAT_145aa4390;
extern void* DAT_1459da218;

bool FUN_140024370(void* arg);
uint32_t* FUN_140e0f130(void* arg, uint32_t* out);
bool FUN_140f42a90(void* arg);
bool FUN_140ea3060(void* arg, uint8_t flag, int zero);
void FUN_14082e930(void* self, void* arg);

struct Object_14124a190 {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x34];
    uint32_t unk64;
    uint8_t unk68[0x78];
    void* unkE0;
};

void FUN_14124a190(Object_14124a190* self)
{
    if (FUN_140024370(DAT_145aa4388))
    {
        uint32_t value;
        uint32_t* result = FUN_140e0f130(DAT_145aa4388, &value);
        if (self->unk64 == *result)
            self->unk64 = DAT_145aa4390;
    }

    if (self->unk64 == DAT_145aa4390)
    {
        void* p = self->unk28;
        if (p == 0 || p != self->unkE0)
        {
            if (FUN_140f42a90(DAT_1459da218))
            {
                if (!FUN_140ea3060(DAT_145aa4388, 1, 0))
                {
                    FUN_14082e930(self, self->unkE0);
                }
            }
        }
    }
}
}   // namespace f4m_14124a190

// @f4 0x14124a230
namespace f4m_14124a230 {
struct PlayerCharacter;
struct CombatTarget;
struct ObjectHandle
{
    uint32_t value;
};

struct CombatController
{
    uint64_t controllerState[5];
    CombatTarget* currentTarget;
    uint32_t targetState[13];
    ObjectHandle playerHandle;
    uint64_t behaviorState[15];
    CombatTarget* fallbackTarget;
};

extern PlayerCharacter* DAT_145aa4388;
extern ObjectHandle DAT_145aa4390;

bool FUN_140024370(PlayerCharacter* player);
ObjectHandle* FUN_140e0f130(PlayerCharacter* player, ObjectHandle* handle);
bool FUN_140ea3060(PlayerCharacter* player, bool checkCombat, bool includePending);
void FUN_14082e930(CombatController* controller, CombatTarget* target);

void FUN_14124a230(CombatController* controller)
{
    if (FUN_140024370(DAT_145aa4388))
    {
        ObjectHandle playerHandle;
        if (controller->playerHandle.value == FUN_140e0f130(DAT_145aa4388, &playerHandle)->value)
            controller->playerHandle = DAT_145aa4390;
    }

    if (controller->playerHandle.value == DAT_145aa4390.value)
    {
        CombatTarget* current = controller->currentTarget;
        if ((!current || current != controller->fallbackTarget) &&
            !FUN_140ea3060(DAT_145aa4388, true, false))
        {
            return FUN_14082e930(controller, controller->fallbackTarget);
        }
    }
}
}   // namespace f4m_14124a230

// @f4 0x14124a2c0
namespace f4m_14124a2c0 {
void FUN_141243c40(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14124a2c0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
    FUN_141243c40(value1);
    if (arg2 != 0) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x100));
        *reinterpret_cast<char**>((value3 + 0x28)) = arg2;
    }
}
}   // namespace f4m_14124a2c0

// @f4 0x14124a300
namespace f4m_14124a300 {
struct FUN_14124a300_Object;
void FUN_141243de0(FUN_14124a300_Object* object);

// Reasoned: hands on the object at 0xe0 when there is one.
struct FUN_14124a300_Owner
{
    void FUN_14124a300();

    uint8_t         unk00[0xe0];
    FUN_14124a300_Object* object; // 0xe0
};

void FUN_14124a300_Owner::FUN_14124a300()
{
    if (object)
        FUN_141243de0(object);
}
}   // namespace f4m_14124a300

// @f4 0x14124a320
namespace f4m_14124a320 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAtE0Offset60(const float* const* pointers) {
    const float* values = pointers[28];
    if (values) {
        return values[24];
    }
    return 0.0f;
}
}   // namespace f4m_14124a320

// @f4 0x14124a340
namespace f4m_14124a340 {
// FUN_14124a340: sets the float at +0x60 of the object held at +0xE0, if there is one.
// src: reasoned (name unknown)
struct Inner_14124a340 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    float    value;  // 60
};

struct Object_14124a340 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_14124a340* inner;  // E0

    void FUN_14124a340(float a_value);
};

void Object_14124a340::FUN_14124a340(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_14124a340

// @f4 0x14124a360
namespace f4m_14124a360 {
struct CameraOffsets
{
    float horizontal;
    float vertical;
};

struct CameraState
{
    void** dispatch;
    uint32_t references;
    void* camera;
    void* sceneRoot;
    uint32_t stateId;
    uint64_t transitionData[7];
    CameraOffsets offsets;
};

struct CameraRig
{
    uint64_t rigState[24];
    CameraOffsets offsets;
};

struct PlayerCamera
{
    uint64_t cameraSettings[5];
    CameraState* activeState;
    CameraState* states[22];
    CameraState* preferredState;
    void* cameraNodes[7];
    CameraRig* rig;
};

struct CameraController;
extern CameraOffsets DAT_145c08fd8;
extern CameraController* DAT_145aa4388;

void FUN_140d982c0(CameraController* controller, float vertical);

void FUN_14124a360(PlayerCamera* camera, float horizontal, float vertical)
{
    CameraState* active = camera->activeState;
    if (active)
    {
        CameraState* preferred = camera->preferredState;
        if (camera->activeState == preferred)
        {
            preferred->offsets.horizontal = horizontal;
            preferred->offsets.vertical = vertical;
        }
        else if (camera->activeState && active->stateId >= 8)
        {
            CameraOffsets offsets = DAT_145c08fd8;
            offsets.horizontal = horizontal;
            camera->rig->offsets = offsets;
            FUN_140d982c0(DAT_145aa4388, vertical);
        }
    }
}
}   // namespace f4m_14124a360

// @f4 0x14124a3d0
namespace f4m_14124a3d0 {
void FUN_14124fd50(char*, char*);
uint32_t FUN_14082e930(char*, char*);
uint32_t FUN_14124ee90(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14124a3d0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x120));
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x110));
        if (value1 == value3) {
            return FUN_14124ee90((arg0 + 0x68), value2);
        }
        FUN_14124fd50((arg0 + 0x68), (arg0 + 0x28));
        return FUN_14082e930(arg0, value2);
    }
    FUN_14124fd50((arg0 + 0x68), (arg0 + 0x28));
    return FUN_14082e930(arg0, value2);
}
}   // namespace f4m_14124a3d0

// @f4 0x14124a440
namespace f4m_14124a440 {
struct Info_14124a440
{
    char pad[0x20];
    int kind;
};

struct Owner_14124a440
{
    char pad[0x28];
    Info_14124a440* info;

    void* FUN_14124a440();
};

void* FUN_14124e930(Owner_14124a440* self);
void* FUN_14082e930(Owner_14124a440* self, void* arg);

void* Owner_14124a440::FUN_14124a440()
{
    void* r = FUN_14124e930(this);
    if (info && info->kind == 8)
        return FUN_14082e930(this, r);
    return r;
}
}   // namespace f4m_14124a440

// @f4 0x14124a480
namespace f4m_14124a480 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* DAT_1459da218;     // PlayerControls singleton
extern PlayerCharacter* DAT_145aa4388;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a480
void PlayerCamera::Set3rdPerson()
{
    if (!IsInThirdPerson() && DAT_1459da218->QAllowChangePOV() && !DAT_145aa4388->TryDialogueCamera(true, false)) {
        if (DAT_145aa4388->IsOnMount())
            hCameraTarget = DAT_145aa4388->GetMountHandle();
        ThirdPersonState* pThirdPersonState = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pThirdPersonState->InitTransition(true);
        SetCameraState(pThirdPersonState);
    }
}
}   // namespace f4m_14124a480

// @f4 0x14124a520
namespace f4m_14124a520 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class BSFixedString;
namespace InterfaceStrings { const BSFixedString& QPipboyMenu(); }

class UI {
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

class TaskQueueInterface {
public:
    void QueueCullPlayerGeometry(bool abCull, bool abImmediate);
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerCharacter* DAT_145aa4388;    // PlayerCharacter singleton
extern UI* DAT_1458d0898;                  // UI::pinstanceS
extern TaskQueueInterface* DAT_145ac64f0;  // TaskQueueInterface singleton

// src: PC_PDB_2019 0x14124a520
void PlayerCamera::Force3rdPerson()
{
    if (!IsInThirdPerson() && !DAT_145aa4388->TryDialogueCamera(true, false)) {
        if (!bPipboyMode) {
            UI* pUI = DAT_1458d0898;
            if (pUI->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
                bPipboyMode = true;
                DAT_145ac64f0->QueueCullPlayerGeometry(true, false);
                return;
            }
        }
        if (DAT_145aa4388->IsOnMount())
            hCameraTarget = DAT_145aa4388->GetMountHandle();
        ThirdPersonState* pThirdPersonState = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pThirdPersonState->InitTransition(false);
        SetCameraState(pThirdPersonState);
    }
}
}   // namespace f4m_14124a520

// @f4 0x14124a600
namespace f4m_14124a600 {
struct Receiver_14124a600;

void FUN_141251d00(void* target, void* arg);

struct Dispatcher_14124a600 {
    uint8_t unk000[0x118];
    void* primary;      
    void* slots[5];     
};

void FUN_14124a600(Dispatcher_14124a600* self, void* arg)
{
    for (int i = 0; i < 5; ++i)
        FUN_141251d00(self->slots[i], arg);
    FUN_141251d00(self->primary, arg);
}
}   // namespace f4m_14124a600

// @f4 0x14124a670
namespace f4m_14124a670 {
// The node's vtable; the ready query is at +0x90.  src: reasoned name
struct ReadyVtbl {
    void* m_pad000[18];
    bool (*IsReady)(void* self);   // +0x90
};

// The node being tested.  src: reasoned name
struct ReadyNode {
    ReadyVtbl* m_pVTable;   // +0x00
    uint8_t m_pad08[0x18];
    uint32_t m_uField20;   // +0x20
};

// The object holding the node.  src: reasoned name
struct ReadyOwner {
    uint8_t m_pad00[0x28];
    ReadyNode* m_pField28;   // +0x28
};

// Tells whether the node is usable.  src: reasoned name
uint8_t FUN_14124a670(ReadyOwner* self)
{
    ReadyNode* pNode = self->m_pField28;

    if (pNode) {
        int nReady = pNode->m_uField20 >= 8;

        if ((uint8_t)nReady == 0)
            return (uint8_t)nReady;

        if (pNode->m_pVTable->IsReady(pNode))
            return 1;
    }

    return 0;
}
}   // namespace f4m_14124a670

// @f4 0x14124a6b0
namespace f4m_14124a6b0 {
extern "C" void FUN_141251f20(void* self, void* out);
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Obj_14124a6b0 {
    uint8_t unk00[0x120];
    void* ptr120;
};

extern "C" void FUN_14124a6b0(Obj_14124a6b0* self, float* out)
{
    if (self->ptr120 != nullptr) {
        FUN_141251f20(self->ptr120, out);
        return;
    }
    out[0] = DAT_145c08da0;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
}
}   // namespace f4m_14124a6b0

// @f4 0x14124a6f0
namespace f4m_14124a6f0 {
extern "C" void FUN_141252090(void* self, void* out);
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Obj_14124a6b0 {
    uint8_t unk00[0x120];
    void* ptr120;
};

extern "C" void FUN_14124a6f0(Obj_14124a6b0* self, float* out)
{
    if (self->ptr120 != nullptr) {
        FUN_141252090(self->ptr120, out);
        return;
    }
    out[0] = DAT_145c08da0;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
}
}   // namespace f4m_14124a6f0

// @f4 0x14124a730
namespace f4m_14124a730 {
// src: PC_PDB_2019 0x14124a730

struct NiPoint2
{
	float x;
	float y;
};

class TESCameraState
{
public:
	virtual ~TESCameraState();
	virtual void _vt08();
	virtual void _vt10();
	virtual void _vt18();
	virtual void _vt20();
	virtual void _vt28();
	virtual void _vt30();
	virtual void _vt38();
	virtual void _vt40();
	virtual void _vt48();
	virtual void _vt50();
	virtual void _vt58();
	virtual void _vt60();
	virtual void _vt68();
	virtual void _vt70();
	virtual void _vt78();
	virtual void _vt80();
	virtual void _vt88();
	virtual bool CanModifyFreeRotation();

	TESCameraState* kParentState;
	TESCameraState* kChildState;
	void* kCamera;
	unsigned int eStateType;
	float fMinTimeToLive;
	float fMaxTimeToLive;
	float fBlendInTime;
	float fBlendOutTime;
	float fCurrentBlend;
	float fCurrentTimeInState;
	float fCurrentTimeInStateNormalized;
	float fCurrentTimeOutStateNormalized;
	float fCurrentTimeInStateLast;
	float fCurrentTimeInStateNormalizedLast;
	float fCurrentTimeOutStateNormalizedLast;
	float fCurrentTimeInStateLastLast;
	float fCurrentTimeInStateNormalizedLastLast;
	float fCurrentTimeOutStateNormalizedLastLast;
	float fCurrentTimeInStateLastLastLast;
	float fUnk60;
	float fUnk64;
	float fUnk68;
	float fUnk6C;
	float fUnk70;
	float fUnk74;
	float fUnk78;
	float fUnk7C;
	float fUnk80;
	float fUnk84;
	float fUnk88;
	float fUnk8C;
	float fUnk90;
	float fUnk94;
	float fUnk98;
	float fUnk9C;
	float fUnkA0;
	float fUnkA4;
	float fUnkA8;
	float fUnkAC;
	float fUnkB0;
	float fUnkB4;
	float fUnkB8;
	float fUnkBC;
	NiPoint2 mPosition;
};

class TESCamera
{
public:
	virtual ~TESCamera();

	void* kCameraStates;
	void* kCameraStateList;
	void* kCameraShots;
	void* kCurrentCameraShot;
	TESCameraState* pCameraState;
	void* unk30;
};

struct BSInputEventReceiver
{
	virtual ~BSInputEventReceiver();
	void* unk08;
};

template<class TEvent>
struct BSTEventSink
{
	virtual ~BSTEventSink();
	virtual void Notify(const TEvent* apEvent, void* apSource);
};

struct IdleInputEvent {};
struct UserEventEnabledEvent {};
struct OtherEventEnabledEvent {};

struct BSTSingletonSDMOpStaticBuffer
{
	unsigned int buffer;
};

template<class T, class TOperation>
struct BSTSingletonSDM
{
	TOperation kBuffer;
};

struct BSPointerHandle
{
	unsigned int uiHandle;
};

class PlayerCamera :
	public TESCamera,
	public BSInputEventReceiver,
	public BSTEventSink<IdleInputEvent>,
	public BSTEventSink<UserEventEnabledEvent>,
	public BSTEventSink<OtherEventEnabledEvent>,
	public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>
{
public:
	void ModFreeRotation(const NiPoint2& arMod);

	BSPointerHandle hCameraTarget;
};

void PlayerCamera::ModFreeRotation(const NiPoint2& arMod)
{
	TESCameraState* pState = pCameraState;
	if (pState != NULL) {
		if (pState->eStateType >= 8) {
			if (pState->CanModifyFreeRotation()) {
				TESCameraState* pPos = pCameraState;
				pCameraState->mPosition.x = arMod.x + pCameraState->mPosition.x;
				pPos->mPosition.y = arMod.y + pPos->mPosition.y;
			}
		}
	}
}
}   // namespace f4m_14124a730

// @f4 0x14124a7a0
namespace f4m_14124a7a0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14124a7a0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x120));
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x12C));
    bool value3 = value2 == 0;
    *reinterpret_cast<uint8_t*>((value1 + 0x12C)) = value3;
}
}   // namespace f4m_14124a7a0

// @f4 0x14124a7c0
namespace f4m_14124a7c0 {
struct Target
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

struct Object
{
    uint8_t unknown000[0x28];
    Target* unknown028;
    uint8_t unknown030[0xb0];
    Target* unknown0e0;
    uint8_t unknown0e8[0xc0];
    uint8_t unknown1a8;
};

bool FUN_14124a7c0(Object* object)
{
    Target* field = object->unknown028;
    Target* other = object->unknown0e0;
    return (field != NULL && field == other && other->unknown080 != 0) ||
           object->unknown1a8 != 0;
}
}   // namespace f4m_14124a7c0

// @f4 0x14124a800
namespace f4m_14124a800 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* DAT_1459da218;     // PlayerControls singleton
extern PlayerCharacter* DAT_145aa4388;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a800
NiAVObject* PlayerCamera::GetCameraNode() const
{
    NiAVObject* pNode = 0;
    if (IsInThirdPerson())
        pNode = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->pCameraNode;
    return pNode;
}
}   // namespace f4m_14124a800

// @f4 0x14124a830
namespace f4m_14124a830 {
// FUN_14124a830: returns the address of the part at +0xC0 of the object held at +0x130.
// src: reasoned (name unknown)
struct Part_14124a830 {
    uint64_t unk00;  // 00
};

struct Inner_14124a830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Part_14124a830 part;  // C0
};

struct Object_14124a830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    Inner_14124a830* inner;  // 130

    Part_14124a830* FUN_14124a830();
};

Part_14124a830* Object_14124a830::FUN_14124a830()
{
    return &inner->part;
}
}   // namespace f4m_14124a830

// @f4 0x14124a850
namespace f4m_14124a850 {
extern "C" {
    extern uint8_t DAT_143804c08;
}

struct TargetStruct
{
    uint8_t unk00[0x1a4];
    uint8_t unk1a4;
};

extern "C" void FUN_14124a850(TargetStruct* self, uint8_t flag)
{
    if (flag != 0)
    {
        if (DAT_143804c08 == 0)
        {
            self->unk1a4 = 1;
            return;
        }
    }

    self->unk1a4 = 0;
}
}   // namespace f4m_14124a850

// @f4 0x14124a880
namespace f4m_14124a880 {
uint64_t FUN_141c91e10(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint8_t DAT_143804c08;
extern unsigned char DAT_143804c18[];
extern uint8_t DAT_143804c20;

uint64_t FUN_14124a880(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = DAT_143804c08;
    DAT_143804c20 = static_cast<uint8_t>(value1 == 0);
    return FUN_141c91e10(reinterpret_cast<uintptr_t>(DAT_143804c18), arg2, arg3, arg4);
}
}   // namespace f4m_14124a880

// @f4 0x14124a8a0
namespace f4m_14124a8a0 {
// CameraStates: the PlayerCamera camera-state slots.  src: PDB 1.10.155
enum CameraStates
{
    CS_FIRSTPERSON = 0,
    CS_AUTOVANITY,
    CS_VATS,
    CS_FREE,
    CS_IRONSIGHTS,
    CS_PCTRANSITION,
    CS_TWEEN,
    CS_ANIMATED,
    CS_THIRDPERSON,
    CS_FURNITURE,
    CS_MOUNT,
    CS_BLEEDOUT,
    CS_DIALOGUE,
    CS_COUNT
};

struct TESCamera;

// A camera state object.  src: PDB 1.10.155
class TESCameraState
{
public:
    char pad0[0x18];
    TESCamera* rCamera;          // 0x18
    unsigned int uiID;           // 0x20
};

// src: PDB 1.10.155 BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>
template <typename T>
struct BSTSmartPointer
{
    T* pPtr;
};

// src: PDB 1.10.155
struct TESCamera
{
    void* vftable;                                        // 0x00 TESCamera_vtbl
    float RotationInput[2];                               // 0x08 BSTPoint2<float>
    float TranslationInput[3];                            // 0x10 BSTPoint3<float>
    float fZoomInput;                                     // 0x1C
    void* spCameraRoot;                                   // 0x20 NiPointer<NiNode>
    BSTSmartPointer<TESCameraState> spCurrentState;       // 0x28
    bool bEnabled;                                        // 0x30
    char pad31[7];                                        // 0x31

    void SetCameraState(TESCameraState* cameraState);     // ?SetCameraState@TESCamera@@QEAAXPEAVTESCameraState@@@Z
};

// A 4-byte typed reference handle.  src: PDB 1.10.155 BSPointerHandle
struct ActorHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155
struct FirstPersonState : TESCameraState
{
    NiPoint3 LastPosition;               // 0x28
    NiPoint3 LastFrameSpringVelocity;    // 0x34
    NiPoint3 DampeningOffset;            // 0x40
    char pad4C[4];                       // 0x4C
    void* p1stPersonCameraObj;           // 0x50
    void* p1stPersonFOVControl;          // 0x58
    float fSittingRotation;              // 0x60
    float fSittingPitch;                 // 0x64
};

struct PlayerCharacter
{
    char pad0[0xe01];
    unsigned __int8 bUnused0 : 1;
    unsigned __int8 bUnused1 : 1;
    unsigned __int8 bUnused2 : 1;
    unsigned __int8 bUnused3 : 1;
    unsigned __int8 bUnused4 : 1;
    unsigned __int8 bUnused5 : 1;
    unsigned __int8 bDialogueCameraConsiderResume : 1;  // 0xE01, bit 6
    unsigned __int8 bUnused7 : 1;
};

// src: PDB 1.10.155
struct PlayerCamera : TESCamera
{
public:
    void StartPipboyMode(bool abForcePipboyModeC);

private:
    TESCameraState* PopState();
    TESCameraState* PushState(CameraStates state);

    char pad38[0x64 - 0x38];                             // 0x38 other bases
    ActorHandle hCameraTarget;                           // 0x64
    char pad68[0xE0 - 0x68];                             // 0x68 TempReturnStatesA
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xE0
    char pad148[0x170 - 0x148];                          // 0x148
    float fFOVAdjustCurrent;                             // 0x170
    float fFOVAdjustTarget;                              // 0x174
    char pad178[0x1AB - 0x178];                          // 0x178
    bool bPipboyMode;                                    // 0x1AB
};

extern PlayerCharacter* DAT_145aa4388;   // pPlayer.m_pObject  // src: PDB 1.10.155
extern unsigned DAT_145aa4390;           // hPlayer.iBits  // src: PDB 1.10.155
extern unsigned char DAT_145adb0b0;      // ThirdPersonState::bSkipDialogueCamera  // src: PDB 1.10.155

extern ActorHandle* FUN_140e0f130(PlayerCharacter* self, ActorHandle* out); // Actor::GetMountHandle  // src: PDB 1.10.155

// src: PC_PDB_2019 0x14124a8a0
void PlayerCamera::StartPipboyMode(bool abForcePipboyModeC)
{
    DAT_145adb0b0 = 1;

    fFOVAdjustCurrent = fFOVAdjustTarget = 0.0f;

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_DIALOGUE].pPtr)
    {
        SetCameraState(PopState());
        DAT_145aa4388->bDialogueCameraConsiderResume = true;
    }

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_FIRSTPERSON].pPtr)
    {
        FirstPersonState* pFirstPerson = (FirstPersonState*)CameraStatesA[CS_FIRSTPERSON].pPtr;
        pFirstPerson->fSittingRotation = pFirstPerson->fSittingPitch = 0.0f;
    }

    bool bThirdPersonOrAbove = false;
    if (spCurrentState.pPtr != nullptr)
        bThirdPersonOrAbove = spCurrentState.pPtr->uiID >= CS_THIRDPERSON;

    unsigned int iBits = DAT_145aa4390;
    if (hCameraTarget.iBits != iBits)
    {
        ActorHandle mountHandle;
        if (hCameraTarget.iBits != FUN_140e0f130(DAT_145aa4388, &mountHandle)->iBits)
            return;
        iBits = DAT_145aa4390;
    }

    if (!bThirdPersonOrAbove && !abForcePipboyModeC)
        return;

    if (bThirdPersonOrAbove)
    {
        hCameraTarget.iBits = iBits;
        PushState(CS_FIRSTPERSON);
    }
    bPipboyMode = true;
}
}   // namespace f4m_14124a8a0

// @f4 0x14124a980
namespace f4m_14124a980 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    void Force3rdPerson();
    void StopPipboyMode();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    bool QCameraEquals(unsigned int auiState) const { return spCurrentState ? spCurrentState == CameraStatesA[auiState] : false; }
private:
    TESCameraState* PopState();
public:

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* DAT_1459da218;     // PlayerControls singleton
extern PlayerCharacter* DAT_145aa4388;    // PlayerCharacter singleton
extern bool DAT_145adb0b0;

// src: PC_PDB_2019 0x14124a980
void PlayerCamera::StopPipboyMode()
{
    DAT_145adb0b0 = false;
    if (bPipboyMode) {
        if (!uiTempReturnStatesSize)
            Force3rdPerson();
        else
            SetCameraState(PopState());
        if (!QCameraEquals(0)) {
            if (IsInThirdPerson() && DAT_145aa4388->IsOnMount())
                hCameraTarget = DAT_145aa4388->GetMountHandle();
            TESCamera::Update();
        }
    }
    bPipboyMode = false;
}
}   // namespace f4m_14124a980

// @f4 0x14124aa30
namespace f4m_14124aa30 {
extern int32_t DAT_145aa4390;

bool FUN_140ee3cf0(char* self);
void FUN_14083b090(void* target, void** out);
void FUN_1412571f0(void* target, void** out);
void FUN_14124ee90(char* sub, void* value);
void FUN_14124fd50(char* sub, void** link);
void FUN_14082e930(char* self, void* value);

// Refreshes the object's cached item when its generation counter is current and it is not disabled.
void FUN_14124aa30(char* self) {
    if (*reinterpret_cast<int32_t*>(self + 0x64) != DAT_145aa4390) {
        return;
    }
    if (FUN_140ee3cf0(self)) {
        return;
    }
    void* owner = *reinterpret_cast<void**>(self + 0x28);
    void* item[2];
    typedef void (*ItemSlot)(void* self, void** out);
    reinterpret_cast<ItemSlot>((*reinterpret_cast<void***>(owner))[13])(owner, item);
    void* current = *reinterpret_cast<void**>(self + 0x28);
    if (current != nullptr && current == *reinterpret_cast<void**>(self + 0x140)) {
        FUN_14083b090(*reinterpret_cast<void**>(self + 0x140), item);
    } else {
        FUN_1412571f0(*reinterpret_cast<void**>(self + 0xf0), item);
    }
    void* value = *reinterpret_cast<void**>(self + 0xf0);
    current = *reinterpret_cast<void**>(self + 0x28);
    if (current != nullptr && current == *reinterpret_cast<void**>(self + 0x110)) {
        FUN_14124ee90(self + 0x68, value);
        return;
    }
    FUN_14124fd50(self + 0x68, reinterpret_cast<void**>(self + 0x28));
    FUN_14082e930(self, value);
}
}   // namespace f4m_14124aa30

// @f4 0x14124ab10
namespace f4m_14124ab10 {
uint8_t FUN_140ee3cf0();
uint32_t FUN_14082e930(char*, char*);
extern uint32_t DAT_145aa4390;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14124ab10(char* arg0)
{
    uint32_t value1 = DAT_145aa4390;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x64));
    if (value2 == value1) {
        uint8_t result3 = FUN_140ee3cf0();
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0xF0));
            FUN_14082e930(arg0, value4);
        }
        return;
    }
}
}   // namespace f4m_14124ab10

// @f4 0x14124ab50
namespace f4m_14124ab50 {
struct CameraState;
struct CameraController;

extern CameraController* DAT_145aa4358;
extern float DAT_14384e990;
extern float DAT_14384e978;

void FUN_1428201f0(CameraController*, float transition, bool interpolate,
                   uint32_t mode, bool reset);

struct CameraStateStack {
    uint64_t stackState[5];
    CameraState* currentState;
    uint64_t savedStates[22];
    CameraState* defaultState;

    CameraState* FUN_14124e930();
    void FUN_14082e930(CameraState* state);
    void FUN_14124ab50();
};

void CameraStateStack::FUN_14124ab50()
{
    FUN_14082e930(FUN_14124e930());
    CameraState* state = currentState;
    float transition = state && state == defaultState ? DAT_14384e990 : DAT_14384e978;
    FUN_1428201f0(DAT_145aa4358, transition, true, 0, false);
}
}   // namespace f4m_14124ab50

// @f4 0x14124abb0
namespace f4m_14124abb0 {
uint32_t FUN_1412571f0(char*, char*, char*);
uint32_t FUN_14083b090(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14124abb0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x140));
        if (value1 == value2) {
            return FUN_14083b090(value2, arg1, value1);
        }
        char* value3 = *reinterpret_cast<char**>((arg0 + 0xF0));
        return FUN_1412571f0(value3, arg1, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xF0));
    return FUN_1412571f0(value4, arg1, value1);
}
}   // namespace f4m_14124abb0

// @f4 0x14124abe0
namespace f4m_14124abe0 {
uint32_t FUN_1412571d0(char*, char*);
uint32_t FUN_14083b070(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14124abe0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x140));
        if (value1 == value2) {
            return FUN_14083b070(value2, value1);
        }
        char* value3 = *reinterpret_cast<char**>((arg0 + 0xF0));
        return FUN_1412571d0(value3, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xF0));
    return FUN_1412571d0(value4, value1);
}
}   // namespace f4m_14124abe0

// @f4 0x14124ac10
namespace f4m_14124ac10 {
extern "C" uint32_t DAT_145aa4390;
extern "C" void* DAT_145aa4388;
extern "C" bool FUN_140ee3cf0();
extern "C" void FUN_140ea38b0(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_14124aa30(void* self);

struct Obj_14124ac10 {
    uint8_t unk00[0x64];
    uint32_t unk64;
};

extern "C" void FUN_14124ac10(Obj_14124ac10* self)
{
    if (self->unk64 == DAT_145aa4390) {
        if (!FUN_140ee3cf0()) {
            FUN_140ea38b0(DAT_145aa4388, 0, 0);
            FUN_14124aa30(self);
        }
    }
}
}   // namespace f4m_14124ac10

// @f4 0x14124ac60
namespace f4m_14124ac60 {
class NiNode;
class ProcessLists {
public:
    void UpdateFollowersPackages();
};

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator+=(const NiPoint3& offset)
    {
        x += offset.x;
        y += offset.y;
        z += offset.z;
        return *this;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value);
    template <class U> unsigned int Add(U value);
};

enum CameraStateID : unsigned int { kTweenMenu = 6, kThirdPerson = 8, kDialogue = 12, kStateCount = 13 };

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Revert();
    virtual void SetCamera();
    virtual void OnStateTransition();
    virtual void OnAnimationEvent();
    virtual void OnCameraCollision();
    virtual void OnCameraTargetChanged();
    virtual void GetRotation() const;
    virtual void GetTranslation(NiPoint3& position) const;

    char stateData[0x20 - sizeof(void*)];
    CameraStateID stateID;
};

class DialogueCameraState : public TESCameraState {
public:
    void SetCameraTranslation(const NiPoint3& position);
    void SetPlayOpening(bool playOpening);
};

extern "C" void FUN_14083b130(DialogueCameraState* state, bool allowFirstPerson); // src: PC_PDB_2019 DialogueCameraState::SetAllow1stP
extern "C" void FUN_1427b02e0(bool enabled); // src: PC_PDB_2019 BSPrecomputedVisibility::EnableCameraZShift
extern "C" ProcessLists* DAT_1458cee98;
extern "C" unsigned int DAT_145aa4390;
extern "C" const NiPoint3 DAT_145c08e30;

class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiNode* cameraRoot;
    StatePtr currentState;
    bool enabled;
};

class PlayerCamera : public TESCamera {
public:
    void StartDialogueMode(bool abIsResume);

private:
    bool IsInThirdPerson() const
    {
        TESCameraState* state = currentState.get();
        return state ? state->stateID >= kThirdPerson : false;
    }

    char inputAndEventBases[0x64 - sizeof(TESCamera)];
    unsigned int hCameraTarget;
    BSTArray<StatePtr, BSTSmallArrayHeapAllocator<104> > TempReturnStatesA;
    StatePtr CameraStatesA[kStateCount];
    char cameraControlData[0x1a4 - 0x148];
    bool bAllowAutoVanityMode;
};

// src: PC_PDB_2019 0x14124ac60
void PlayerCamera::StartDialogueMode(bool abIsResume)
{
    if (hCameraTarget == DAT_145aa4390) {
        bAllowAutoVanityMode = false;
        NiPoint3 currentCameraPos;
        currentState.get()->GetTranslation(currentCameraPos);
        DialogueCameraState* dialogueState = static_cast<DialogueCameraState*>(CameraStatesA[kDialogue].get());
        currentCameraPos += DAT_145c08e30;
        dialogueState->SetCameraTranslation(currentCameraPos);
        FUN_1427b02e0(false);
        dialogueState->SetPlayOpening(!abIsResume);
        FUN_14083b130(dialogueState, !IsInThirdPerson());

        TESCameraState* state = currentState.get();
        TESCameraState* next = CameraStatesA[kDialogue].get();
        if (state && state == CameraStatesA[kTweenMenu].get()) {
            TempReturnStatesA.Add<TESCameraState*>(next);
        } else {
            TempReturnStatesA.Add(currentState);
            SetCameraState(next);
        }
        DAT_1458cee98->UpdateFollowersPackages();
    }
}
}   // namespace f4m_14124ac60

// @f4 0x14124ad90
namespace f4m_14124ad90 {
class TESCameraState;
class BSSceneGraph;
class NiCamera;
class ProcessLists;
class hknpShape;
class hknpBSWorld;

class DialogueCameraState {
public:
    uint64_t stateFields[67];
    uint8_t stateFlag0;
    uint8_t stateFlag1;
    uint8_t stateFlag2;
    bool bForceThirdPerson;
};

extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

class TESCamera {
public:
    void* pVtable;
    float fRotationInputX;
    float fRotationInputY;
    float fTranslationInputX;
    float fTranslationInputY;
    float fTranslationInputZ;
    float fZoomInput;
    void* pCameraRoot;
    TESCameraState* pCurrentState;
    bool bEnabled;
    uint8_t bPad31[7];
};

class BSInputEventReceiver {
public:
    void* pInputVtable;
    uint64_t uiInputFlags;
};

class PlayerCamera : public TESCamera {
public:
    BSInputEventReceiver kInputReceiver;
    void* pIdleInputSink;
    void* pUserEventSink;
    void* pOtherEventSink;
    uint32_t uiSingletonPad;
    uint32_t hCameraTarget;
    uint64_t aTempReturnStates[15];
    TESCameraState* CameraStatesA[12];
    DialogueCameraState* pDialogueCameraState;
    uint64_t uiCameraBodyId;
    hknpShape* spCameraShape;
    hknpBSWorld* spPhysicsWorld;
    uint32_t hSavedCollidedActor;
    uint32_t hCollisionIgnoredReference;
    float fWorldFOV;
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    NiPoint3 bufferedCameraPos;
    float fHeading;
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;

    void SetAllowAutoVanityMode(bool abAllow) {
        bAllowAutoVanityMode = !bDisableAutoVanityMode_G.uValue.b && abAllow;
    }

    void StopDialogueMode(bool abSwitchingTo1stP);
};

extern uint32_t DAT_145aa4390;
extern PlayerCamera* DAT_1458ceb28;
extern BSSceneGraph* DAT_145aa4358;
extern Setting DAT_14384e988;
extern Setting DAT_14384e970;
extern ProcessLists* DAT_1458cee98;

extern "C" void FUN_1427b02e0(bool abEnable);
extern "C" void FUN_140f0a200(ProcessLists* apLists);
extern "C" TESCameraState* FUN_14124e930(PlayerCamera* apCamera);
extern "C" void FUN_14124a190(PlayerCamera* apCamera);
extern "C" void FUN_14082e930(TESCamera* apCamera, TESCameraState* apState);
extern "C" void FUN_1428201f0(BSSceneGraph* apSceneGraph, float afFOV, bool abUpdate, NiCamera* apCamera, bool abIgnore);

// src: PC_PDB_2019 0x14124ad90
void PlayerCamera::StopDialogueMode(bool abSwitchingTo1stP)
{
    if (hCameraTarget == DAT_145aa4390) {
        if (!abSwitchingTo1stP || (pDialogueCameraState && pDialogueCameraState->bForceThirdPerson)) {
            FUN_14082e930(this, FUN_14124e930(this));
        } else {
            FUN_14124e930(this);
            FUN_14124a190(DAT_1458ceb28);
        }

        float fFOV = (pCurrentState && pCurrentState == CameraStatesA[0])
            ? DAT_14384e988.uValue.f
            : DAT_14384e970.uValue.f;
        FUN_1428201f0(DAT_145aa4358, fFOV, true, 0, false);

        SetAllowAutoVanityMode(true);
        FUN_1427b02e0(!abSwitchingTo1stP);
        FUN_140f0a200(DAT_1458cee98);
    }
}
}   // namespace f4m_14124ad90

// @f4 0x14124ae60
namespace f4m_14124ae60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x38];
    unsigned char m68;
    uint8_t pad69[0x8f];
    void* mf8;
    uint8_t pad100[0x10];
    void* m110;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x28];
    float m28;
    float m2c;
    float m30;
};

struct Object4
{
    uint8_t pad0[0x2a];
    unsigned char m2a;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern "C" Object4* DAT_145aa4278;
extern "C" void* FUN_14082e930(void*, void*);
extern "C" void* FUN_1412455c0(void*, void*);
extern "C" bool FUN_141249d70(void*, StackObj20*, bool);
extern "C" void* FUN_14124e930(void*);
extern "C" uint32_t FUN_14124ee90(void*, void*);
extern "C" uint32_t FUN_14124fd50(void*, void*);

void FUN_14124ae60(Object* apArg1, bool apArg2)
{
    unsigned char tmp[16];
    StackObj20 tmp2;
    if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->mf8)
    {
        void* result = FUN_14124e930(apArg1);
        FUN_14082e930(apArg1, result);
    }
    else
    {
        apArg1->m28->vf12(tmp);
        FUN_141249d70(apArg1, &tmp2, true);
        Object3* value11;
        void* value5 = apArg1->mf8;
        if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->m110)
        {
            FUN_14124ee90(&apArg1->m68, value5);
            value11 = (Object3*)value5;
        }
        else
        {
            FUN_14124fd50(&apArg1->m68, &apArg1->m28);
            FUN_14082e930(apArg1, value5);
            value11 = (Object3*)value5;
        }
        value11->m28 = tmp2.m0;
        value11->m2c = tmp2.m4;
        value11->m30 = tmp2.m8;
        FUN_1412455c0(value11, tmp);
    }
    if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->mf8 && apArg2)
    {
        DAT_145aa4278->m2a = 1;
        return;
    }
    DAT_145aa4278->m2a = 0;
}
}   // namespace f4m_14124ae60

// @f4 0x14124af80
namespace f4m_14124af80 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct Rotation
{
    float x;
    float y;
    float z;
    float w;
};

struct CameraSource;

struct CameraSourceDispatch
{
    void (*methods[12])();
    void (*readRotation)(CameraSource* source, Rotation* rotation);
};

struct CameraSource
{
    const CameraSourceDispatch* dispatch;
};

struct CameraPose
{
    unsigned char stateBeforePosition[0x28];
    Vector3 position;
};

struct CameraController
{
    unsigned char stateBeforeSource[0x28];
    CameraSource* source;
    unsigned char stateBeforePose[0xc8];
    CameraPose* pose;
    unsigned char stateBeforeCustomPose[0xaa];
    bool customPose;
};

void FUN_141249d70(CameraController* controller, Vector3* position, bool update);
void FUN_1412455c0(CameraPose* pose, const Rotation* rotation);

void FUN_14124af80(CameraController* controller)
{
    const bool customPose = !controller->customPose;
    controller->customPose = customPose;
    if (customPose)
    {
        Rotation rotation;
        CameraSource* source = controller->source;
        source->dispatch->readRotation(source, &rotation);

        Vector3 position;
        FUN_141249d70(controller, &position, true);
        CameraPose* pose = controller->pose;
        pose->position.x = position.x;
        pose->position.y = position.y;
        pose->position.z = position.z;
        FUN_1412455c0(pose, &rotation);
    }
}
}   // namespace f4m_14124af80
