// src/f4staging/f4blk_140880000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x1408864f0
namespace f4m_1408864f0 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion();
    void LoadDataEndian(void* apDst, uint32_t auiSize, uint32_t auiElemSize);
    bool LoadFormID(uint32_t& aruiFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatBehaviorTreeNode;

class CombatBehaviorContextBase {};

template <class DerivedT, class BaseT>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboardMemberArray {
public:
    uint64_t aBase[3];
    uint32_t uiDataSize;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray_140886900 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_140886900* GetSingletonArray_140886900();
class CombatBehaviorContextMovementRequest : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatSharedObject> spObj;
    __forceinline CombatBehaviorContextMovementRequest() : spObj() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        spObj.Set(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
    }
};

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CheckBuffer(uint32_t auiNewSize);
};

class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1408864f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_140886900()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextMovementRequest();
    reinterpret_cast<CombatBehaviorContextMovementRequest*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_1408864f0

// @f4 0x140886650
namespace f4m_140886650 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest : public CombatSharedObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown140886650FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown140886650FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown140886650FrameTuple* heap;
        Unknown140886650FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown140886650FrameArray StackFrameArray;
    uint32_t uiStackPosition;

    void Abort();
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// The behavior context action base of a movement request.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>)
class Unknown140886650ContextAction {
};

// A behavior that keeps a combat movement request.  src: PC_PDB_2019 CombatBehaviorMovementRequest
class CombatBehaviorMovementRequest : public Unknown140886650ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spRequest = static_cast<CombatMovementRequest*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        if (!spRequest) {
            DAT_146a8c8f0->Abort();
        }
    }

    NiPointer<CombatMovementRequest> spRequest;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x140886650
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorMovementRequest>();
    apThread->GetCurrentObject<CombatBehaviorMovementRequest>()->LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140886650

// @f4 0x140886f80
namespace f4m_140886f80 {
class NiAVObject;
class BGSEquipSlot;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
};
class BSHandleRefObject : public NiRefObject {
public:
  void release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *) const;
};
class Actor : public TESObjectREFR {};

class CombatController {
public:
  char behaviorState[0x68];
  unsigned hAttacker;
  char actorState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float DAT_145ac7a08;
extern const float DAT_14371e680, DAT_14371e4d0, DAT_14371e4e8;
class TESAmmo;
class BGSProjectile;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm*, TBO_InstanceData*);
  BGSObjectInstance(const BGSObjectInstance &);
  BGSObjectInstance& operator=(const BGSObjectInstance&);
  ~BGSObjectInstance() {
    TBO_InstanceData* old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refs)) delete old;
  }
};
class CombatInventoryItem {
public:
  struct Methods {
    void *slots[5];
    float (*GetMinRange)(const CombatInventoryItem *);
    float (*GetMaxRange)(const CombatInventoryItem *);
  } *methods;
  unsigned referenceCount, itemID;
  BGSObjectInstance Item;
  float fScore;
  unsigned Flags;
  const BGSEquipSlot *Slot;
};
class CombatInventoryItemRanged : public CombatInventoryItem {
public:
  TESAmmo *QAmmo() const;
};
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kNormal = 0 };
  char targetingState[0x20];
  unsigned uiOwnerID, Flags;
  void SetOwnerID(const BGSObjectInstance &item, BGSEquipIndex equip) {
    uiOwnerID = (item.pObject ? item.pObject->iFormID << 8 : 0) | equip.index;
  }
  struct Timer {
    float fStartTime, fTargetTime;
    bool Expired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
  } UpdateTimer;
};
class CombatProjectileAimController : public CombatAimController {
public:
  char projectileData[0x10];
  float fProjectileDelay;
  char aimData[0xa8 - 0x54];
  float fFireTime;
  struct { float fMin, fMax; } Range;
  float fAimVariance;
  char fireNodeState[0x18];
  CombatProjectileAimController(CombatController *, BGSProjectile *, const BGSObjectInstance &,
                                NiAVObject *, float, PRIORITY);
  struct Methods {
    void *preceding[13];
    void (*Update)(CombatProjectileAimController *);
  };
  void release() { DecRefCount(); }
  void Update() { (*reinterpret_cast<Methods **>(this))->Update(this); }
  bool CanUpdate() const {
    return (static_cast<unsigned char>(~static_cast<unsigned char>(Flags >> 1)) & 1) != 0;
  }
};
extern const float DAT_142c7f024;
class TESObjectWEAP : public TESForm {
public:
  struct RangedData { BGSProjectile* pOverrideProjectile; float fFireSeconds; };
  struct InstanceData : TBO_InstanceData {
    char instanceState[0x98 - 0x10];
    RangedData* pRangedData;
    char weaponState[0xc8 - 0xa0];
    float fSpeed;
  };
  char weaponState[0x198 - 0x20];
  InstanceData WeaponData;
  float GetFireSeconds(const InstanceData* instance) const {
    float time = DAT_142c7f024;
    if (instance && instance->pRangedData) return instance->pRangedData->fFireSeconds;
    if (WeaponData.pRangedData) return WeaponData.pRangedData->fFireSeconds;
    return time;
  }
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const;
};
class CombatBehaviorContextGrenade;
class CombatBehaviorContextBase;
template <class Context, class Base> class CombatBehaviorStaticBlackboardBase {};
template <class B> class CombatStaticBlackboard {
public:
  CombatStaticBlackboard();
};
template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<
          CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase>> {};
