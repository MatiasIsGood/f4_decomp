// src/f4staging/f4blk_141240000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141246100
namespace f4m_141246100 {
class Actor;

enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }

private:
    struct VTable {
        void (*precedingMethods[36])();
        SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState*);
    };
    const VTable* vtable;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor {
public:
    float GetHeading() const { return vtable->GetHeading(this); }
    SIT_SLEEP_STATE GetSitSleepState() const { return actorState.GetSitSleepState(); }
    void SetLooking(float heading);
    void DecRefCount() { handleRefObject.DecRefCount(); }

private:
    struct VTable {
        void (*precedingMethods[199])();
        float (*GetHeading)(const Actor*);
    };
    const VTable* vtable;
    char beforeHandleRefObject[0x20 - sizeof(void*)];
    BSHandleRefObject handleRefObject;
    char beforeActorState[0x128 - 0x20 - sizeof(BSHandleRefObject)];
    ActorState actorState;
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class TESCamera {
public:
    virtual ~TESCamera();
};

class PlayerCamera : public TESCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& target) const;
    bool GetAllowAutoVanityMode() const { return allowAutoVanityMode; }
    void SetAllowAutoVanityMode(bool allowed);

private:
    char beforeAllowAutoVanityMode[0x1a4 - sizeof(TESCamera)];
    bool allowAutoVanityMode;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

protected:
    char beforeCamera[0x18 - sizeof(void*)];
    TESCamera* camera;
};

class ThirdPersonState : public TESCameraState {
protected:
    float GetTargetYawHelper(NiPointer<Actor>& target);

    char beforePitch[0xe8 - sizeof(TESCameraState)];
    float fCurrentPitch;
    float fTargetPitch;
    float fCurrentYaw;
    float fTargetYaw;
    char remainingThirdPersonData[0x138 - 0xf8];
};

class FurnitureCameraState : public ThirdPersonState {
public:
    virtual void Begin();

private:
    float fOrigSittingHeading;
    NiPoint3 FocusTranslate;
    float fZoom;
    float fPitch;
    float fYaw;
    bool bIgnoreFurnitureEnterStop;
    bool bUseCurrentHeading;
    bool bPrevAllowAutoVanity;
};

// src: PC_PDB_2019 0x141246100
void FurnitureCameraState::Begin()
{
    NiPointer<Actor> sptarget;
    if (static_cast<PlayerCamera*>(camera)->GetCameraTarget(sptarget) &&
        sptarget->GetSitSleepState() == kNotSittingOrSleeping) {
        fOrigSittingHeading = sptarget->GetHeading();
    }
    bPrevAllowAutoVanity = static_cast<PlayerCamera*>(camera)->GetAllowAutoVanityMode();
    static_cast<PlayerCamera*>(camera)->SetAllowAutoVanityMode(false);
    if (sptarget.get())
        sptarget->SetLooking(0.0f);

    const float targetYaw = GetTargetYawHelper(sptarget);
    fCurrentPitch = fTargetPitch;
    fCurrentYaw = fTargetYaw = targetYaw;
}
}   // namespace f4m_141246100
