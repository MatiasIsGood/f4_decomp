// src/f4staging/f4blk_141240000_1_f5_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x141241c90
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141241c90 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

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

class NiMatrix3 {
public:
    struct Row {
        float x, y, z, w;
    };
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        entry[0].x = other.entry[0].x; entry[0].y = other.entry[0].y; entry[0].z = other.entry[0].z; entry[0].w = other.entry[0].w;
        entry[1].x = other.entry[1].x; entry[1].y = other.entry[1].y; entry[1].z = other.entry[1].z; entry[1].w = other.entry[1].w;
        entry[2].x = other.entry[2].x; entry[2].y = other.entry[2].y; entry[2].z = other.entry[2].z; entry[2].w = other.entry[2].w;
        return *this;
    }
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

class NiPoint2 {
public:
    float x, y;
};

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

    BSFixedString name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    NiNode* parent;
    NiMatrix3 localRotate;     // 0x30
    NiPoint3 localTranslate;   // 0x60
    float localScale;          // 0x6c
    NiMatrix3 worldRotate;     // 0x70
    NiPoint3 worldTranslate;   // 0xa0
};

class NiNode : public NiAVObject {};

class TESCameraState;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& root);

protected:
    NiPoint2 rotation;
    NiPoint3 translation;
    float zoom;
    NiNode* cameraRoot;
    TESCameraState* currentState;
    bool enabled;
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

public:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
    uint32_t uiUnk24;
};


extern float DAT_143804650;
extern float DAT_145b5b6d0;
extern const float DAT_1438045d8;

class AutoVanityState;

class Actor {
public:
    NiAVObject* Get3D(bool abBackOnly) const;   // TESObjectREFR::Get3D (virtual, +0x458 in the game)
    float GetEyeLevel() const;
    void DecRefCount();                         // BSHandleRefObject (at +0x20)
};

class PlayerCamera : public TESCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
    bool ApplyCameraCaster(const NiPoint3& arOrigin, NiPoint3& arPosition, Actor*& arpHitActor, NiPoint3* apHitNormal);
    void CollideAndFadeOutActor(NiPoint3& arPosition, Actor*& arpActor, bool abFade);
};

extern NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern Actor* DAT_1459d6fd0;     // the player
extern float DAT_143804620;
extern float DAT_143804638;

// AutoVanityState::GetTranslation (out of line in the game). Defined here so the compiler sees its body:
// it reads the rotation and passes the translation on to the PlayerCamera.
void FUN_141241ec0(const TESCameraState* apState, NiPoint3& arTranslation, const NiMatrix3& arRotation)
{
    PlayerCamera* pCamera = static_cast<PlayerCamera*>(apState->camera);
    NiPointer<Actor> spTarget;
    if (!pCamera->GetCameraTarget(spTarget)) {
        arTranslation = DAT_145c08da0;
        return;
    }

    NiPointer<NiAVObject> sp3D = spTarget->Get3D(false);
    if (!sp3D)
        return;

    arTranslation = sp3D->worldTranslate;
    arTranslation.z += spTarget->GetEyeLevel();
    const NiPoint3 kOrigin = arTranslation;

    NiPoint3 kOffset = DAT_145c08da0;
    if (spTarget == DAT_1459d6fd0)
        kOffset.y -= DAT_143804620;
    else
        kOffset.y -= DAT_143804638;

    arTranslation.x = kOrigin.x + (arRotation.entry[0].x * kOffset.x + arRotation.entry[1].x * kOffset.y + arRotation.entry[2].x * kOffset.z);
    arTranslation.y = kOrigin.y + (arRotation.entry[0].y * kOffset.x + arRotation.entry[1].y * kOffset.y + arRotation.entry[2].y * kOffset.z);
    arTranslation.z = kOrigin.z + (arRotation.entry[0].z * kOffset.x + arRotation.entry[1].z * kOffset.y + arRotation.entry[2].z * kOffset.z);

    Actor* pHitActor = 0;
    pCamera->ApplyCameraCaster(kOrigin, arTranslation, pHitActor, 0);
    pCamera->CollideAndFadeOutActor(arTranslation, pHitActor, true);
}

class AutoVanityState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void GetTranslation(NiPoint3& arTranslation, const NiMatrix3& arRotation) const { FUN_141241ec0(this, arTranslation, arRotation); }

    float fAutoVanityRot;   // 0x28
};

// src: PC_PDB_2019 0x141241c90
void AutoVanityState::Update(BSTSmartPointer<TESCameraState>&)
{
    NiQuaternion newRotation;
    GetRotation(newRotation);
    NiMatrix3 newRotMatrix;
    newRotation.ToRotation(newRotMatrix);
    NiPoint3 newPosition;
    GetTranslation(newPosition, newRotMatrix);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        spcameraRoot->localRotate = newRotMatrix;
        spcameraRoot->localTranslate = newPosition;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }

    const float fMax = DAT_1438045d8;
    const float fDelta = DAT_145b5b6d0 * DAT_143804650;
    if (fMax >= 0.0f) {
        fAutoVanityRot -= fDelta;
        if (fAutoVanityRot > fMax)
            fAutoVanityRot = fmodf(fAutoVanityRot, fMax);
        else if (fAutoVanityRot < 0.0f)
            fAutoVanityRot = fmodf(fAutoVanityRot, fMax) + fMax;
    } else {
        fAutoVanityRot -= fDelta;
    }
}
}   // namespace f4m_141241c90
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