template<class Context, class Event> class CombatBehaviorEventSink {
public:
  CombatBehaviorEventSink();
};
class CombatSuppressiveFireRequest;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  T* GetObject() const { return static_cast<T*>(pObject); }
  typename T::InstanceData* GetInstanceData() const { return static_cast<typename T::InstanceData*>(spInstanceData); }
  BGSObjectInstanceT() : BGSObjectInstance(0,0) {}
  BGSObjectInstanceT(const BGSObjectInstance& item) : BGSObjectInstance(item.pObject, item.spInstanceData) {}
};
class BGSExplosion {
public:
  char explosionState[0x124];
  float fInnerRadius, fOuterRadius;
};
class BGSProjectile {
public:
  char projectileState[0xe8];
  BGSExplosion* pExplosion;
};
class CombatFormulas {
public:
  static float CalcExplosionPowerDistance(float innerRadius, float outerRadius, float power);
};
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>,
    public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
  NiPointer<CombatProjectileAimController> spAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  float fExplosionRadius;
  float fLastThrowTimeStamp;
  CombatBehaviorContextGrenade(const CombatInventoryItem*);
};

// src: PC_PDB_2019 0x140886f80
CombatBehaviorContextGrenade::CombatBehaviorContextGrenade(const CombatInventoryItem* apEquippedItem)
    : fExplosionRadius(0), fLastThrowTimeStamp(-FLT_MAX) {
  CombatController* combat = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(combat->spCachedAttacker, ActorHandle(combat->hAttacker)));
  {
    BGSObjectInstance item(apEquippedItem->Item);
    Weapon = BGSObjectInstanceT<TESObjectWEAP>(item);
  }
  EquipIndex = spattacker.actor->GetEquipIndex(apEquippedItem->Slot);
  TESAmmo* ammo = static_cast<const CombatInventoryItemRanged*>(apEquippedItem)->QAmmo();
  BGSProjectile* projectile = Weapon.GetObject()->GetProjectile(
      ammo, Weapon.GetInstanceData());
  if (projectile) {
    void* memory = MemoryManager::Instance().Allocate(sizeof(CombatProjectileAimController), 0, false);
    CombatProjectileAimController* aim;
    if (memory) {
      CombatController* owner = DAT_146a8c8f0->pController->pCombatController;
      float range = apEquippedItem->methods->GetMaxRange(apEquippedItem);
      aim = new (memory) CombatProjectileAimController(owner, projectile, Weapon, 0, range, CombatAimController::kNormal);
    } else {
      aim = 0;
    }
    spAimController.Set(aim);
    spAimController.ptr->SetOwnerID(Weapon, EquipIndex);
    spAimController.ptr->Flags |= 0x1000;
    TESObjectWEAP* weapon = Weapon.GetObject();
    const TESObjectWEAP::InstanceData* instance = Weapon.GetInstanceData();
    float fireTime = weapon->GetFireSeconds(instance);
    spAimController.ptr->fFireTime = fireTime / (instance ? instance->fSpeed : weapon->WeaponData.fSpeed);
    float minimum = DAT_14371e680;
    float range = apEquippedItem->methods->GetMinRange(apEquippedItem);
    spAimController.ptr->Range.fMin = range > minimum ? range : minimum;
    spAimController.ptr->fProjectileDelay = DAT_14371e4d0;
    if (spAimController.ptr->UpdateTimer.Expired() && spAimController.ptr->CanUpdate())
      spAimController.ptr->Update();
    BGSExplosion* explosion = projectile->pExplosion;
    fExplosionRadius = explosion ? CombatFormulas::CalcExplosionPowerDistance(explosion->fInnerRadius,
        explosion->fOuterRadius, DAT_14371e4e8) : 0;
  }
}
}   // namespace f4m_140886f80
