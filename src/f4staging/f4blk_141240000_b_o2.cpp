// src/f4staging/f4blk_141240000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14124b030
namespace f4m_14124b030 {
struct Object;

struct Member68_Object
{
	char data[0x98];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x34];
	unsigned int u64;
	Member68_Object k68;
	unsigned __int64 u100;
	char pad108[0x8];
	unsigned __int64 u110;
};

extern unsigned int DAT_145aa4390;
void FUN_14124ee90(void*, unsigned __int64);
void FUN_14124fd50(void*, void*);
void FUN_14082e930(Object*, unsigned __int64);

void FUN_14124b030(Object* apThis)
{
	if (apThis->u64 == DAT_145aa4390)
	{
	unsigned __int64 v0 = apThis->u28;
	if (!v0 || v0 != apThis->u100)
	{
	unsigned __int64 v1 = apThis->u100;
	if (v0)
	{
	if (v0 == apThis->u110)
	{
	FUN_14124ee90(&apThis->k68, v1);
	return;
	}
	}
	FUN_14124fd50(&apThis->k68, &apThis->u28);
	FUN_14082e930(apThis, v1);
	}
	}
}
}   // namespace f4m_14124b030

// @f4 0x14124b0b0
namespace f4m_14124b0b0 {
char* FUN_14124e930();
uint32_t FUN_14082e930(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14124b0b0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x100));
        if (value1 == value2) {
            char* result3 = FUN_14124e930();
            FUN_14082e930(arg0, result3);
        }
        return;
    }
}
}   // namespace f4m_14124b0b0

// @f4 0x14124b0f0
namespace f4m_14124b0f0 {
class TESCameraState;

// bscore/bstsmallarray.h: BSTSmallArray<T, 13> at PlayerCamera+0x68 (0x78 bytes).
struct CameraStateArray13
{
    uint32_t uiCapacity;          // 0x00: high bit = buffer is inline
    uint32_t unk04;               // 0x04
    TESCameraState* pBuffer[13];  // 0x08
    uint32_t uiSize;              // 0x70

    TESCameraState** QBuffer() const
    {
        return (uiCapacity & 0x80000000u) ? (TESCameraState**)&pBuffer[0]
                                          : *(TESCameraState***)&pBuffer[0];
    }
    uint32_t QSize() const { return uiSize; }
};

class PlayerCamera
{
public:
    char pad00[0x28];
    TESCameraState* pCurrentState;      // 0x28
    char pad30[0x68 - 0x30];
    CameraStateArray13 TempReturnStatesA;   // 0x68
    char padE0[0x128 - 0xE0];
    TESCameraState* pFurnitureState;    // 0x128

