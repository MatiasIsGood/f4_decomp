// src/f4staging/f4blk_140d70000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140d76000
namespace f4m_140d76000 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8d539;

// Helper names invented here: ScopedMemoryContext, WorldLock, CollisionFilter, CameraManager,
// DeadHavokParams, LiveHavokParams, EmptyInteractionLambda, HandleEntry, HavokToWorld.
struct ScopedMemoryContext {
    unsigned int uiPrevious;
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};

class hknpBSWorld {
  public:
    unsigned char pad0[0x10];
    unsigned char m_worldData;
};
extern void FUN_141d6d890(const hknpBSWorld *self);
extern void FUN_141d6d8f0(const hknpBSWorld *self);
extern void FUN_141d6d8b0(const hknpBSWorld *self);

class bhkWorld {
  public:
    unsigned char pad0[0x60];
    hknpBSWorld *spWorldNP;
};

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *pWorld;
    Mode eMode;
    explicit WorldLock(bhkWorld *apOwner) : eMode(Write) {
        if (!DAT_146a8d539) {
            pWorld = apOwner ? apOwner->spWorldNP : 0;
            if (pWorld)
                FUN_141d6d890(pWorld);
        } else {
            pWorld = 0;
            eMode = None;
        }
    }
    ~WorldLock() {
        if (pWorld) {
            if (eMode == Read)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

class __declspec(align(16)) hkVector4f {
  public:
    __m128 m_quad;
    __forceinline void set(float a, float b, float c, float d) { m_quad = _mm_setr_ps(a, b, c, d); }
};

class __declspec(align(16)) hkTransformf {
  public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_translation;
};

class CFilter {
  public:
    union {
        unsigned int uiFilter;
        struct {
            unsigned short usFlags;
            unsigned short usSystemGroup;
        };
    };
    CFilter() : uiFilter(0) {}
    explicit CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
};

class NiExtraData : public NiRefObject {
  public:
    BSFixedString m_kName;
};

class NiIntegerExtraData : public NiExtraData {
  public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData {
  public:
    static BSXFlags *Find(class NiObjectNET *apObject);
};

class NiObjectNET : public NiRefObject {
  public:
    bool RemoveExtraData(const BSFixedString &kKey);
    bool AddExtraData(NiExtraData *pkExtra);
    NiExtraData *GetExtraData(const BSFixedString &kKey) const;
};

class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};

class BGSLoadGameSubBuffer {
  public:
    void *pBuffer;
};
class RagDollData;
class BGSObjectInstanceExtra;

struct DismemberedLimb {
    unsigned char pad0[0x24];
    unsigned char cLimb;
    unsigned char pad1[0xb];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

class ExtraDismemberedLimbs : public BSExtraData {
  public:
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb *> DismemberedLimbs;
};

class ExtraDataList {
  public:
    const BGSLoadGameSubBuffer &GetSavedHavokData() const;
    RagDollData *GetRagDollData();
};

class TESForm {
  public:
    virtual ~TESForm();
    unsigned char pad0[0xc];
    unsigned int iFormID;
    unsigned char padFormEnd[0x8];
};

class TESObjectCELL : public TESForm {
  public:
    unsigned char pad1[0x24];
    unsigned char cCellState;
    bhkWorld *GetHavokWorld();
    float GetExteriorWaterHeight();
};

class TESDataHandler {
  public:
    bool IsFormIDCreated(unsigned int aiFormID);
};

struct CollisionFilter {
    unsigned char pad0[0x1c];
    unsigned int uiNextGroup;
    unsigned int GetNextSystemGroup() {
        uiNextGroup = (uiNextGroup + 1) & 0xffff;
        if (uiNextGroup == 0)
            uiNextGroup = 10;
        return uiNextGroup;
    }
};

struct CameraManager {
    unsigned char pad0[0xa0];
    class Actor *pTarget;
};

struct LOADED_REF_DATA {
    unsigned char pad0[0x20];
    union {
        unsigned short iFlags;
        unsigned char cFlags;
    };
    bool QActive() const { return cFlags & 1; }
};

class BSHandleRefObject {
  public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectRefHandle {
    unsigned int iBits;
};

class BSAnimationGraphManager;
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(T *apPtr) {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long *>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
    BSTSmartPointer &operator=(T *apRhs) {
        T *pOld = pPtr;
        if (apRhs != pOld) {
            if (apRhs)
                _InterlockedIncrement(reinterpret_cast<long *>(&apRhs->uiRefCount));
            pPtr = apRhs;
            Release(pOld);
        }
        return *this;
    }
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
};

class BSAnimationGraphManager {
  public:
    virtual ~BSAnimationGraphManager();
    unsigned int uiRefCount;
};

class IAnimationGraphManagerHolder {
  public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &aspOut) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    unsigned char padRef1[0x18];
    IAnimationGraphManagerHolder animGraph; // 0x48
    unsigned char padRef2[0x68];
    TESObjectCELL *pParentCell;             // 0xb8
    unsigned char padRef3[0x20];
    TESForm *pObjectReference;              // 0xe0
    unsigned char padRef4[0x8];
    LOADED_REF_DATA *pLoadedData;           // 0xf0
    void *pInventoryList;                   // 0xf8
    ExtraDataList *spExtraList;             // 0x100
    unsigned char padRef5[0x8];             // 0x108..0x110

    bool GetEditorDead() const;
    virtual NiAVObject *Get3D() const;
    void InitModHavok(NiAVObject *apRoot);
    static void InitModHavok(bhkWorld *apWorld, NiAVObject *apRoot, const BGSObjectInstanceExtra *apExtra, bool abFormal);
    void UpdateReference3DStencilRef();
    bool Is3DActive() const {
        if (pLoadedData)
            return pLoadedData->QActive();
        return false;
    }


};

struct BIPOBJECT {
    unsigned char pad0[0x10];
    BGSObjectInstanceExtra *pModExtra; // 0x10
    unsigned char pad1[0x18];
    NiAVObject *spPartClone;           // 0x30
    unsigned char pad2[0x20];
};

class BipedAnim : public BSIntrusiveRefCounted {
  public:
    ~BipedAnim();
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    void *pRoot;                       // 0x08
    BIPOBJECT object[44];              // 0x10
    unsigned char pad1[0xf28];
};

class hknpCharacterState {
  public:
    enum hknpCharacterStateType {
        HK_CHARACTER_INVALID = 11
    };
};

class hknpCharacterContext {
  public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterStateChangeEvent {
  public:
    hknpCharacterState::hknpCharacterStateType eOldState;
    hknpCharacterState::hknpCharacterStateType eNewState;
};

class bhkNPCollisionObject : public NiRefObject {
  public:
    NiAVObject *m_pSceneObject; // 0x10
    CFilter GetCollisionFilterInfo() const;
    bool GetTransform(hkTransformf &arTransf) const;
    bool SetTransform(const hkTransformf &arTransf);
    bool SetAngularVelocity(const hkVector4f &arAngVel);

    void AddToWorld(bhkWorld *apWorld) {
        struct Vt {
            void *pad[0x168 / 8];
            void (*fn)(bhkNPCollisionObject *, bhkWorld *);
        };
        (*reinterpret_cast<Vt **>(this))->fn(this, apWorld);
    }
    void SetCollisionFilterInfo(CFilter aFilter) {
        struct Vt {
            void *pad[0x180 / 8];
            void (*fn)(bhkNPCollisionObject *, CFilter);
        };
        (*reinterpret_cast<Vt **>(this))->fn(this, aFilter);
    }
};

class bhkCharacterController : public bhkNPCollisionObject {
  public:
    unsigned char pad0[0x18];               // 0x18..0x30
    unsigned char moveFinishSource[0xb0];   // 0x30..0xe0
    unsigned char stateChangeSource[0x1c0]; // 0xe0..0x2a0
    hknpCharacterContext Context;           // 0x2a0
    unsigned char pad1[0x5f];               // 0x2a1..0x300
    unsigned int iFlags;                    // 0x300
    hknpCharacterState::hknpCharacterStateType eWantState; // 0x304
    unsigned char pad2[0x18];               // 0x308..0x320
    float fWaterHeight;                     // 0x320
    unsigned char pad3[0xbc];               // 0x324..0x3e0
    void *pUserData;                        // 0x3e0
    unsigned char pad4[0x68];               // 0x3e8..0x450

    static void RemoveCharConWorldObjFrom3D(NiAVObject &ar3d);
    void SetTrueState(hknpCharacterState::hknpCharacterStateType aeType);
    void SetImmobile(bool abImmobile);
    void SetLinearVelocity(const NiPoint3 &arLinVel);
    void SetNiObject(NiAVObject *apObject);
    void SetCollisionGroup(unsigned int aiGroup);
};

class __declspec(align(16)) bhkCharacterControllerCinfo {
  public:
    virtual ~bhkCharacterControllerCinfo();
    NiAVObject *pObject;               // 0x08
    CFilter iColFilter;                // 0x10
    bhkWorld *pWorld;                  // 0x18
    unsigned char pad0[0x80];          // 0x20..0xa0
};

class __declspec(align(16)) bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo {
  public:
    bhkCharRigidBodyControllerCinfo();
    virtual ~bhkCharRigidBodyControllerCinfo();
    unsigned char rbPad[0xa0];         // 0xa0..0x140
};

class __declspec(align(16)) bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
  public:
    bhkCharProxyControllerCinfo();
    virtual ~bhkCharProxyControllerCinfo();
    unsigned char proxyPad[0xb0];      // 0xa0..0x150
};

class bhkCharRigidBodyController : public bhkCharacterController {
  public:
    static void *operator new(size_t n);
    bhkCharRigidBodyController(const bhkCharRigidBodyControllerCinfo &arInfo);
    unsigned char rbBodyPad[0x8a0 - sizeof(bhkCharacterController)];
};

class hknpCharacterProxyListener {
  public:
    virtual ~hknpCharacterProxyListener();
    void *pad;
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
  public:
    static void *operator new(size_t n);
    bhkCharProxyController(bhkCharProxyControllerCinfo &arInfo);
    unsigned char proxyBodyPad[0x8c0 - sizeof(bhkCharacterController) - 0x10];
};

class bhkRagdollPenetrationUtil {
  public:
    virtual ~bhkRagdollPenetrationUtil();
    static void *operator new(size_t n);
    bhkRagdollPenetrationUtil();
    unsigned int uiRefCount;           // 0x08
    unsigned char pad0[0x40];          // 0x10..0x50
    bool Initialize(NiAVObject *apRoot, int aiGroup);
};

class TESRace {
  public:
    unsigned char pad0[0x1a0];
    unsigned int iFlags;               // 0x1a0
    bool HasFlag(unsigned int bit) const { return (iFlags >> bit) & 1; }
};

class AIProcess {
  public:
    unsigned char pad0[0xdf];
    unsigned char ucProcessLevel;      // 0xdf

    bhkCharacterController *GetCharController();
    void SetCharController(NiPointer<bhkCharacterController> apControl);
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil> &arOut) const;
    void SetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil> &arIn);
    bhkNPCollisionObject *GetPoseBound() const;
    void SetupCharacterControllerForSitSleep(class Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID);
    void RefreshClothExtraDataCache(const class Actor &arActor);
};

namespace TESHavokUtilities {
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR &arRefr, bool aEnable);
}

