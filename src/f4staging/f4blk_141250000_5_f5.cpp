// src/f4staging/f4blk_141250000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141255de0
namespace f4m_141255de0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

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

private:
    T* m_pObject;
};

class NiMatrix3 {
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
    NiMatrix3 localRotate;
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

class PlayerCamera : public TESCamera {
public:
    void StopTweenMenuMode();
    void SetWorldFOV(const float& fov) { worldFOV = fov; }

private:
    uint64_t uiUnk38[38];   // 0x38
    float worldFOV;         // 0x168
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

protected:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
};

class TweenMenuCameraState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void UpdateInterpolation();

private:
    NiQuaternion InitialRotation;
    float fInitialFOV;
    NiPoint2 CurrentAddedRot;
    NiPoint2 TargetAddedRot;
    float fCurrentAddedFOV;
    float fTargetAddedFOV;
    bool bEndingState;
};

// src: PC_PDB_2019 0x141255de0
void TweenMenuCameraState::Update(BSTSmartPointer<TESCameraState>&)
{
    UpdateInterpolation();
    static_cast<PlayerCamera*>(camera)->SetWorldFOV(fInitialFOV + fCurrentAddedFOV);

    NiQuaternion newRotation;
    GetRotation(newRotation);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        NiMatrix3 newRotMatrix;
        newRotation.ToRotation(newRotMatrix);
        spcameraRoot->localRotate = newRotMatrix;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }

    if (bEndingState && fCurrentAddedFOV == fTargetAddedFOV) {
        bEndingState = false;
        static_cast<PlayerCamera*>(camera)->StopTweenMenuMode();
    }
}
}   // namespace f4m_141255de0