    bool IsInFurnitureMode() const;
};

// src: PC_PDB_2019 0x14124b0f0
bool PlayerCamera::IsInFurnitureMode() const
{
    TESCameraState* pState = pFurnitureState;
    bool bResult = (pCurrentState == pState);
    if (!bResult)
    {
        int32_t iFound = -1;
        uint32_t uiCount = TempReturnStatesA.QSize();
        for (uint32_t i = 0; i < uiCount; i++)
        {
            if (iFound != -1)
                break;
            TESCameraState** ppStates = TempReturnStatesA.QBuffer();
            if (ppStates[i] == pState)
                iFound = i;
        }
        if (iFound != -1)
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_14124b0f0

// @f4 0x14124b5e0
namespace f4m_14124b5e0 {
struct NiQuaternion {
    float w;   // 0x0
    float x;   // 0x4
    float y;   // 0x8
    float z;   // 0xc
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void GetRotation(NiQuaternion& arRotation) const;   // slot 12 (+0x60)

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

class TweenMenuCameraState : public TESCameraState {
public:
    NiQuaternion kRotation;   // 0x28
};

class ThirdPersonState : public TESCameraState {
public:
    uint64_t uiUnk28[32];   // 0x28
    unsigned char ucUnk128[3];   // 0x128
    bool bPreserveRotation;   // 0x12b
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

struct CameraStateStack {
    unsigned int uiAllocSize;   // 0x0
    unsigned int uiPad04;       // 0x4
    BSTSmartPointer<TESCameraState> aBuffer[13];   // 0x8
    unsigned int uiSize;        // 0x70
    unsigned int uiPad74;       // 0x74
};

class PlayerCamera;
// BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> >::Add<TESCameraState*>
unsigned int FUN_14124ee90(CameraStateStack* apArray, TESCameraState* apState);
// BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> >::Add
unsigned int FUN_14124fd50(CameraStateStack* apArray, const BSTSmartPointer<TESCameraState>& arState);

class PlayerCamera : public TESCamera {
public:
    void StartTweenMenuMode();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    bool QCameraEquals(unsigned int auiState) const { return spCurrentState ? spCurrentState == CameraStatesA[auiState] : false; }

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    unsigned int hCameraTarget;   // 0x64
    CameraStateStack TempReturnStatesA;   // 0x68
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148[11];   // 0x148
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
};

extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera singleton

// src: PC_PDB_2019 0x14124b5e0
void PlayerCamera::StartTweenMenuMode()
{
    if (!(spCurrentState && spCurrentState == CameraStatesA[6])) {
        DAT_1458ceb28->bAllowAutoVanityMode = false;
        if (IsInThirdPerson())
            static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->bPreserveRotation = true;
        NiQuaternion kRotation;
        spCurrentState->GetRotation(kRotation);
        TESCameraState* pTweenState = CameraStatesA[6];
        if (spCurrentState && spCurrentState == pTweenState)
            FUN_14124ee90(&TempReturnStatesA, pTweenState);
        else {
            FUN_14124fd50(&TempReturnStatesA, spCurrentState);
            SetCameraState(pTweenState);
        }
        static_cast<TweenMenuCameraState*>(pTweenState)->kRotation = kRotation;
    }
}
}   // namespace f4m_14124b5e0

// @f4 0x14124b6f0
namespace f4m_14124b6f0 {
class NiNode;
class TESCamera;
class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <class T>
class NiPointer {
    T* object;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

private:
    char beforeCamera[0x18 - sizeof(void*)];
    TESCamera* camera;
    unsigned int stateID;
};

class TweenMenuCameraState : public TESCameraState {
public:
    bool BlocksMenuExit() const { return blockMenuExit; }

private:
    char tweenData[0x54 - 0x28];
    bool blockMenuExit;
};

class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiPointer<NiNode> cameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> currentState;
    bool enabled;
};

class PlayerCamera : public TESCamera {
public:
    void StopTweenMenuMode();

private:
    TESCameraState* PopState();
    void SetAllowAutoVanityMode(bool allowed);

    enum { kTweenMenu = 6, kStateCount = 13 };
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;

    char beforeStates[0xe0 - sizeof(TESCamera)];
    StatePtr states[kStateCount];
    char beforeVanityMode[0x1a4 - 0xe0 - sizeof(StatePtr) * kStateCount];
    bool allowAutoVanityMode;
};

extern "C" PlayerCamera* DAT_1458ceb28;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

inline void PlayerCamera::SetAllowAutoVanityMode(bool allowed)
{
    allowAutoVanityMode = allowed && !bDisableAutoVanityMode_G.uValue.b;
}

// src: PC_PDB_2019 0x14124b6f0
void PlayerCamera::StopTweenMenuMode()
{
    TweenMenuCameraState* tweenMenu = static_cast<TweenMenuCameraState*>(states[kTweenMenu].get());
    TESCameraState* state = currentState.get();
    if (state && state == tweenMenu && !tweenMenu->BlocksMenuExit()) {
        SetCameraState(PopState());
        DAT_1458ceb28->SetAllowAutoVanityMode(true);
    }
}
}   // namespace f4m_14124b6f0

// @f4 0x14124b750
namespace f4m_14124b750 {
class NiNode;
class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return object; }
private:
    T* object;
};

template <class T> class NiPointer { T* object; };
class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiPointer<NiNode> cameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> currentState;
    bool enabled;
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();
private:
    unsigned int inputEventFilter;
};

struct IdleInputEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Operation> struct BSTSingletonSDM { Operation operation; };

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTEventSink<IdleInputEvent>,
    public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>,
    public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer> {
public:
    void StopTweenMenuModeForced();

private:
    TESCameraState* PopState();
    void SetAllowAutoVanityMode(bool allowed);
    bool& AllowAutoVanityMode()
    {
        return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x1a4);
    }

    enum CameraStateID { kTweenMenu = 6, kStateCount = 13 };
    unsigned int stateStackMemoryContext;
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;
    BSTArray<StatePtr, BSTSmallArrayHeapAllocator<104> > stateStack;
    StatePtr states[kStateCount];
};
extern "C" PlayerCamera* DAT_1458ceb28;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

inline void PlayerCamera::SetAllowAutoVanityMode(bool allowed)
{
    AllowAutoVanityMode() = allowed && !bDisableAutoVanityMode_G.uValue.b;
}

// src: PC_PDB_2019 0x14124b750
void PlayerCamera::StopTweenMenuModeForced()
{
    TESCameraState* state = currentState.get();
    if (state && state == states[kTweenMenu].get()) {
        SetCameraState(PopState());
        DAT_1458ceb28->SetAllowAutoVanityMode(true);
    }
}
}   // namespace f4m_14124b750