namespace PowerArmor {
bool QActorInPowerArmor(const class Actor &arActor);
}

namespace RagdollSystemUtils {
struct HasRagdollFunctor {
    bool bSuccess;
    HasRagdollFunctor() : bSuccess(false) {}
};
struct SetRagdollGraphSyncFunctor {
    bool bSuccess;
    const bool bGraphSync;
    explicit SetRagdollGraphSyncFunctor(bool abSync) : bSuccess(false), bGraphSync(abSync) {}
};
struct AddRagdollToWorldFunctor {
    bool bSuccess;
    AddRagdollToWorldFunctor() : bSuccess(false) {}
};
} // namespace RagdollSystemUtils

class NiCamera;
class NiUpdateData {
  public:
    float fTime;
    NiCamera *pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

// Q14: constructor initializes closure fields directly, eliminating 5 assignment temps so fWater stays in Pool #1.
struct DeadHavokParams {
    bhkWorld *pWorld;
    unsigned int uiGroup;
    bool bFlag;
    hkVector4f *pInitialVel;
    NiUpdateData *pNiUpdateData;
    DeadHavokParams(bhkWorld *w, unsigned int g, bool f, hkVector4f *v, NiUpdateData *u)
        : pWorld(w), uiGroup(g), bFlag(f), pInitialVel(v), pNiUpdateData(u) {}
};

struct LiveHavokParams {
    int *pMotionPropId;
    int *pDefaultLayer;
    unsigned int *pDefaultActorGroup;
    bool *pRagdollWithNoInitialPose;
    NiUpdateData *pNiUpdateData;
    hkVector4f *pInitialVel;
    void *pWorldBase;
};

struct EmptyInteractionLambda {};

extern BSFixedString DAT_145fff0f8;
extern BSFixedString DAT_1458e2a00;
extern TESDataHandler *DAT_1458cf080;
extern float DAT_145ac66f4;
extern CollisionFilter *DAT_1458e0ad8;
extern Actor *DAT_1459d6fd0;
extern bool DAT_1438532f0;
extern CameraManager *DAT_1458e2a30;
extern bool DAT_143792688;
extern unsigned int DAT_145aa4258;
extern NiPoint3 DAT_145c08da0;
extern hkVector4f DAT_143828470;
extern hkVector4f DAT_143828620;
extern hkVector4f DAT_143828630;
extern hkVector4f DAT_143828640;

extern void FUN_140dde180(NiAVObject *apRoot, const DeadHavokParams &arParams);
extern void FUN_140dde340(NiAVObject *apRoot, LiveHavokParams *apParams);
extern hknpCharacterState::hknpCharacterStateType FUN_140dc5e80(const Actor &arActor);
extern void FUN_140dcb200(const Actor &arActor, bhkCharacterControllerCinfo &arInfo, bool abAllowCustomShapes);
extern void FUN_140df5190(void *self, void *pSink);
extern void FUN_140df5330(void *self, void *pSink);
extern void FUN_140df1710(void *self, void *pSink);
extern void FUN_140df18c0(void *self, void *pSink);
extern void FUN_140dee980(void *self, const bhkCharacterStateChangeEvent &arEvent);
extern void FUN_1401c3240(BipedAnim *&apBiped, int aeBipedObject, NiAVObject *ap3d);
extern ObjectRefHandle *FUN_140e753a0(const AIProcess *self, ObjectRefHandle *apRet);
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<unsigned int>(spOut->m_uiRefCount) >> 11) != iIndex) {
            spOut = 0;
        }
    } else {
        spOut = 0;
    }
    return static_cast<TESObjectREFR *>(spOut) != 0;
}
extern unsigned int FUN_140e75330(const AIProcess *self);
extern void FUN_140dd8fb0(const TESObjectREFR *self, EmptyInteractionLambda lam);
extern ExtraDismemberedLimbs *FUN_1400971c0(ExtraDataList *self);
extern NiNode *FUN_140e78500(const AIProcess *self, int aeIndex);
extern bool FUN_140dc95b0(const bhkWorld *apWorld, NiNode &arParent, int aeLimb);
extern bool FUN_14081d450(IAnimationGraphManagerHolder *self, bool abRemapBones);
extern void FUN_1401e4420(BSAnimationGraphManager *self, RagdollSystemUtils::HasRagdollFunctor &arFunctor);
extern void FUN_140dd5440(BSAnimationGraphManager *self, RagdollSystemUtils::SetRagdollGraphSyncFunctor &arFunctor);
extern void FUN_140d64280(BSAnimationGraphManager *self, RagdollSystemUtils::AddRagdollToWorldFunctor &arFunctor);

