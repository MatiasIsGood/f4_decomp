// src/f4staging/f4blk_140e70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140e743e0
#pragma push_macro("VSLOT")
namespace f4m_140e743e0 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44)
};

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

    struct UpdateRagdollConstraints
    {
        UpdateRagdollConstraints() : bUpdated(false) {}
        bool bUpdated;
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class bhkNPCollisionObject;

// stand-in for the closure of the lambda in AIProcess::ClearKnockState
struct ClearKnockStateVisitor_140e743e0
{
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apObject) const;
};

// BSVisit::TraverseScenegraphNPCollision<lambda> (the lambda's mangled name cannot be reproduced)
BSVisit::BSVisitControl FUN_140e8b240(NiAVObject* apObject, const ClearKnockStateVisitor_140e743e0& arFunctor);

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

class TESObjectREFR;

class ExtraDataList
{
public:
    void SetRagDollData(TESObjectREFR* apRef);
};

struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint8_t ucFlags;   // 20
};

// stand-in for NiTFlags<unsigned int, Actor>
template <class T, class OWNER>
class NiTFlags
{
public:
    bool GetBit31() const { return (m_uFlags >> 31) & 1; }

    T m_uFlags;
};

enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED = 0,
    WEAPON_STATE_WANT_TO_DRAW = 1,
    WEAPON_STATE_DRAWING = 2,
    WEAPON_STATE_DRAWN = 3,
    WEAPON_STATE_WANT_TO_SHEATHE = 4,
    WEAPON_STATE_SHEATHING = 5
};

enum KNOCK_STATE_ENUM
{
    KNOCK_STATE_NORMAL = 0,
    KNOCK_STATE_QUEUED = 7
};

class ActorState
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33)
    virtual bool SetWeaponState(WEAPON_STATE aeState);   // +0x110

    KNOCK_STATE_ENUM GetKnockState() const { return static_cast<KNOCK_STATE_ENUM>((uiFlags1 >> 21) & 0xf); }
    void SetKnockState(KNOCK_STATE_ENUM aeState)
    {
        uiFlags1 &= ~0x1e00000;
        uiFlags1 |= (aeState & 0xf) << 21;
    }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>((uiFlags2 >> 1) & 7); }

    uint32_t uiFlags1;   // 08
    uint32_t uiFlags2;   // 0C
};