// @f4 0x14124b7a0
namespace f4m_14124b7a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
    uint8_t pad30[0x34];
    int m64;
    uint8_t pad68[0xc8];
    void* m130;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x28];
    int m28;
};

extern int DAT_1438cce04;
int FUN_1400229c0(void*, Object3*);
void FUN_141247b80(void*, void*);
void FUN_141247b90(void*);
void FUN_14124e860(Object*, int);

void FUN_14124b7a0(Object* apArg1, Object2* apArg2)
{
    int tmp;
    void* mount;
    if ((apArg1->m28 == 0 || (void*)apArg1->m28 != (void*)apArg1->m130) && apArg2->m0 != 0)
    {
        int value2;
        if ((apArg2->m0->m28 & 0x3ff) == 0)
        {
            value2 = DAT_1438cce04;
        }
        else
        {
            FUN_1400229c0(&tmp, apArg2->m0);
            value2 = tmp;
        }
        (&apArg1->m64)[0] = value2;
        mount = apArg1->m130;
        if (apArg2->m0 != 0 && (apArg2->m0->m28 & 0x3ff) == 0)
        {
            tmp = DAT_1438cce04;
        }
        else
        {
            FUN_1400229c0(&tmp, apArg2->m0);
        }
        FUN_141247b80(mount, &tmp);
        FUN_141247b90(mount);
        FUN_14124e860(apArg1, 0xa);
    }
}
}   // namespace f4m_14124b7a0

// @f4 0x14124bad0
namespace f4m_14124bad0 {
struct Object;

struct Member68_Object
{
	char data[0xa8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x38];
	Member68_Object k68;
	unsigned __int64 u110;
	char pad118[0x20];
	unsigned __int64 u138;
};

void FUN_14124ee90(void*, unsigned __int64);
void FUN_14124fd50(void*, void*);
void FUN_14082e930(Object*, unsigned __int64);

void FUN_14124bad0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u28;
	if (!v0 || v0 != apThis->u138)
	{
	unsigned __int64 v1 = apThis->u138;
	if (v0)
	{
	if (v0 == apThis->u110)
	{
	FUN_14124ee90(&apThis->k68, v1);
	return;
	}
	}
	FUN_14124fd50(&apThis->k68, &apThis->u28);
	FUN_14082e930(apThis, v1);
	}
}
}   // namespace f4m_14124bad0

// @f4 0x14124bb50
namespace f4m_14124bb50 {
// src: PC_PDB_2019 0x14124bb50
class TESCameraState
{
public:
    virtual ~TESCameraState();
    char pad08[8];
    volatile long uiRefCount;   // +0x10
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    bool operator==(const T* p) const { return pPtr == p; }
    T* pPtr;
};

class PlayerCameraTransitionState : public TESCameraState
{
public:
    // PlayerCameraTransitionState::SetTargets
    void FUN_1412504e0(const BSTSmartPointer<TESCameraState>& arFrom, const BSTSmartPointer<TESCameraState>& arTo, unsigned int auiTime, int aeInterp) throw();
};

extern unsigned int DAT_143804d28; // bleedout transition time setting

template <class T, unsigned int N> class CameraStack_14124bb50
{
public:
    __forceinline T* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (T*)cBuffer : (T*)pHeap; }
    __forceinline unsigned int Find(TESCameraState* apState)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i] == apState)
                uiIndex = i;
        }
        return uiIndex;
    }
    void FUN_1412500c0(unsigned int auiIndex, unsigned int auiCount); // BSTArray<...,BSTSmallArrayHeapAllocator<104> >::Remove
    unsigned int uiCapacityAndFlag;   // +0x00
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];              // +0x08
    };
    unsigned int uiSize;              // +0x70
    unsigned int pad74;
};