class Actor : public TESObjectREFR {
  public:
    struct RagdollInstantData {
        TESObjectREFR *pTarget;
        bool bChangeMotionOnAttachments;
        bool bSetUnlockedBoneConstraintsEnabled;
        bool bWarnOnFailure;
        RagdollInstantData()
            : pTarget(0), bChangeMotionOnAttachments(false), bSetUnlockedBoneConstraintsEnabled(false),
              bWarnOnFailure(true) {}
    };

    unsigned char padAct0[0x24];       // 0x110..0x134
    unsigned int uiActorStateFlags;    // 0x134
    unsigned char padAct1[0x18];       // 0x138..0x150
    unsigned char moveFinishSink[0x10]; // 0x150
    unsigned char stateChangeSink[0x10]; // 0x160
    unsigned char padAct2[0x160];      // 0x170..0x2d0
    unsigned int m_uFlags;             // 0x2d0
    bool QMovable() const { return (m_uFlags >> 1) & 1; }
    unsigned char padAct3[0x2c];       // 0x2d4..0x300
    AIProcess *pCurrentProcess;        // 0x300
    unsigned char padAct4[0x70];       // 0x308..0x378
    unsigned int eCriticalStage;       // 0x378
    unsigned char padAct5[0x9c];       // 0x37c..0x418
    TESRace *pRace;                    // 0x418
    void *pPerks;                      // 0x420
    BipedAnim *spBiped;                // 0x428
    unsigned char padAct6[0xc];        // 0x430..0x43c
    unsigned int uiFlags;              // 0x43c

