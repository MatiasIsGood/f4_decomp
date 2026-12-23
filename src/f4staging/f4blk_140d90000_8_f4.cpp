// src/f4staging/f4blk_140d90000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140d982c0
namespace f4m_140d982c0 {
extern SettingT<GameSettingCollection> fMountedMaxLookingDown;
extern SettingT<GameSettingCollection> fSittingMaxLookingDown;
extern SettingT<GameSettingCollection> fHorseMaxUpwardPitch;
extern SettingT<INISettingCollection> fPlayerMaxLookDown;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;

extern const float DAT_142c4cd98;       // default max pitch, degrees
extern float DAT_1437925d8;             // degrees to radians
extern float DAT_145ac66e0;             // degrees to radians (runtime copy)
extern void* DAT_1458ceb28;

// The handle-counted base of a reference (at +0x20 of the reference).
class HandleRef_140d982c0
{
public:
    virtual ~HandleRef_140d982c0();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08
};

struct Reference_140d982c0
{
    char pad00[0x20];
    HandleRef_140d982c0 handleRef;      // 0x20
    char pad30[0x134 - 0x30];
    uint32_t furnitureFlags;            // 0x134
};

extern Reference_140d982c0* DAT_145aa4388;

// Smart pointer to a reference.
class RefPtr_140d982c0
{
public:
    RefPtr_140d982c0() : object(0) {}
    ~RefPtr_140d982c0()
    {
        if (object)
        {
            HandleRef_140d982c0* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    Reference_140d982c0* object;
};

struct Race_140d982c0
{
    char pad00[0x270];
    float maxPitch;                     // 0x270
};

class ActorState_140d982c0
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35();
    virtual uint32_t GetSitSleepState();   // 0x120
};

struct Camera_140d982c0;

class Actor_140d982c0;
extern Actor_140d982c0* DAT_1459d6fd0;     // the player

bool FUN_14124a7c0(void* manager);
void FUN_140e73a70(Camera_140d982c0* camera, float pitch);

class Actor_140d982c0
{
public:
    char pad00[0xc0];
    float pitch;                            // 0xc0
    char padc4[0x128 - 0xc4];
    ActorState_140d982c0 actorState;        // 0x128
    char pad130[0x300 - 0x130];
    Camera_140d982c0* camera;               // 0x300
    char pad308[0x418 - 0x308];
    Race_140d982c0* race;                   // 0x418

    float GetMaxPitch() { return race ? race->maxPitch : DAT_142c4cd98; }
    bool FUN_140e0f3d0(RefPtr_140d982c0* furniture);
    void FUN_14040be70(float pitch);
    void FUN_140d982c0(float pitch);
};

// Clamps the requested pitch to the actor's look limits and applies it.
void Actor_140d982c0::FUN_140d982c0(float newPitch)
{
    float maxDown = GetMaxPitch() * DAT_1437925d8;
    float maxUp = -(GetMaxPitch() * DAT_1437925d8);
    RefPtr_140d982c0 furniture;
    if (FUN_140e0f3d0(&furniture))
    {
        uint32_t type = (furniture.object->furnitureFlags >> 1) & 7;
        if (type - 3 <= 2)
            maxDown = fMountedMaxLookingDown.uValue.f * DAT_145ac66e0;
        maxUp = -(fHorseMaxUpwardPitch.uValue.f * DAT_145ac66e0);
    }
    else if (!FUN_14124a7c0(DAT_1458ceb28))
    {
        uint32_t state = actorState.GetSitSleepState();
        if (state >= 3 && state <= 4)
            maxDown = fSittingMaxLookingDown.uValue.f * DAT_145ac66e0;
    }
    if (newPitch > maxDown)
        newPitch = maxDown;
    else if (!(newPitch >= maxUp))
        newPitch = maxUp;
    if (this == DAT_1459d6fd0)
    {
        float playerDown = -(fPlayerMaxLookDown.uValue.f * DAT_1437925d8);
        float playerUp = -(fPlayerMaxLookUp.uValue.f * DAT_1437925d8);
        if (newPitch > playerDown)
            newPitch = playerDown;
        else if (!(newPitch >= playerUp))
            newPitch = playerUp;
    }
    FUN_14040be70(newPitch);
    if (this == DAT_1459d6fd0 || (furniture.object && furniture.object == DAT_145aa4388))
        FUN_140e73a70(camera, -pitch);
}
}   // namespace f4m_140d982c0

// @f4 0x140d989c0
#pragma push_macro("VSLOT")
namespace f4m_140d989c0 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44)
    virtual void SetAppCulled(bool abAppCulled);   // +0x168 (stand-in name)
};

enum COL_LAYER
{
    COL_LAYER_DEAD_BIP = 8
};

namespace bhkUtilFunctions
{
    void SetLayer(NiAVObject* apObject, COL_LAYER aeLayer);
}

class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class bhkCharacterController
{
public:
    void SetWorld(bhkWorld* apWorld);
};

class bhkNPCollisionObject
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45)
    virtual void AddToWorld(bhkWorld* apWorld);   // +0x170 (stand-in name)
};

class Actor;

class AIProcess
{
public:
    void FUN_140e78bf0(Actor* apActor);
    bhkCharacterController* GetCharController();
    bhkNPCollisionObject* GetPoseBound() const;
};