class TESObjectREFRBase
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13)
    virtual void AddChange(uint32_t auiChangeFlags);   // +0x70
    VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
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
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160)
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // +0x508
    VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191)
    virtual bool QKnockStateBlocked(bool abCheck);   // +0x600 (stand-in name)

    uint8_t pad008[0x48 - 0x8];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder
{
public:
    uint8_t pad050[0xb8 - 0x50];
    TESObjectCELL* pParentCell;          // B8
    uint8_t pad0c0[0xf0 - 0xc0];
    LOADED_REF_DATA* pLoadedData;        // F0
    bool IsLoadedFlag0() const { if (pLoadedData) return (pLoadedData->ucFlags & 1) != 0; return false; }
    uint8_t pad0f8[0x100 - 0xf8];
    ExtraDataList* pExtraList;           // 100
    uint8_t pad108[0x110 - 0x108];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t pad08[0x18 - 0x8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    NiAVObject* GetRoot3D() const;
    unsigned char GetMobilityCrippled() const;
    void UpdateWeaponState();

    uint8_t pad138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags;   // 2D0
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* DAT_1459d6fd0;   // PlayerCharacter singleton

class PlayerCamera
{
public:
    void StopBleedoutMode(bool abInstant);
};

extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera::pinstanceS

class BSFaceGenAnimationData
{
public:
    void SetDead(bool abDead, bool abImmediate);

    uint8_t pad000[0x2db];
    bool bDead;   // 2DB (stand-in name)
};

class MiddleHighProcessData;

class AIProcess
{
public:
    void ClearKnockState(Actor& arActor, bool aQueryMobilityForKnockState);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);

    void* pMiddleLow;                    // 00
    MiddleHighProcessData* pMiddleHigh;  // 08
};

// Uses __assume in BSTSmartPointerIntrusiveRefCount::Release (no null test before the delete, as in the game).
// src: PC_PDB_2019 0x140e743e0
void AIProcess::ClearKnockState(Actor& arActor, bool aQueryMobilityForKnockState)
{
    if (!pMiddleHigh || !arActor.GetKnockState() || arActor.m_uFlags.GetBit31())
        return;
    if (arActor.QKnockStateBlocked(true))
    {
        arActor.SetKnockState(KNOCK_STATE_NORMAL);
        return;
    }
    if (arActor.IsLoadedFlag0())
    {
        NiAVObject* pRoot = arActor.GetRoot3D();
        RagdollSystemUtils::RemoveRagdollFromWorldFunctor remRagdollFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(remRagdollFunc);
        }
        if (remRagdollFunc.bRemoved)
        {
            bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
            bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
            FUN_140e8b240(pRoot, ClearKnockStateVisitor_140e743e0());
        }
        else
        {
            RagdollSystemUtils::UpdateRagdollConstraints updateRagdollConstraintsFunc;
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(updateRagdollConstraintsFunc);
        }
    }
    BSTSmartPointer<BipedAnim> spBiped(arActor.GetBiped(false));
    if (spBiped)
        spBiped->ClearDroppedWeapons();
    arActor.pExtraList->SetRagDollData(0);
    arActor.AddChange(4);
    BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(arActor);
    if (pFaceData && pFaceData->bDead)
        pFaceData->SetDead(false, false);
    KNOCK_STATE_ENUM eKnockState;
    if (aQueryMobilityForKnockState && &arActor != DAT_1459d6fd0 && arActor.GetMobilityCrippled() == 2)
        eKnockState = KNOCK_STATE_QUEUED;
    else
        eKnockState = KNOCK_STATE_NORMAL;
    arActor.SetKnockState(eKnockState);
    if (&arActor == DAT_1459d6fd0)
        DAT_1458ceb28->StopBleedoutMode(true);
    if (arActor.GetWeaponState() == WEAPON_STATE_DRAWING)
        arActor.SetWeaponState(WEAPON_STATE_WANT_TO_DRAW);
    else if (arActor.GetWeaponState() == WEAPON_STATE_SHEATHING)
        arActor.SetWeaponState(WEAPON_STATE_WANT_TO_SHEATHE);
    arActor.UpdateWeaponState();
}
}   // namespace f4m_140e743e0
#pragma pop_macro("VSLOT")

// @f4 0x140e74780
namespace f4m_140e74780 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class BGSBodyPartData {
public:
  char formAndModel[0x50];
  BGSPreloadable preloadable;
};

class TESRace {
public:
  char raceData[0xb8];
  BGSPreloadable preloadable;
};

class TESObjectREFR {
public:
  bool GetEditorDead() const;
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x418];
  TESRace *pRace;
  BGSBodyPartData *GetBodyPartData() const;
};

class MiddleHighProcessData {
public:
  char data[0x3f0];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spBodyPartPreload;
};

class AIProcess {
public:
  void *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  void QueueBodyPartData(const Actor &arActor, IO_TASK_PRIORITY aePriority);
};

// src: PC_PDB_2019 0x140e74780
void AIProcess::QueueBodyPartData(const Actor &arActor, IO_TASK_PRIORITY aePriority) {
  if (pMiddleHigh) {
    BGSBodyPartData *pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
      pMiddleHigh->spBodyPartPreload = new QueuedFile(aePriority, 0, true);
      BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> autoq(
          aePriority, pMiddleHigh->spBodyPartPreload.ptr);
      pBodyPartData->preloadable.QueueModelsImpl(autoq, aePriority, pMiddleHigh->spBodyPartPreload.ptr, 0);
      if (arActor.pRace)
        arActor.pRace->preloadable.QueueModelsImpl(autoq, aePriority, pMiddleHigh->spBodyPartPreload.ptr, 0);
    }
  } else {
    arActor.GetEditorDead();
  }
}
}   // namespace f4m_140e74780