    virtual void InitHavok();

    NiAVObject *GetRoot3D() const;
    bool ShouldSwimAtSurface() const;
    bool ShouldBeRagdolled() const;
    void RagdollInstant(const RagdollInstantData &arData);

    bool IsDead(bool abNotEssential) const {
        struct Vt {
            void *pad[0x600 / 8];
            bool (*fn)(const Actor *, bool);
        };
        return (*reinterpret_cast<Vt *const *>(this))->fn(this, abNotEssential);
    }
    NiAVObject *Get3DVirtual() const {
        struct Vt {
            void *pad[0x460 / 8];
            NiAVObject *(*fn)(const Actor *);
        };
        return (*reinterpret_cast<Vt *const *>(this))->fn(this);
    }
    void Update3DPosition(bool abWarp) {
        struct Vt {
            void *pad[0x558 / 8];
            void (*fn)(Actor *, bool);
        };
        (*reinterpret_cast<Vt **>(this))->fn(this, abWarp);
    }
};

// Q14: __forceinline Havok-to-world scale helper (same pattern as Actor::ProcessInWater 0x140d9c410).
static __forceinline float HavokToWorld(float v) { return DAT_145ac66f4 * v; }

// Our helper name: runs a functor over the holder's animation graphs.
template <class Holder>
static __forceinline void ForEachAnimationGraph(Holder &arHolder, RagdollSystemUtils::HasRagdollFunctor &arFunctor) {
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (arHolder.GetAnimationGraphManagerImpl(spManager))
        FUN_1401e4420(spManager, arFunctor);
}
template <class Holder>
static __forceinline void ForEachAnimationGraph(Holder &arHolder, RagdollSystemUtils::SetRagdollGraphSyncFunctor &arFunctor) {
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (arHolder.GetAnimationGraphManagerImpl(spManager))
        FUN_140dd5440(spManager, arFunctor);
}
template <class Holder>
static __forceinline void ForEachAnimationGraph(Holder &arHolder, RagdollSystemUtils::AddRagdollToWorldFunctor &arFunctor) {
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (arHolder.GetAnimationGraphManagerImpl(spManager))
        FUN_140d64280(spManager, arFunctor);
}