class BipedAnim
{
public:
    ~BipedAnim();
    void ClearDroppedWeapons();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint32_t uiRefCount;   // 00 (BSIntrusiveRefCounted)
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);

    uint32_t uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            __assume(apObject != 0);   // __assume (project rules allow it): the game deletes with no second null test
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager<T>::Acquire(arRhs.pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace RagdollSystemUtils
{
    struct RemoveRagdollFromWorldFunctor
    {
        RemoveRagdollFromWorldFunctor() : bRemoved(false) {}
        bool bRemoved;
    };

    struct RemoveAttachmentsFromWorldFunctor
    {
        RemoveAttachmentsFromWorldFunctor() : bRemoved(false) {}
        bool bRemoved;
    };
}

class IAnimationGraphManagerHolder
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;   // +0x20

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

enum ACTOR_CRITICAL_STAGE
{
    CS_NONE = 0,
    CS_GOO_START = 1,
    CS_GOO_END = 2,
    CS_DISINTEGRATE_START = 3,
    CS_DISINTEGRATE_END = 4
};

class TESObjectREFRBase
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132)
    virtual void ResetDeathState();   // +0x428 (stand-in name)
    VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161)
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;   // +0x510

    uint8_t pad008[0x48 - 0x8];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder
{
public:
    virtual NiAVObject* Get3D() const;

    uint8_t pad050[0xb8 - 0x50];
    TESObjectCELL* pParentCell;   // B8
};

class Actor : public TESObjectREFR
{
public:
    void ClearDeathState();
protected:
    void UpdateSceneGraph(bool abForce);
public:
    uint8_t pad0c0[0x300 - 0xc0];
    AIProcess* pCurrentProcess;              // 300
    uint8_t pad308[0x378 - 0x308];
    ACTOR_CRITICAL_STAGE eCriticalStage;     // 378
};

// Uses __assume in BSTSmartPointerIntrusiveRefCount::Release (no null test before the delete, as in the game).
// src: PC_PDB_2019 0x140d989c0
void Actor::ClearDeathState()
{
    NiAVObject* p3D = TESObjectREFR::Get3D();
    if (!p3D)
        return;
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
    RagdollSystemUtils::RemoveRagdollFromWorldFunctor removeRagdollFunc;
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManager(spManager))
            spManager->ForEachAnimationGraph(removeRagdollFunc);
    }
    RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor removeAttachmentsFunc;
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManager(spManager))
            spManager->ForEachAnimationGraph(removeAttachmentsFunc);
    }
    if (removeRagdollFunc.bRemoved)
        bhkUtilFunctions::SetLayer(p3D, COL_LAYER_DEAD_BIP);
    if (pCurrentProcess)
        pCurrentProcess->FUN_140e78bf0(this);
    if (pCurrentProcess)
    {
        bhkCharacterController* pController = pCurrentProcess->GetCharController();
        if (pController && pWorld)
            pController->SetWorld(pWorld);
    }
    if (pCurrentProcess)
    {
        bhkNPCollisionObject* pPoseBound = pCurrentProcess->GetPoseBound();
        if (pPoseBound && pWorld)
            pPoseBound->AddToWorld(pWorld);
    }
    UpdateSceneGraph(true);
    BSTSmartPointer<BipedAnim> spBiped(GetCurrentBiped());
    if (spBiped)
        spBiped->ClearDroppedWeapons();
    if (eCriticalStage == CS_GOO_END)
    {
        ResetDeathState();
        p3D->SetAppCulled(false);
    }
    else if (eCriticalStage == CS_DISINTEGRATE_END)
    {
        ResetDeathState();
        p3D->SetAppCulled(false);
    }
}
}   // namespace f4m_140d989c0
#pragma pop_macro("VSLOT")

// @f4 0x140d98de0
namespace f4m_140d98de0 {
extern unsigned int DAT_1438cce04;
class TESObjectREFR;
class TESPackage;
class AIProcess;
class Actor;
extern Actor* DAT_145aa4388;
extern TESPackage* FUN_140e2a710(AIProcess* self);
extern bool FUN_14000ac90(void* aHandle, void* spSmartPointerOut);
extern float FUN_140dc2420(const Actor* self);
extern float FUN_14040f6f0(const TESObjectREFR* self, const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight);

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int bits;
    BSUntypedPointerHandle() : bits(DAT_1438cce04) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : protected Handle {
public:
    using Handle::bits;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    char form[0x20];
    BSHandleRefObject handleRef;
};

class NiPointer {
public:
    TESObjectREFR* ptr;
    explicit NiPointer(TESObjectREFR* p) : ptr(p) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRefCount(); }
};

class AIProcess {
public:
    BSPointerHandle<TESObjectREFR> GetCurrentHeadTrackTarget() const;
    char processData[0x30];
    BSPointerHandle<TESObjectREFR> target;
};

class Actor : public TESObjectREFR {
public:
    char actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
    BSPointerHandle<TESObjectREFR> GetHeadingTarget();
};


// src: PC_PDB_2019 0x140d98de0
BSPointerHandle<TESObjectREFR> Actor::GetHeadingTarget()
{
    BSPointerHandle<TESObjectREFR> result;
    if (pCurrentProcess) {
        result = pCurrentProcess->GetCurrentHeadTrackTarget();
        if (result.bits)
            return result;
        if (pCurrentProcess && FUN_140e2a710(pCurrentProcess) && this != DAT_145aa4388) {
            BSPointerHandle<TESObjectREFR> target;
            if (pCurrentProcess)
                target = pCurrentProcess->target;
            TESObjectREFR* resolved = 0;
            FUN_14000ac90(&target, &resolved);
            NiPointer sptar(resolved);
            if (sptar.ptr) {
                float limit = FUN_140dc2420(this);
                float distance = FUN_14040f6f0(sptar.ptr, this, false, false, true);
                result.bits = DAT_1438cce04;
                if (!(distance > limit * limit) && pCurrentProcess)
                    result = pCurrentProcess->target;
            }
        }
    }
    return result;
}
}   // namespace f4m_140d98de0
