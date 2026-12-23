// src/f4staging/f4blk_141240000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <intrin.h>

// @f4 0x14124e110
namespace f4m_14124e110 {
// src: PC_PDB_2019 0x14124e110

class BGSLoadFormBuffer
{
public:
    unsigned char pad_0000[0x48];
    unsigned short usFlags;   // 0x48
    bool QLoadingGame() const { return ((usFlags >> 2) & 1) != 0; }
};

class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    unsigned char pad_0008[0x8];
    unsigned int uiRefCount;   // 0x10
};

template<class T> struct BSTSmartPointerIntrusiveRefCount {};

template<class T, template<class> class RC> class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer& operator=(T* p)
    {
        T* pOld = pPtr;
        if (pOld != p)
        {
            if (p) _InterlockedIncrement((long*)&p->uiRefCount);
            pPtr = p;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0) delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> TESCameraStatePtr;

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    unsigned int uiCapacity;   // 0x0, bit 31 = local storage
    unsigned int pad_0004;
};

template<class T, int N> class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore
{
public:
    union { T* pHeap; void* kLocal[N]; } kData;
    unsigned int uiSize;
    T* GetData() { return (uiCapacity >> 31) ? (T*)&kData : kData.pHeap; }
    __forceinline void Clear()
    {
        if (GetData())
        {
            unsigned int n = uiSize;
            T* p = GetData();
            for (unsigned int i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            uiSize = 0;
        }
    }
};

template<class T> class NiPointer
{
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

class HandleManager;
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arPtr);
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > CreateHandle(T* apObj);
};

namespace UserEvents { enum INPUT_CONTEXT_ID { ICI_10 = 10 }; }
class ControlMap
{
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};
extern ControlMap* DAT_1459da210;

void SetCameraShakeData(float afStrength, float afDuration);

extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;
extern SettingT<INISettingCollection> DAT_14384e970;
extern SettingT<INISettingCollection> DAT_14384e988;
extern unsigned int DAT_1438cce04;
extern Actor* DAT_145aa4388;
__forceinline BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > MakeActorHandle(Actor* p)
{
    if ((p->BSHandleRefObject::m_uiRefCount & 0x3ff) == 0)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > h;
        h.iBits = DAT_1438cce04;
        return h;
    }
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(p);
}

class TESCamera
{
public:
    void SetCameraState(TESCameraState* apState);
    unsigned char pad_0008[0x28];
    TESCameraStatePtr spCurrentState;   // 0x28
    unsigned char pad_0030[0x38 - 0x30];
};

class PlayerCamera : public TESCamera
{
public:
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    static void RestoreReferenceCollisionGroup(TESObjectREFR& arRef, unsigned int auiGroup);
    void SetAllowAutoVanityMode(bool ab) { if (ab) bAllowAutoVanityMode = bDisableAutoVanityMode_G.uValue.b == false; else bAllowAutoVanityMode = false; }

    unsigned char pad_0038[0x64 - 0x38];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hCameraTarget;   // 0x64
    BSTSmallArray<TESCameraStatePtr, 13> TempReturnStatesA;   // 0x68
    TESCameraStatePtr CameraStatesA[13];   // 0xe0
    unsigned char pad_0148[0x160 - 0x148];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hSavedCollidedActor;   // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hCollisionIgnoredReference;   // 0x164
    float fWorldFOV;   // 0x168
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    float bufferedCameraPos[3];
    float fHeading;
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;
    bool bAdjustFOV;
    bool bTrailerCameraMode;
    bool bPipboyMode;
    bool bSavedFadeOutCloseActors;
};

void PlayerCamera::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (spCurrentState && spCurrentState == CameraStatesA[3])
        DAT_1459da210->PopInputContext(UserEvents::ICI_10);

    SetCameraShakeData(0.0f, 0.0f);

    SetAllowAutoVanityMode(true);
    bBowZoomedIn = false;
    bFreeRotationReady = true;
    fWorldFOV = DAT_14384e970.uValue.f;
    f1stPersonFOV = DAT_14384e988.uValue.f;
    fFOVAdjustCurrent = 0.0f;
    fFOVAdjustTarget = 0.0f;
    fFOVAdjustPerSec = 0.0f;
    fFOVAnimatorAdjust = 0.0f;
    bAdjustFOV = true;

    NiPointer<TESObjectREFR> spignoreRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollisionIgnoredReference, spignoreRef);
    unsigned int& rGroup = uiFurnitureCollisionGroup;
    if (rGroup != 0xFFFFFFFF && spignoreRef)
        RestoreReferenceCollisionGroup(*spignoreRef, rGroup);
    hCollisionIgnoredReference.iBits = DAT_1438cce04;
    rGroup = 0xFFFFFFFF;

    CameraStatesA[0]->Revert(apLoadGameBuffer);
    CameraStatesA[8]->Revert(apLoadGameBuffer);
    CameraStatesA[1]->Revert(apLoadGameBuffer);
    CameraStatesA[2]->Revert(apLoadGameBuffer);
    CameraStatesA[3]->Revert(apLoadGameBuffer);
    CameraStatesA[4]->Revert(apLoadGameBuffer);
    CameraStatesA[9]->Revert(apLoadGameBuffer);
    CameraStatesA[6]->Revert(apLoadGameBuffer);
    CameraStatesA[10]->Revert(apLoadGameBuffer);
    CameraStatesA[5]->Revert(apLoadGameBuffer);
    CameraStatesA[11]->Revert(apLoadGameBuffer);
    CameraStatesA[7]->Revert(apLoadGameBuffer);
    CameraStatesA[12]->Revert(apLoadGameBuffer);

    Actor* pPlayer = DAT_145aa4388;
    if (pPlayer)
    {
        hCameraTarget = MakeActorHandle(pPlayer);
    }

    spCurrentState = 0;
    TempReturnStatesA.Clear();

    if (apLoadGameBuffer->QLoadingGame())
        SetCameraState(CameraStatesA[0]);

    bZeroOutPitch = false;
    fTimeInPitchZero = 0.0f;
    fOriginalPitchToZero = 0.0f;
}
}   // namespace f4m_14124e110