// @f4 0x140e749c0
namespace f4m_140e749c0 {
class Actor;
class BGSKeyword;
class BSAnimationGraphManager;
class ExtraDataList;
class NiAVObject;
class RefrInteraction;
class SpellItem;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TBO_InstanceData;
class bhkWorld;

namespace RagdollSystemUtils {
struct ResetRagdollFunctor {
    bool preserveVelocity;
};
struct SetPhysicsWorldFunctor {
    bhkWorld* world;
    bool addToWorld;
};
}

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    enum FormType { kSpell = 0x19, kActor = 0x41 };
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BGSKeyword : public TESForm {};
class TESBoundObject : public TESForm {};
class SpellItem : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}
    explicit NiPointer(T* object) : pointer(object)
    {
        if (pointer)
            pointer->IncRefCount();
    }
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSIntrusiveRefCounted {
public:
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }

private:
    mutable volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        RefCount::Release(pointer);
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>&);
    template <class Functor> void ForEachAnimationGraph(Functor&);
};

class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj();
};

class RefrInteraction : public SyncQueueObj {
public:
    bool GetActor(NiPointer<Actor>&) const;
    bool GetTargetAsActor(NiPointer<Actor>&) const;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class HandleManager;
template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

extern "C" const ObjectRefHandle DAT_1438cce04;
extern "C" bool FUN_14000ac90(const ObjectRefHandle*, NiPointer<TESObjectREFR>&);

class ObjectRefHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    explicit ObjectRefHandleSmartPointer(const ObjectRefHandle& handle)
    {
        FUN_14000ac90(&handle, *this);
    }
};

class TESFurniture : public TESBoundObject {
public:
    bool UsesAllMarkers() const { return (furnitureFlags & 0x01000000) != 0; }
    void HandleMultiActorFurniture(TESObjectREFR&, TESObjectREFR&, bool) const;

private:
    char furnitureData[0x17c - sizeof(TESBoundObject)];
    uint32_t furnitureFlags;

public:
    TESForm* interactionSpell;
};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class BSFixedString;

class IAnimationGraphManagerHolder {
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& manager) const
    {
        return DoGetAnimationGraphManager(manager);
    }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void UpdateAnimationGraph(float);
    virtual bool DoGetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>&) const;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class ExtraDataList {
public:
    float GetCached3DScale();
    float GetCachedRefScale();
    void SetCachedScale(float, float);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner {
public:
    virtual NiAVObject* Get3D() const;
    ObjectRefHandle GetHandle();
    bool IsFurniture() const;
    bool AllMarkerUsersInteracting();
    bool HasExtraDataA9();
    bool GetInteraction(BSTSmartPointer<RefrInteraction>&) const;
    bool SetMarkerUsed(unsigned, Actor&, bool, bool);

    template <class T> T* As()
    {
        return GetFormType() == T::FORM_TYPE ? static_cast<T*>(this) : 0;
    }

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESBoundObject* GetObjectReference() const { return objectReference; }
    ExtraDataList* GetExtraList() const { return spExtraList; }
    void SetRawScale(uint16_t scale) { refScale = scale; }

private:
    char referenceEvents[0x58];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    TESBoundObject* objectReference;
    char referenceData[0x18];
    ExtraDataList* spExtraList;
    uint16_t refScale;
    char remainingReferenceData[6];
};

enum SIT_SLEEP_STATE {
    kNormal,
    kWantToSit,
    kWaitingForSitAnimation,
    kSitting,
    kWantToStand,
    kWantToSleep,
    kWaitingForSleepAnimation,
    kSleeping,
    kWantToWake
};

class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    char targetData[0x10];
};

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->getSitSleepState(this); }
    bool SetSitSleepState(SIT_SLEEP_STATE state) { return dispatch->setSitSleepState(this, state); }

private:
    struct VTable {
        const void* earlierMethods[35];
        bool (*setSitSleepState)(ActorState*, SIT_SLEEP_STATE);
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const VTable* dispatch;
    unsigned stateFlags[2];
};

class TESRace {
public:
    bool UsesBipedCollisionWithoutController() const { return ((raceFlags >> 18) & 1) != 0; }

private:
    char raceData[0x1a0];
    unsigned raceFlags;
};

enum COL_LAYER { kLayerBiped = 8, kLayerCharController = 30, kLayerBipedNoCC = 33 };
enum BIPED_PART { kNoBipedPart = 32 };

