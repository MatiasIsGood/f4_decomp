// src/f4staging/f4blk_141240000_3_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>

// @f4 0x141243220
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141243220 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class __declspec(align(16)) NiMatrix3 {
public:
    struct Row {
        Row& operator=(const Row& other)
        {
            x = other.x;
            y = other.y;
            z = other.z;
            w = other.w;
            return *this;
        }

        float x, y, z, w;
    };
    Row entry[3];
};

class NiQuaternion;
// NiQuaternion::ToRotation
void FUN_1401a27b0(const NiQuaternion* apQuat, NiMatrix3& arMatrix);

class NiQuaternion {
public:
    void ToRotation(NiMatrix3& matrix) const { FUN_1401a27b0(this, matrix); }

    float w, x, y, z;
};

void FUN_1401a27b0(const NiQuaternion* apQuat, NiMatrix3& arMatrix)
{
    const float fX2 = apQuat->x + apQuat->x;
    const float fY2 = apQuat->y + apQuat->y;
    const float fZ2 = apQuat->z + apQuat->z;
    const float fWX = apQuat->w * fX2;
    const float fWY = apQuat->w * fY2;
    const float fWZ = apQuat->w * fZ2;
    const float fXX = apQuat->x * fX2;
    const float fXY = apQuat->x * fY2;
    const float fXZ = apQuat->x * fZ2;
    const float fYY = apQuat->y * fY2;
    const float fYZ = apQuat->y * fZ2;
    const float fZZ = apQuat->z * fZ2;
    arMatrix.entry[0].x = 1.0f - (fYY + fZZ);
    arMatrix.entry[0].y = fXY - fWZ;
    arMatrix.entry[0].z = fXZ + fWY;
    arMatrix.entry[1].x = fXY + fWZ;
    arMatrix.entry[1].y = 1.0f - (fXX + fZZ);
    arMatrix.entry[1].z = fYZ - fWX;
    arMatrix.entry[2].x = fXZ - fWY;
    arMatrix.entry[2].y = fYZ + fWX;
    arMatrix.entry[2].z = 1.0f - (fXX + fYY);
}

class NiTimeController;
class NiExtraData;
class NiNode;
class NiAVObject;

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(0), context(0), flags(0) {}

private:
    float time;
    const NiAVObject* camera;
    void* context;
    uint32_t flags;
};

class NiAVObject : public NiRefObject {
public:
    void Update(NiUpdateData& update);

    void* name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    NiNode* parent;
    NiMatrix3 localRotate;     // 0x30
    NiPoint3 localTranslate;   // 0x60
    float localScale;          // 0x6c
};

class NiNode : public NiAVObject {};

// ---- weapons ----
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;   // 0x8
};

// the object at TESObjectWEAP::InstanceData+0x98 (not the zoom data, which GetIronSightFOV reads at +0x90): its float at
// +0x20 is a sighted-transition time that falls back to fIronSightsAnimSec (name reasoned, not from the PDB)
class WeaponSightsData {
public:
    char cPad000[0x20];
    float fSightedTransitionSec;   // 0x20
};

class TESObjectWEAP {
public:
    struct InstanceData : public TBO_InstanceData {
    public:
        char cPad010[0x88];
        WeaponSightsData* pSightsData;   // 0x98
    };

    float GetIronSightFOV(const InstanceData* apInstance) const;
    float CalcSightsAdjustedFOV(float afFOV, const InstanceData* apInstance) const;
    static float QDefaultFOVMult();

    char cPad000[0x198];
    InstanceData weaponData;   // 0x198
};

template <class T>
class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }

    T* pObject;                                   // 0x0
    typename T::InstanceData* spInstanceData;     // 0x8
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

// ---- actors ----
class MagicItem;
class MovementControllerNPC {
public:
    bool GetControlsDriven() const;
};

