// src/f4staging/f4blk_141240000_5_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1412453d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1412453d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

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
    NiMatrix3 localRotate;     // 0x30
    NiPoint3 localTranslate;   // 0x60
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

protected:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
    uint32_t uiUnk24;
};


template <class T>
class BSTPoint2 {
public:
    BSTPoint2& operator=(const BSTPoint2& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        return *this;
    }

    T x, y;
};

extern BSTPoint2<float> DAT_143845a70;

class UI;
extern UI* DAT_1458d0898;

class UI {
public:
    static UI* GetSingleton() { return DAT_1458d0898; }
    bool GetMenuOpen(const BSFixedString& arName);
};

namespace InterfaceStrings {
    const BSFixedString& QConsole();
}

class FreeCameraState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void UpdateMovement();

    NiPoint3 Translation;                 // 0x28
    BSTPoint2<float> Rotation;            // 0x34
    BSTPoint2<float> UpDown;              // 0x3c
    BSTPoint2<float> LeftThumbstick;      // 0x44
    BSTPoint2<float> RightThumbstick;     // 0x4c
    short iWorldZDirection;               // 0x54
    bool bRunInput;                       // 0x56
    bool bLockToZPlane;                   // 0x57
};

// src: PC_PDB_2019 0x1412453d0
void FreeCameraState::Update(BSTSmartPointer<TESCameraState>&)
{
    if (UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QConsole())) {
        iWorldZDirection = 0;
        UpDown = DAT_143845a70;
    }
    UpdateMovement();

    NiQuaternion newRotation;
    GetRotation(newRotation);
    NiPoint3 newPosition;
    GetTranslation(newPosition);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        NiMatrix3 newRotMatrix;
        newRotation.ToRotation(newRotMatrix);
        spcameraRoot->localRotate = newRotMatrix;
        spcameraRoot->localTranslate = newPosition;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }
}
}   // namespace f4m_1412453d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