// @f4 0x14124e410
namespace f4m_14124e410 {
struct GlobalState_14124e410
{
    uint8_t unk00[0x8a];
    uint8_t flag8a;
};

extern GlobalState_14124e410* DAT_1459da218;

struct CameraTarget_14124e410
{
    virtual void Release(int flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual bool GetFreeRotationMode() const = 0;

    uint8_t data08[8];
    long refCount;
    uint8_t data14[0xc];
    uint32_t kind;
    uint8_t data24[0x108];
    bool animatorMode;
};

class Actor;
template<int IndexBits,int AgeBits> class BSUntypedPointerHandle { unsigned int value; };
template<class T,class H> class BSPointerHandle { H handle; };
typedef BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ActorHandle;

class CameraStateRef {
public:
    CameraTarget_14124e410* ptr;
    CameraStateRef(CameraTarget_14124e410* p) : ptr(p) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
    CameraStateRef(const CameraStateRef& r) : ptr(r.ptr) { if (r.ptr) _InterlockedIncrement(&r.ptr->refCount); }
    CameraTarget_14124e410* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
    ~CameraStateRef() { if (ptr && !_InterlockedDecrement(&ptr->refCount)) ptr->Release(1); }
};

class PlayerCamera
{
public:
    bool AllowCharacterRotation() const;
    CameraStateRef GetThirdPersonState() const;
    uint8_t data00[0x28];
    CameraStateRef target;   // 0x28
    uint8_t data30[0x34];
    ActorHandle hCameraTarget;
    uint8_t tempReturnStates[0x78];
    CameraTarget_14124e410* CameraStatesA[13];
    bool QCameraEquals(int i) const { return target.ptr && target.ptr == CameraStatesA[i]; }
    bool IsThirdPerson() const { return target.ptr ? target.ptr->kind >= 8 : false; }
};

struct ActorRefBase_14124e410
{
    virtual void unk00() {}
    virtual void Release() {}
    void DecRef() { if (!(_InterlockedDecrement(&refCount) & 0x3ff)) Release(); }
    long refCount;
};

class Actor
{
public:
    uint8_t data00[0x20];
    ActorRefBase_14124e410 refBase;
    bool UseScreenSpaceMovement() const;
};

template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->refBase.DecRef(); }
};
class HandleManager;
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const ActorHandle&, NiPointer<T>&);
};

inline CameraStateRef PlayerCamera::GetThirdPersonState() const {
    return target;
}

// src: PC_PDB_2019 0x14124e410
bool PlayerCamera::AllowCharacterRotation() const
{
    NiPointer<Actor> spactor;
    const bool blocked = (target.ptr && QCameraEquals(3)) ||
        (IsThirdPerson() && (DAT_1459da218->flag8a ||
          (GetThirdPersonState() && (GetThirdPersonState()->animatorMode ||
            (GetThirdPersonState()->GetFreeRotationMode() &&
             BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hCameraTarget, spactor) &&
             !spactor.ptr->UseScreenSpaceMovement())))));
    return !blocked;
}
}   // namespace f4m_14124e410

// @f4 0x14124ea20
namespace f4m_14124ea20 {
class RefCounted {
public:
    virtual void V00();
    virtual void DeleteThis();
    void DecRef() {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t refCount;
};

class Queryable {
public:
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual bool Query(int what, uint8_t* out);
};

struct TrackedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    RefCounted ref;
    void* unk30;
    void* unk38;
    void* unk40;
    Queryable query;
};

bool FUN_140023870(uint32_t* handle, TrackedObject** out);

struct ObjectRef {
    ObjectRef(TrackedObject* p) : ptr(p) {}
    ~ObjectRef() { if (ptr) ptr->ref.DecRef(); }
    TrackedObject* ptr;
};

class HandleOwner {
public:
    bool FUN_14124ea20();
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
    uint32_t unk60;
    uint32_t handle;
};

bool HandleOwner::FUN_14124ea20()
{
    TrackedObject* obj = 0;
    uint8_t flag = 0;
    bool found = FUN_140023870(&handle, &obj);
    ObjectRef held(obj);
    bool result;
    if (found && held.ptr->query.Query(0x10, &flag) && flag)
        result = true;
    else
        result = false;
    return result;
}
}   // namespace f4m_14124ea20