class Actor {
public:
    bool IsAttacking(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
    bool IsCasting(MagicItem* apItem);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    bool IsOnMovingObject(bool abCheckParent) const;
    bool IsOnMount() const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const;

    bool IsInIronSights() const { return nGunState == 6 || nGunState == 8; }

    char cPad000[0xd0];
    NiPoint3 kLocation;      // 0xd0
    char cPad0DC[0x54];
    unsigned int uiState0;   // 0x130
    unsigned int bReanimating : 1;   // 0x134
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
};

class PlayerCharacter : public Actor {
public:
    void Update1stPersonLights(NiPoint3& arOffset);
    void UpdateISM(unsigned short ausIndex, float afStrength);
};

class VATS {
public:
    float GetPlayerUpdateMult() const;

    char cPad000[0x40];
    int eMode;   // 0x40
};

class TESCameraState;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& root);
};

class PlayerCamera : public TESCamera {
public:
    void UpdateTargetLooking();
    NiQuaternion ApplyCameraShake(const NiQuaternion& arRotation);
    float GetDefaultFOV() const;
    void SetFOVAdjust(float afTarget, float afSpeed);

    char cPad008[0x160];
    float fWorldFOV;           // 0x168
    float f1stPersonFOV;       // 0x16c
    float fFOVAdjustCurrent;   // 0x170
    float fFOVAdjustTarget;    // 0x174
    float fFOVAdjustPerSec;    // 0x178
    float fFOVAnimatorAdjust;  // 0x17c
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);
    virtual void GetRotation(NiQuaternion& rotation);
    virtual void GetTranslation(NiPoint3& translation);

protected:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
};

extern VATS* DAT_1458e2a30;              // VATS::pinstanceS
extern PlayerCamera* DAT_1458ceb28;      // PlayerCamera::pinstanceS
// the player singleton: an 8-byte pointer wrapper (as in the matched PlayerCamera functions)
struct PlayerPointer {
    operator PlayerCharacter*() const { return pPlayer; }
    PlayerCharacter* operator->() const { return pPlayer; }
    PlayerCharacter* pPlayer;   // 0x0
};
extern PlayerPointer DAT_145aa4388;
extern float DAT_145b5b6d0;              // the frame delta
extern const BGSEquipIndex DAT_1436e000c;
extern BGSEquipIndex DAT_1458e2998;
extern float DAT_14384e990;              // fDefault1stPersonFOV:Display
extern const NiPoint3 DAT_145c08da0;     // NiPoint3::ZERO
extern float DAT_1438046c8;              // f1stDampeningResetValue
extern float DAT_1438046cc;              // fMaxMovementVelocityToDampen
extern float DAT_1438046d0;              // fDampeningRampSpeed
extern const float DAT_142c7f040;        // a const float (0.25) in TESObjectWEAP.cpp's data, next to its vftables: the sighted-transition default

extern SettingT<INISettingCollection> f1stPitchOffsetTarget_G;
extern SettingT<INISettingCollection> f1stHorzDampeningSpringConstant_G;
extern SettingT<INISettingCollection> f1stHorzDampeningVelocityDampening_G;
extern SettingT<INISettingCollection> f1stVertDampeningSpringConstant_G;
extern SettingT<INISettingCollection> f1stVertDampeningVelocityDampening_G;
extern SettingT<GameSettingCollection> fIronSightsAnimSec;

template <class T>
inline T NiClamp(T tValue, T tLow, T tHigh)
{
    if (tValue > tHigh)
        return tHigh;
    if (tValue < tLow)
        return tLow;
    return tValue;
}