class CFilter {
public:
    unsigned GetLayer() const { return filterInfo & 0x7f; }
    unsigned GetGroup() const { return filterInfo >> 16; }
    void EnableCharacterCollision() { filterInfo &= ~(1u << 15); }
    unsigned GetFilterInfo() const { return filterInfo; }

private:
    unsigned filterInfo;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject {
    char controllerData[0x328];

public:
    float fFallStartHeight;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    enum { FORM_TYPE = kActor };
    bool IsMount() const { return ((uiFlags >> 1) & 1) != 0; }
    void UseGraphTransform() { uiFlags |= 0x100; }
    void HideShield(bool);
    void ApplySpell(SpellItem*, Actor*, TESBoundObject*);
    void StartFurnitureScaleAnim(float);
    bool ShouldBeRagdolled() const;
    CFilter GetCollisionFilter() const;
    TESRace* GetRace() const { return pRace; }

private:
    char actorData[0x418 - 0x138];
    TESRace* pRace;
    char raceAndActorFlags[0x43c - 0x420];
    unsigned uiFlags;
};

extern "C" void FUN_140d87810(Actor* actor, bool isMounting);

class PlayerCharacter : public Actor {
public:
    bool AllowsFurnitureEvents() const { return (furnitureEventFlags & 2) != 0; }

private:
    char playerData[0xdfe - 0x440];
    uint8_t furnitureEventFlags;
};

extern "C" Actor* DAT_1459d6fd0;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" bool DAT_143851ef5;

namespace TESFurnitureEvent {
enum FurnitureEventType { kEnter, kExit };
}

namespace TESObjectREFR_Events {
void SendFurniture(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&,
                   TESFurnitureEvent::FurnitureEventType);
void SendExitFurniture(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&);
void SendActivate(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&);
}

namespace ActorSounds {
void UpdateAwakeSound(Actor&);
}

class BGSDefaultObjectManager;
template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    const BGSKeyword* GetFurnitureScaleKeyword() const
    {
        return static_cast<const BGSKeyword*>(QInstance().objects[0x8a8 / sizeof(TESForm*)]);
    }

private:
    TESForm* objects[0x8a8 / sizeof(TESForm*) + 1];
};

class TaskQueueInterface {
public:
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject*, unsigned);
    void QueueHavokRemove(NiAVObject* __restrict);
    void QueueHavokCollisionLayerGroupChange(NiAVObject* __restrict, COL_LAYER, unsigned);
    void QueueHavokAdd(NiAVObject* __restrict, bhkWorld*, unsigned, BIPED_PART);
};
extern "C" TaskQueueInterface* DAT_145ac64f0;

class RagdollFurnitureModifier {
public:
    void SetRagdollInFurnitureForScene(NiAVObject&, bool);
};
extern "C" RagdollFurnitureModifier* DAT_1459d6df8;

extern "C" float DAT_143795170;
extern "C" float DAT_143795188;

struct MiddleLowProcessData;
struct MiddleHighProcessData {
    char beforeFurnitureHandles[0x3a4];
    ObjectRefHandle reservedFurniture;
    ObjectRefHandle occupiedFurniture;
    char beforeCharacterController[0x3e0 - 0x3ac];
    bhkCharacterController* characterController;
    char beforeFurnitureTimers[0x440 - 0x3e8];
    float furnitureTimer;
    char beforeSleepTimer[0x450 - 0x444];
    float sleepTimer;
    char beforeFurnitureMarkers[0x478 - 0x454];
    unsigned reservedFurnitureMarker;
    unsigned occupiedFurnitureMarker;
};