class PlayerCamera
{
public:
    void StopBleedoutMode(bool abWasKnockDown);
private:
    TESCameraState* PopState();
public:
    void FUN_14082e930(TESCameraState* apState) throw(); // TESCamera::SetState
    char pad00[0x28];
    BSTSmartPointer<TESCameraState> spCurrentState;                      // +0x28
    char pad30[0x38];
    CameraStack_14124bb50<BSTSmartPointer<TESCameraState>, 104> kCameraStates; // +0x68
    TESCameraState* pCameraStates[16];                                  // +0xe0
};

void PlayerCamera::StopBleedoutMode(bool abWasKnockDown)
{
    if (spCurrentState.pPtr && spCurrentState.pPtr == pCameraStates[11])
    {
        BSTSmartPointer<TESCameraState> spLastSaved(PopState());
        PlayerCameraTransitionState* pTransition = (PlayerCameraTransitionState*)pCameraStates[5];
        if (!abWasKnockDown)
            pTransition->FUN_1412504e0(spCurrentState, spLastSaved, DAT_143804d28, 0);
        else
            pTransition->FUN_1412504e0(spCurrentState, spLastSaved, 0, 0);
        FUN_14082e930(pTransition);
    }
    else
    {
        TESCameraState* pBleedoutState = pCameraStates[11];
        unsigned int uiIndex = kCameraStates.Find(pBleedoutState);
        if (uiIndex != 0xFFFFFFFF)
            kCameraStates.FUN_1412500c0(uiIndex, 1);
    }
}
}   // namespace f4m_14124bb50

// @f4 0x14124bfa0
namespace f4m_14124bfa0 {
// PlayerCamera::GetDialogueCameraPrimary  // src: PDB 1.10.155

struct TESObjectREFR;
struct TESCameraState;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRHandleObject {
    char pad[0x20];
    NiRefObject handleRefObject;
};

struct DialogueCameraState {
    char pad[0x198];
    NiPointerTESObjectREFR spDialoguePrimary;
};

struct BSTSmartPointerTESCameraState {
    TESCameraState* pPtr;
};

struct PlayerCamera {
    char pad[0xE0];
    BSTSmartPointerTESCameraState CameraStatesA[13];

    void FUN_14124bfa0(NiPointerTESObjectREFR* aspPrimary);
};

void PlayerCamera::FUN_14124bfa0(NiPointerTESObjectREFR* aspPrimary)
{
    TESCameraState* state = CameraStatesA[12].pPtr;
    if (state == nullptr)
        return;

    TESObjectREFR* previous = aspPrimary->m_pObject;
    TESObjectREFR* primary = ((DialogueCameraState*)state)->spDialoguePrimary.m_pObject;
    if (previous == primary)
        return;

    if (primary != nullptr)
        _InterlockedIncrement(&((TESObjectREFRHandleObject*)primary)->handleRefObject.m_uiRefCount);
    aspPrimary->m_pObject = primary;

    if (previous == nullptr)
        return;

    NiRefObject* refObject = &((TESObjectREFRHandleObject*)previous)->handleRefObject;
    if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
        refObject->DeleteThis();
}
}   // namespace f4m_14124bfa0

// @f4 0x14124bff0
namespace f4m_14124bff0 {
struct Inner_14124bff0 { char pad[0x21b]; uint8_t flag; };
struct Obj_14124bff0
{
    char pad[0x140];
    Inner_14124bff0* inner;
    bool FUN_14124bff0();
};
bool Obj_14124bff0::FUN_14124bff0()
{
    bool result = false;
    Inner_14124bff0* p = inner;
    if (p && p->flag)
        result = true;
    return result;
}
}   // namespace f4m_14124bff0