class FirstPersonState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void UpdateSittingRotation();
    float GetInitialPitchOffsetMult();
    void CalculatePitchOffsetMult(float afTarget);
    void UpdatePitchOffset();

    NiPoint3 LastPosition;             // 0x28
    NiPoint3 LastFrameSpringVelocity;  // 0x34
    NiPoint3 DampeningOffset;          // 0x40
    NiAVObject* p1stPersonCameraObj;   // 0x50
    NiNode* p1stPersonFOVControl;      // 0x58
    float fSittingRotation;            // 0x60
    float fSittingPitch;               // 0x64
    float fCurrPitchOffsetMult;        // 0x68
    float fPrevPitchOffsetMult;        // 0x6c
    float fCurrentPitchOffset;         // 0x70
    float fTargetPitchOffset;          // 0x74
    float fIronSightsAnim;             // 0x78
    float DampeningWeight;             // 0x7c
    bool bCameraOverride;              // 0x80
    bool bCameraPitchOverride;         // 0x81
    bool bIsOffsettingPitch;           // 0x82
    bool bTogglePOVPressRegistered;    // 0x83
    bool bPrevInIronSights;            // 0x84
};

// src: PC_PDB_2019 0x141243220
void FirstPersonState::Update(BSTSmartPointer<TESCameraState>&)
{
    static_cast<PlayerCamera*>(camera)->UpdateTargetLooking();
    UpdateSittingRotation();

    if (DAT_1458e2a30->eMode == 0) {
        if (!bCameraPitchOverride && !DAT_145aa4388->IsAttacking(DAT_1436e000c) && !DAT_145aa4388->GetBlocking() && !DAT_145aa4388->IsCasting(0)) {
            if (!bIsOffsettingPitch) {
                bIsOffsettingPitch = true;
                fPrevPitchOffsetMult = fCurrPitchOffsetMult = GetInitialPitchOffsetMult();
            }
            const float fTarget = f1stPitchOffsetTarget_G.uValue.f;
            if (fCurrPitchOffsetMult < fTarget * 0.99f || fCurrPitchOffsetMult > fTarget * 1.01f)
                CalculatePitchOffsetMult(fTarget);
        } else {
            if (bIsOffsettingPitch) {
                bIsOffsettingPitch = false;
                fPrevPitchOffsetMult = fCurrPitchOffsetMult = GetInitialPitchOffsetMult();
            }
            if (fCurrPitchOffsetMult < 0.99f || fCurrPitchOffsetMult > 1.01f)
                CalculatePitchOffsetMult(1.0f);
        }
    }

    DAT_1458ceb28->fWorldFOV = DAT_14384e990;
    UpdatePitchOffset();

    NiPoint3 newPosition;
    GetTranslation(newPosition);
    NiQuaternion newRotation;
    GetRotation(newRotation);

    float fHorzSpring = 0.0f;
    const NiPoint3 kPlayerPos = DAT_145aa4388->kLocation;
    const NiPoint3 kDelta = LastPosition - kPlayerPos;
    const bool bReset = sqrtf(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z) > DAT_1438046c8;
    const bool bControlsDriven = DAT_145aa4388->QMovementControllerNPC() && DAT_145aa4388->QMovementControllerNPC()->GetControlsDriven();
    const float fDelta = DAT_145b5b6d0;

    float fWeight;
    if (!DAT_145aa4388->IsOnMovingObject(false) && !DAT_145aa4388->IsOnMount() && LastFrameSpringVelocity.Length() <= DAT_1438046cc && !bCameraOverride && bControlsDriven) {
        fWeight = DampeningWeight + DAT_1438046d0 * fDelta;
        if (fWeight >= 1.0f)
            fWeight = 1.0f;
    } else {
        fWeight = DampeningWeight - DAT_1438046d0 * fDelta;
        if (fWeight <= 0.0f)
            fWeight = 0.0f;
    }
    DampeningWeight = fWeight;

    NiPoint3 kOffset;
    if (bReset) {
        kOffset = DAT_145c08da0;
    } else {
        fHorzSpring = powf(f1stHorzDampeningSpringConstant_G.uValue.f, fDelta);
        kOffset = (kDelta * fHorzSpring + LastFrameSpringVelocity * (f1stHorzDampeningVelocityDampening_G.uValue.f * fDelta)) * fWeight;
        kOffset.z = (kDelta.z * powf(f1stVertDampeningSpringConstant_G.uValue.f, fDelta) + f1stVertDampeningVelocityDampening_G.uValue.f * fDelta * LastFrameSpringVelocity.z) * fWeight;
    }
    newPosition += kOffset;
    DampeningOffset = kOffset;
    LastPosition = NiPoint3(kPlayerPos.x + kOffset.x, kPlayerPos.y + kOffset.y, kPlayerPos.z + kOffset.z);
    LastFrameSpringVelocity = (!bReset && fDelta != 0.0f) ? NiPoint3((kOffset.x - kDelta.x) / fDelta, (kOffset.y - kDelta.y) / fDelta, (kOffset.z - kDelta.z) / fDelta) : DAT_145c08da0;

    DAT_145aa4388->Update1stPersonLights(DampeningOffset);
    newRotation = static_cast<PlayerCamera*>(camera)->ApplyCameraShake(newRotation);
    static_cast<PlayerCamera*>(camera)->fFOVAnimatorAdjust = 0.0f;

    BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
    const float fFOVMult = weapon.pObject ? weapon.pObject->GetIronSightFOV(weapon.spInstanceData) : TESObjectWEAP::QDefaultFOVMult();
    float fAnimSec = 0.0f;
    if (weapon.pObject)
        fAnimSec = (weapon.spInstanceData && weapon.spInstanceData->pSightsData) ? weapon.spInstanceData->pSightsData->fSightedTransitionSec
                 : (weapon.pObject->weaponData.pSightsData ? weapon.pObject->weaponData.pSightsData->fSightedTransitionSec : DAT_142c7f040);
    if (fAnimSec <= 0.0f)
        fAnimSec = fIronSightsAnimSec.uValue.f;

    const bool bDefaultFOV = fFOVMult == TESObjectWEAP::QDefaultFOVMult() || fFOVMult == 0.0f;
    const bool bAdjusting = fIronSightsAnim > 0.0f && fabs(static_cast<PlayerCamera*>(camera)->fFOVAdjustCurrent) > 0.0f;

    if (!bDefaultFOV && DAT_145aa4388->IsInIronSights()) {
        const float fDefaultFOV = DAT_1458ceb28->GetDefaultFOV();
        static_cast<PlayerCamera*>(camera)->SetFOVAdjust(weapon.pObject->CalcSightsAdjustedFOV(fDefaultFOV, weapon.spInstanceData) - fDefaultFOV, fAnimSec);
    } else if (!DAT_145aa4388->IsInIronSights() && bPrevInIronSights && bAdjusting) {
        static_cast<PlayerCamera*>(camera)->SetFOVAdjust(0.0f, fAnimSec);
    }
    bPrevInIronSights = DAT_145aa4388->IsInIronSights();

    const float fFrame = DAT_145b5b6d0;
    const float fStep = fFrame * DAT_1458e2a30->GetPlayerUpdateMult();
    float fAnim = fIronSightsAnim + (bPrevInIronSights ? fStep / fAnimSec : -fStep / fAnimSec);
    fIronSightsAnim = NiClamp(fAnim, 0.0f, 1.0f);

    if (p1stPersonFOVControl && !bAdjusting) {
        const float fISMIndex = p1stPersonFOVControl->localTranslate.x;
        const float fISMStrength = p1stPersonFOVControl->localTranslate.y;
        static_cast<PlayerCamera*>(camera)->fFOVAnimatorAdjust = p1stPersonFOVControl->localTranslate.z;
        DAT_145aa4388->UpdateISM((unsigned short)fISMIndex, fISMStrength);
    }

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        NiMatrix3 rot;
        newRotation.ToRotation(rot);
        spcameraRoot->localRotate = rot;
        spcameraRoot->localTranslate = newPosition + DAT_145aa4388->kLocation;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }
}
}   // namespace f4m_141243220
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