class AIProcess {
public:
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
    void SetupAnimationForSitSleep(Actor&, TESObjectREFR*);
    void SetupCharacterControllerForSitSleep(Actor&, TESObjectREFR*, unsigned);
    void ClearFurniture(Actor&, SIT_SLEEP_STATE);
    void ClearOccupiedFurniture(Actor&, SIT_SLEEP_STATE);

private:
    ObjectRefHandle GetFurnitureHandle() const
    {
        return pMiddleHigh ? pMiddleHigh->reservedFurniture : DAT_1438cce04;
    }
    ObjectRefHandle GetOccupiedFurnitureHandle() const
    {
        return pMiddleHigh ? pMiddleHigh->occupiedFurniture : DAT_1438cce04;
    }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e749c0
void AIProcess::SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state)
{
    if (!pMiddleHigh || !actor)
        return;

    const SIT_SLEEP_STATE oldState = actor->GetSitSleepState();
    const bool wasOccupied = oldState == kSitting || oldState == kSleeping;
    const bool nowOccupied = state == kSitting || state == kSleeping;
    if ((state == kWantToSit || state == kWantToSleep || (oldState == kNormal && nowOccupied)) && pMiddleHigh) {
        pMiddleHigh->occupiedFurniture = pMiddleHigh->reservedFurniture;
        pMiddleHigh->occupiedFurnitureMarker = pMiddleHigh->reservedFurnitureMarker;
    }

    NiPointer<TESObjectREFR> furniture;
    BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(pMiddleHigh->occupiedFurniture, furniture);
    const unsigned marker = pMiddleHigh->occupiedFurnitureMarker;
    const bool isMount = (furniture.get() && furniture->As<Actor>()) ? furniture->As<Actor>()->IsMount() : false;
    TESFurniture* furnitureBase = furniture.get() && furniture->IsFurniture()
        ? static_cast<TESFurniture*>(furniture->GetObjectReference()) : 0;
    const bool wasFull = furnitureBase && furnitureBase->UsesAllMarkers() && furniture->AllMarkerUsersInteracting();
    NiAVObject* actor3D = actor->TESObjectREFR::Get3D();
    if (actor3D && actor != DAT_1459d6fd0 && nowOccupied && !wasOccupied && furniture.get() && !isMount)
        furniture->SetMarkerUsed(marker, *actor, true, true);

    if (state != oldState) {
        switch (state) {
        case kWantToSit:
        case kWantToSleep:
            pMiddleHigh->furnitureTimer = DAT_143795170;
            break;
        case kWaitingForSitAnimation:
        case kWantToStand:
        case kWaitingForSleepAnimation:
        case kWantToWake:
            pMiddleHigh->furnitureTimer = DAT_143795188;
            break;
        case kSleeping:
            if (pMiddleHigh)
                pMiddleHigh->sleepTimer = 5.0f;
            // Fall through to the effects common to sitting and sleeping.
        case kSitting:
            actor->HideShield(true);
            if (furniture.get() && !isMount) {
                ObjectRefHandleSmartPointer actorRef(actor->GetHandle());
                TESObjectREFR_Events::SendFurniture(actorRef, furniture, TESFurnitureEvent::kEnter);
            }
            if (furnitureBase && furnitureBase->interactionSpell && furnitureBase->interactionSpell->GetFormType() == TESForm::kSpell) {
                SpellItem* spell = static_cast<SpellItem*>(furnitureBase->interactionSpell);
                actor->ApplySpell(spell, actor, furnitureBase);
            }
            pMiddleHigh->furnitureTimer = 0.0f;
            break;
        case kNormal:
            if (furniture.get()) {
                ObjectRefHandleSmartPointer actorRef(actor->GetHandle());
                TESObjectREFR_Events::SendFurniture(actorRef, furniture, TESFurnitureEvent::kExit);
            }
            actor->HideShield(false);
            if (furniture.get()) {
                const BGSKeyword* scaleKeyword = BGSDefaultObjectManager::QInstance().GetFurnitureScaleKeyword();
                if (furniture->HasKeyword(scaleKeyword, 0)) {
                    actor->StartFurnitureScaleAnim(actor->GetExtraList()->GetCached3DScale());
                    const float percent = actor->GetExtraList()->GetCachedRefScale() * 100.0f;
                    const int whole = static_cast<int>(percent);
                    actor->SetRawScale(static_cast<uint16_t>(whole + (percent - static_cast<float>(whole) >= 0.5f)));
                    actor->GetExtraList()->SetCachedScale(0.0f, 0.0f);
                }
            }
            pMiddleHigh->furnitureTimer = 0.0f;
            break;
        default:
            break;
        }

        if (state == kWantToSit || state == kWantToSleep || (oldState == kNormal && nowOccupied))
            SetupAnimationForSitSleep(*actor, furniture.get());

        if (!isMount && state == kNormal) {
            BSTSmartPointer<BSAnimationGraphManager> furnitureManager;
            BSTSmartPointer<BSAnimationGraphManager> actorManager;
            if (furniture.get() && furniture->GetAnimationGraphManager(furnitureManager) && actor->GetAnimationGraphManager(actorManager))
                actorManager->RemoveDependentManager(furnitureManager);
        }

        BSTSmartPointer<RefrInteraction> interaction;
        if (actor->HasExtraDataA9() && (state == kNormal || state == kSitting) && actor->GetInteraction(interaction)) {
            NiPointer<Actor> interactingActor;
            NiPointer<Actor> targetActor;
            if (interaction->GetActor(interactingActor) && interaction->GetTargetAsActor(targetActor)) {
                FUN_140d87810(interactingActor.get(), false);
                FUN_140d87810(targetActor.get(), false);
            }
        }
        if (oldState == kSleeping)
            actor->UseGraphTransform();
    }

    bhkCharacterController* controller = pMiddleHigh->characterController;
    if (controller) {
        bhkWorld* world = actor->GetParentCell() ? actor->GetParentCell()->GetHavokWorld() : 0;
        if (state == kWantToSit || state == kWantToSleep) {
            SetupCharacterControllerForSitSleep(*actor, furniture.get(), marker);
        } else if (state == kNormal && oldState != state) {
            CFilter filter = controller->GetCollisionFilterInfo();
            if (filter.GetLayer() == kLayerCharController)
                filter.EnableCharacterCollision();
            DAT_145ac64f0->QueueHavokCollisionFilterChange(controller, filter.GetFilterInfo());
            if (actor3D)
                DAT_1459d6df8->SetRagdollInFurnitureForScene(*actor3D, false);
            if (!actor->ShouldBeRagdolled()) {
                controller->fFallStartHeight = 0.0f;
                const COL_LAYER layer = actor->GetRace() && actor->GetRace()->UsesBipedCollisionWithoutController()
                    ? kLayerBipedNoCC : kLayerBiped;
                if (!DAT_143851ef5 && layer != kLayerBipedNoCC)
                    DAT_145ac64f0->QueueHavokRemove(actor3D);
                DAT_145ac64f0->QueueHavokCollisionLayerGroupChange(actor3D, layer, actor->GetCollisionFilter().GetGroup());
                if (layer == kLayerBipedNoCC)
                    DAT_145ac64f0->QueueHavokAdd(actor3D, world, 0, kNoBipedPart);
                RagdollSystemUtils::ResetRagdollFunctor resetRagdoll = { false };
                BSTSmartPointer<BSAnimationGraphManager> animationManager;
                if (actor->GetAnimationGraphManager(animationManager))
                    animationManager->ForEachAnimationGraph(resetRagdoll);
            }
            RagdollSystemUtils::SetPhysicsWorldFunctor setPhysicsWorld = { world, false };
            BSTSmartPointer<BSAnimationGraphManager> animationManager;
            if (actor->GetAnimationGraphManager(animationManager))
                animationManager->ForEachAnimationGraph(setPhysicsWorld);
        }
    }

    actor->ActorState::SetSitSleepState(state);
    if (state == kNormal && oldState != kNormal) {
        if (GetOccupiedFurnitureHandle() == GetFurnitureHandle())
            ClearFurniture(*actor, kNormal);
        ClearOccupiedFurniture(*actor, kNormal);
    }
    ActorSounds::UpdateAwakeSound(*actor);

    const bool exitingFurniture = wasOccupied && !nowOccupied;
    if (furniture.get() && ((oldState == kNormal && state != kNormal) || exitingFurniture)) {
        if (actor != DAT_1459d6fd0 || DAT_145aa4388->AllowsFurnitureEvents()) {
            if (exitingFurniture)
                TESObjectREFR_Events::SendExitFurniture(furniture, NiPointer<TESObjectREFR>(actor));
            else
                TESObjectREFR_Events::SendActivate(furniture, NiPointer<TESObjectREFR>(actor));
        }
    }

    if (!((nowOccupied && !wasOccupied) || (!nowOccupied && wasOccupied)))
        return;
    const bool entering = nowOccupied && !wasOccupied;
    if (furnitureBase && furnitureBase->UsesAllMarkers() &&
        ((entering && furniture->AllMarkerUsersInteracting()) || (wasFull && !entering)))
        furnitureBase->HandleMultiActorFurniture(*furniture.get(), *actor, entering);
}
}   // namespace f4m_140e749c0