// Our helper name: starts the live-actor Havok setup with its closure.
static __forceinline void InitLiveHavok(NiAVObject *apRoot, int *apMotionPropId, int *apLayer, unsigned int *apGroup, bool *apNoPose, NiUpdateData *apUpdate, hkVector4f *apVel, void *apWorldBase) {
    LiveHavokParams params;
    params.pMotionPropId = apMotionPropId;
    params.pDefaultLayer = apLayer;
    params.pDefaultActorGroup = apGroup;
    params.pRagdollWithNoInitialPose = apNoPose;
    params.pNiUpdateData = apUpdate;
    params.pInitialVel = apVel;
    params.pWorldBase = apWorldBase;
    FUN_140dde340(apRoot, &params);
}

// Our helper name: the reference for the furniture the process is using.
static __forceinline NiPointer<TESObjectREFR> GetCurrentFurniture(const AIProcess *apProcess) {
    ObjectRefHandle hFurniture;
    ObjectRefHandle *pHandle = FUN_140e753a0(apProcess, &hFurniture);
    NiPointer<TESObjectREFR> spRef;
    FUN_14000ac90(*pHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x140d76000
void Actor::InitHavok() {
    ScopedMemoryContext kMemContext(0x38);
    if (!pCurrentProcess || (pCurrentProcess->ucProcessLevel > 1 && !GetEditorDead()))
        return;

    TESObjectCELL *pCell = pParentCell;
    if (!pCell)
        return;
    if ((unsigned char)(pCell->cCellState - 7) > 1)
        return;
    if (Is3DActive())
        return;

    bhkWorld *pw = pCell->GetHavokWorld();
    NiAVObject *pRoot3D = GetRoot3D();
    NiAVObject *p3D = TESObjectREFR::Get3D();
    if (p3D != pRoot3D && p3D && pRoot3D) {
        BSXFlags *pFlags3D = BSXFlags::Find(p3D);
        BSXFlags *pFlagsRoot = BSXFlags::Find(pRoot3D);
        if (pFlags3D && pFlags3D != pFlagsRoot) {
            if (pFlagsRoot)
                pRoot3D->RemoveExtraData(DAT_145fff0f8);
            pRoot3D->AddExtraData(pFlags3D);
        }
    }

    if (GetEditorDead() && pw) {
        WorldLock kLock(pw);
        if (p3D)
            bhkCharacterController::RemoveCharConWorldObjFrom3D(*p3D);
        bool bFlag = pObjectReference && DAT_1458cf080->IsFormIDCreated(pObjectReference->iFormID);
        hkVector4f initialVel;
        initialVel.set(0.0f, 0.0f, HavokToWorld(-1.0f), 0.0f);
        bFlag = bFlag && spExtraList->GetSavedHavokData().pBuffer == 0 && spExtraList->GetRagDollData() == 0;
        NiUpdateData updateData;
        unsigned int uiGroup = DAT_1458e0ad8->GetNextSystemGroup();
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(*this, true);
        FUN_140dde180(pRoot3D, DeadHavokParams(pw, uiGroup, bFlag, &initialVel, &updateData));
        InitModHavok(pRoot3D);
        if (pLoadedData)
            pLoadedData->iFlags |= 1;
        return;
    }

    switch (eCriticalStage) {
    case 2:
    case 4:
        return;
    default:
        break;
    }

    bhkCharacterController *pCharCtrl = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    hknpCharacterState::hknpCharacterStateType eOldState = FUN_140dc5e80(*this);
    if (pCharCtrl) {
        FUN_140df5190(pCharCtrl->moveFinishSource, moveFinishSink);
        FUN_140df5330(pCharCtrl->stateChangeSource, stateChangeSink);
        eOldState = pCharCtrl->Context.getState();
    }

    TESRace *pRaceLocal = pRace;
    int edefaultLayer = (pRaceLocal && pRaceLocal->HasFlag(18)) ? 0x21 : 8;

    if (!pCharCtrl) {
        if (this != DAT_1459d6fd0 && DAT_1438532f0 && (!pRaceLocal || !pRaceLocal->HasFlag(24)) &&
            this != DAT_1458e2a30->pTarget) {
            bhkCharRigidBodyControllerCinfo info;
            info.pWorld = pw;
            FUN_140dcb200(*this, info, DAT_143792688);
            pCharCtrl = new bhkCharRigidBodyController(info);
        } else {
            bhkCharProxyControllerCinfo info;
            FUN_140dcb200(*this, info, DAT_143792688);
            pCharCtrl = new bhkCharProxyController(info);
        }

        if (pRaceLocal && pObjectReference) {
            if (pRaceLocal->HasFlag(10))
                pCharCtrl->iFlags |= 0x10004000;
            else
                pCharCtrl->iFlags &= ~0x10004000;
        }

        pCurrentProcess->SetCharController(NiPointer<bhkCharacterController>(pCharCtrl));
        float fWater = pCell->GetExteriorWaterHeight();
        pCharCtrl->pUserData = this;
        pCharCtrl->fWaterHeight = HavokToWorld(fWater);
        if (DAT_145aa4258)
            pCharCtrl->iFlags |= 0x100000;
        else
            pCharCtrl->iFlags &= ~0x100000;
        if (!PowerArmor::QActorInPowerArmor(*this))
            pCharCtrl->iFlags |= 0x200000;

        hknpCharacterState::hknpCharacterStateType eWant = FUN_140dc5e80(*this);
        pCharCtrl->eWantState = eWant;
        pCharCtrl->SetTrueState(eWant);

        if (!QMovable()) {
            WorldLock kLock(pw);
            pCharCtrl->SetImmobile(true);
            pCharCtrl->SetLinearVelocity(DAT_145c08da0);
            pCharCtrl->SetAngularVelocity(DAT_143828470);
        }

        if (ShouldSwimAtSurface())
            pCharCtrl->iFlags |= 0x80000000;
    }

    if (TESObjectREFR::Get3D())
        bhkCharacterController::RemoveCharConWorldObjFrom3D(*TESObjectREFR::Get3D());

    // Q14: raw pointer with explicit addref/scoped single-load release instead of a 1-member smart pointer
    // so spbiped stays in the pointer coloring list and coalesces into rbx (same pattern as 0x140c57280/0x14042fde0).
    BipedAnim *spbiped = spBiped;
    if (spbiped)
        _InterlockedIncrement(reinterpret_cast<long *>(&spbiped->uiRefCount));
    {
    BipedAnim *pBiped = spbiped;
    if (pBiped) {
        for (unsigned int i = 0; i < 44; i++) {
            if (pBiped->object[i].pModExtra)
                TESObjectREFR::InitModHavok(pw, pBiped->object[i].spPartClone, pBiped->object[i].pModExtra, false);
            FUN_1401c3240(spbiped, i, pBiped->object[i].spPartClone);
        }
    }

    InitModHavok(pRoot3D);

    BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
    if (!pCurrentProcess || !pCurrentProcess->GetRagdollPenetrationUtil(spragdollPenUtil)) {
        spragdollPenUtil = new bhkRagdollPenetrationUtil();
        pCurrentProcess->SetRagdollPenetrationUtil(spragdollPenUtil);
    }

    bhkNPCollisionObject *pPoseBound = pCurrentProcess->GetPoseBound();
    if (pPoseBound && pw) {
        pPoseBound->AddToWorld(pw);
        WorldLock kLock(pw);
        pPoseBound->SetCollisionFilterInfo(
            CFilter(((unsigned int)pCharCtrl->GetCollisionFilterInfo().usSystemGroup << 16) | 8));
        hkTransformf poseBoundTransf;
        pPoseBound->GetTransform(poseBoundTransf);
        poseBoundTransf.m_col0.m_quad = DAT_143828620.m_quad;
        poseBoundTransf.m_col1.m_quad = DAT_143828630.m_quad;
        poseBoundTransf.m_col2.m_quad = DAT_143828640.m_quad;
        pPoseBound->SetTransform(poseBoundTransf);
    }

    NiAVObject *pOldNiObj = pCharCtrl->m_pSceneObject;
    bool bShouldRagdoll = ShouldBeRagdolled();
    BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollDetection;
    if (bShouldRagdoll && pCurrentProcess && pCurrentProcess->GetRagdollPenetrationUtil(spragdollDetection)) {
        edefaultLayer = !IsDead(true) ? 8 : 0x20;
        bhkCharacterController *pCC2 = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
        int iGroup = (pCC2 ? pCC2->GetCollisionFilterInfo() : CFilter(0)).usSystemGroup;
        bhkRagdollPenetrationUtil *pPen = spragdollDetection;
        pPen->Initialize(Get3DVirtual(), iGroup);
    }

    bool bIsDead = IsDead(true);
    if (pOldNiObj != pRoot3D)
        pCharCtrl->SetNiObject(pRoot3D);

    Update3DPosition(false);

    if ((uiActorStateFlags & 0xc0000) != 0) {
        AIProcess *pProc = pCurrentProcess;
        if (pProc) {
            NiPointer<TESObjectREFR> spcurrfur(GetCurrentFurniture(pProc));
            unsigned int uiMarker = FUN_140e75330(pProc);
            pProc->SetupCharacterControllerForSitSleep(*this, spcurrfur, uiMarker);
        }
    }

    FUN_140dd8fb0(this, EmptyInteractionLambda());

    if (pw) {
        WorldLock kLock(pw);
        int motionPropId = bShouldRagdoll ? 1 : 2;
        bhkCharacterController *pCC2 = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
        unsigned int defaultActorGroup = (pCC2 ? pCC2->GetCollisionFilterInfo() : CFilter(0)).usSystemGroup;
        pCharCtrl->SetCollisionGroup(defaultActorGroup);
        hkVector4f initialVel;
        initialVel.set(0.0f, 0.0f, HavokToWorld(-1.0f), 0.0f);
        bool ragdollWithNoInitialPose =
            bShouldRagdoll && spExtraList->GetSavedHavokData().pBuffer == 0 && spExtraList->GetRagDollData() == 0;
        NiUpdateData updateData;
        InitLiveHavok(pRoot3D, &motionPropId, &edefaultLayer, &defaultActorGroup, &ragdollWithNoInitialPose,
                      &updateData, &initialVel, &pw->spWorldNP->m_worldData);
    }

    ExtraDismemberedLimbs *pDism = FUN_1400971c0(spExtraList);
    if (pDism && pCurrentProcess) {
        // Q14: C++11 [&] loop-lambda idiom (as in 0x140eadcd0) captures pw by reference so post-lock reloads match.
        auto removeLimb = [&](DismemberedLimb *pLimb) {
            NiNode *pNode = FUN_140e78500(pCurrentProcess, pLimb->cLimb);
            if (pNode) {
                NiIntegerExtraData *pExtra = reinterpret_cast<NiIntegerExtraData *>(pNode->GetExtraData(DAT_1458e2a00));
                if (!pExtra || pExtra->m_iValue != pLimb->cLimb)
                    FUN_140dc95b0(pw, *pNode, pLimb->cLimb);
            }
        };
        unsigned int uiCount = pDism->DismemberedLimbs.size;
        for (unsigned int i = 0; i < uiCount; i++) {
            removeLimb(pDism->DismemberedLimbs[i]);
        }
    }

    FUN_14081d450(&animGraph, false);
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
    ForEachAnimationGraph(animGraph, hasRagdollFunct);

    RagdollInstantData data;
    if (!hasRagdollFunct.bSuccess) {
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(*this, bIsDead);
        if (!bShouldRagdoll) {
            uiFlags |= 0x100;
        } else {
            uiFlags &= ~0x100;
        }
    } else {
        RagdollSystemUtils::SetRagdollGraphSyncFunctor syncFunc(bShouldRagdoll);
        ForEachAnimationGraph(animGraph, syncFunc);
        if (bShouldRagdoll) {
            data.bSetUnlockedBoneConstraintsEnabled = bIsDead;
            data.bChangeMotionOnAttachments = true;
            RagdollSystemUtils::AddRagdollToWorldFunctor attemptAddRagdoll;
            ForEachAnimationGraph(animGraph, attemptAddRagdoll);
        }
    }
    if (bShouldRagdoll)
        RagdollInstant(data);

    if (!Is3DActive())
        UpdateReference3DStencilRef();
    if (pLoadedData)
        pLoadedData->iFlags |= 1;

    FUN_140df1710(pCharCtrl->moveFinishSource, moveFinishSink);
    FUN_140df18c0(pCharCtrl->stateChangeSource, stateChangeSink);
    hknpCharacterState::hknpCharacterStateType eNewState = pCharCtrl->Context.getState();
    if (eOldState != hknpCharacterState::HK_CHARACTER_INVALID && eOldState != eNewState) {
        bhkCharacterStateChangeEvent stateChange;
        stateChange.eOldState = eOldState;
        stateChange.eNewState = eNewState;
        FUN_140dee980(pCharCtrl->stateChangeSource, stateChange);
    }

    pCurrentProcess->RefreshClothExtraDataCache(*this);
    }
    BipedAnim *pRelBiped = spbiped;
    if (pRelBiped && _InterlockedDecrement(reinterpret_cast<long *>(&pRelBiped->uiRefCount)) == 0)
        delete pRelBiped;
}
}   // namespace f4m_140d76000
