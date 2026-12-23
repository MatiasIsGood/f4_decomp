// src/f4staging/f4blk_140890000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>
#include <stdlib.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"

// @f4 0x14089e060
namespace f4m_14089e060 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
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
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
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
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class Actor;
class CombatController;
class CombatDialogueManager;
class CombatGroup;
class CombatInventory;
class CombatState;
extern void FUN_14103e3e0(CombatInventory *self);
extern void FUN_14108c920(CombatState *self);
extern void FUN_140daeda0(Actor *self, float afDecelerationMult);
extern int FUN_141028210(CombatGroup const *self, class Actor * apTarget);
extern bool FUN_140dff2b0(Actor const *self);
extern bool FUN_1410287b0(CombatGroup const *self, class Actor * apTarget);
extern bool FUN_141022d00(CombatDialogueManager const *self, class CombatController * apCombatController, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer);
extern void FUN_140dfe540(Actor *self, int aeState);
extern CombatDialogueManager *DAT_145a5c978;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  void FirstUpdate();
};

// src: PC_PDB_2019 0x14089e060
void CombatController::FirstUpdate() {
  ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  FUN_14103e3e0(pCombatInventory);
  FUN_14108c920(pCombatState);
  FUN_140daeda0(spattacker.actor, 1.0f);
  ActorRef sptarget(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  if (sptarget.actor) {
    bool detected = FUN_141028210(pCombatGroup, sptarget.actor) > 0;
    if (FUN_140dff2b0(spattacker.actor)) {
      int topic = detected ? 0x42 : (FUN_1410287b0(pCombatGroup, sptarget.actor) ? 0x43 : 0x41);
      FUN_141022d00(DAT_145a5c978, this, 5, topic, true, -1.0f);
    }
    FUN_140dfe540(spattacker.actor, detected ? 1 : 2);
  }
}
}   // namespace f4m_14089e060

// @f4 0x14089e290
namespace f4m_14089e290 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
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
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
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
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  bool bFirstUpdate, bStopCombat, bStoppingCombat;
  bool ShouldStopCombat();
};
extern bool FUN_1403f4d70(const TESObjectREFR *);
extern bool FUN_140e00c10(const Actor *);
extern bool FUN_140e00d10(const Actor *);

// src: PC_PDB_2019 0x14089e290
bool CombatController::ShouldStopCombat() {
  if (bStopCombat)
    return true;
  ActorRef sptarget(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  if (!sptarget.actor) {
    ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
    if (FUN_1403f4d70(spattacker.actor) &&
        (FUN_140e00c10(spattacker.actor) || FUN_140e00d10(spattacker.actor))) {
      bStoppingCombat = true;
      return false;
    }
    return true;
  }
  bStoppingCombat = false;
  return false;
}
}   // namespace f4m_14089e290

// @f4 0x14089e440
namespace f4m_14089e440 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x380 - sizeof(TESObjectREFR)];
  unsigned combatTarget;
  bool IsDead(bool check) {
    struct Methods {
      void *existing[192];
      bool (*isDead)(Actor *, bool);
    };
    return (*reinterpret_cast<Methods **>(this))->isDead(this, check);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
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
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
inline ActorHandle GetTargetHandle(Actor *actor) {
  if (actor && !(actor->refCount & 0x3ff))
    return DAT_1438cce04;
  return ActorManager::CreateHandle(actor);
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController;
class CombatDialogueManager;
class CombatGroup {
public:
  char data[0x98];
  unsigned targetCount;
};
extern CombatDialogueManager *DAT_145a5c978;
extern void FUN_141026d70(CombatGroup *, Actor *);
extern void FUN_141026d20(CombatGroup *, Actor *);
extern bool FUN_140dff2b0(const Actor *);
extern bool FUN_141022d00(const CombatDialogueManager *, CombatController *,
                          int, int, bool, float);
extern void FUN_140dfe540(Actor *, int);
extern void FUN_14089ddc0(CombatController *);
class CombatController {
public:
  char eventSource[0x40];
  CombatGroup *pCombatGroup;
  char stateData[0x20];
  ActorHandle hAttacker, hTarget;
  char behavior[0x100];
  unsigned uiCacheCount;
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  void SetTarget(Actor *);
};
// src: PC_PDB_2019 0x14089e440
void CombatController::SetTarget(Actor *apTarget) {
  ActorRef spattacker(
      ActorSource(spCachedAttacker.ptr, ActorHandle(hAttacker)));
  ActorRef sptarget(ActorSource(spCachedTarget.ptr, ActorHandle(hTarget)));
  if (apTarget == sptarget.actor)
    return;
  if (sptarget.actor && pCombatGroup)
    FUN_141026d70(pCombatGroup, sptarget.actor);
  hTarget = GetTargetHandle(apTarget);
  spattacker.actor->combatTarget = hTarget.value;
  if (uiCacheCount)
    spCachedTarget.Set(apTarget);
  if (!spattacker.actor->IsDead(false) && sptarget.actor && !apTarget) {
    if (sptarget.actor->IsDead(false) && pCombatGroup->targetCount <= 0u) {
      if (FUN_140dff2b0(spattacker.actor))
        FUN_141022d00(DAT_145a5c978, this, 5, 0x46, false, -1.0f);
      FUN_140dfe540(spattacker.actor, 0);
    }
  } else if (apTarget)
    FUN_141026d20(pCombatGroup, apTarget);
  FUN_14089ddc0(this);
}
}   // namespace f4m_14089e440

// @f4 0x14089e680
namespace f4m_14089e680 {
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

extern BGSEquipIndex DAT_1436e000c;

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;

    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
};

bool FUN_140e00c50(const Actor* apActor);

class CombatTargetSelector
{
public:
    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}

    operator T*() const;
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
};

template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    CombatHandlePair<T> pair;
    pair.spObject.m_pObject = 0;
    if (hObject.uiHandle != 0)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, pair.spObject);
        pair.pObject = pair.spObject.m_pObject;
        if (pair.spObject.m_pObject)
            pair.spObject.m_pObject->refObj.DecRefCount();
    }
    else
    {
        pair.pObject = pObject;
    }
    return pair.pObject;
}

class CombatController
{
public:
    unsigned char pad00[0x68];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char pad70[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }

    bool CanChangeTarget() const;
};

// src: PC_PDB_2019 0x14089e680
bool CombatController::CanChangeTarget() const
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    if (spattacker->IsStartingAttack(DAT_1436e000c) || FUN_140e00c50(spattacker.get()))
    {
        if (CombatTargetSelector::IsValidTarget(spattacker.get(), GetTarget()))
            return false;
    }
    return true;
}
}   // namespace f4m_14089e680

// @f4 0x14089ea60
namespace f4m_14089ea60 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class TESCombatStyle
{
public:
    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
    unsigned long long unkd8;
    unsigned int uiFlags;

    bool IsDueling() const { return ((uiFlags >> 0) & 1) != 0; }
    bool IsFlanking() const { return ((uiFlags >> 1) & 1) != 0; }
    bool IsCharging() const { return ((uiFlags >> 3) & 1) != 0; }
};

class CombatInventory
{
public:
    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    Block64 blkc0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned short usFlags;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject refObj;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle DAT_1438cce04;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* operator->() const { return m_pair.pObject; }
};

class CombatBehaviorTree;

class CombatBehaviorTreeManager
{
public:
    const CombatBehaviorTree* FindTree(const BSFixedString& arName) const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern unsigned int DAT_145a5cd00;
extern BSFixedString DAT_145a5ccf8;
extern BSFixedString DAT_145a5cd08;
extern BSFixedString DAT_145a5cd10;
extern "C" void FUN_142bc5910();
extern "C" void FUN_142bc5920();
extern "C" void FUN_142bc5900();

class CombatController
{
public:
    void SetBehaviorTree(const BSFixedString& arName, const CombatBehaviorTree* apTree);
    void ClearBehaviorTree(const BSFixedString& arName);
    void UpdateCurrentCombatStyle();

    Block64 blk00;
    unsigned long long unk40;
    unsigned long long unk48;
    CombatInventory* pCombatInventory;
    unsigned long long unk58;
    unsigned long long unk60;
    ActorHandle hAttacker;
    unsigned int unk6c;
    unsigned long long unk70;
    unsigned long long unk78;
    TESCombatStyle* pCurrentCombatStyle;
    unsigned long long unk88;
    Block64 blk90;
    Block64 blkd0;
    Block64 blk110;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

// src: PC_PDB_2019 0x14089ea60
void CombatController::UpdateCurrentCombatStyle()
{
    TESCombatStyle* pOldStyle = pCurrentCombatStyle;
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    pCurrentCombatStyle = spattacker->GetCombatStyle();
    if (pOldStyle != pCurrentCombatStyle)
    {
        pCombatInventory->usFlags |= 1;

        if ((DAT_145a5cd00 & 1) == 0)
        {
            DAT_145a5cd00 |= 1;
            new (&DAT_145a5ccf8) BSFixedString("CloseMovement");
            atexit(FUN_142bc5910);
        }
        if ((DAT_145a5cd00 & 2) == 0)
        {
            DAT_145a5cd00 |= 2;
            new (&DAT_145a5cd08) BSFixedString("FlankingMovement");
            atexit(FUN_142bc5920);
        }
        if ((DAT_145a5cd00 & 4) == 0)
        {
            DAT_145a5cd00 |= 4;
            new (&DAT_145a5cd10) BSFixedString("ChargingMovement");
            atexit(FUN_142bc5900);
        }

        if (pCurrentCombatStyle->IsFlanking() && (!pOldStyle || !pOldStyle->IsFlanking()))
        {
            SetBehaviorTree(DAT_145a5ccf8, BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindTree(DAT_145a5cd08));
        }
        else if (pCurrentCombatStyle->IsCharging() && (!pOldStyle || !pOldStyle->IsCharging()))
        {
            SetBehaviorTree(DAT_145a5ccf8, BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindTree(DAT_145a5cd10));
        }
        else if (pCurrentCombatStyle->IsDueling() && pOldStyle && !pOldStyle->IsDueling())
        {
            ClearBehaviorTree(DAT_145a5ccf8);
        }
    }
}
}   // namespace f4m_14089ea60

// @f4 0x14089ec60
namespace f4m_14089ec60 {
// CombatController::UpdatePackageData (attacker-handle prologue from verified 0x140891690)

class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class AIProcess;

class Actor : public TESForm, public BSHandleRefObject
{
public:
	uint8_t pad30[0x300 - 0x30];
	AIProcess* currentProcess;   // +300
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class TESPackage;

// The process's running package (stand-in layout).
struct ActorPackage
{
	uint8_t pad00[0x8];
	TESPackage* pPackage;   // +08
	uint8_t pad10[0x24 - 0x10];
	uint32_t uiFlags;       // +24
	bool IsNotFlag27Set() const { return !((uiFlags >> 27) & 1); }
};

class AIProcess
{
public:
	uint8_t pad00[0x18];
	ActorPackage kCurrentPackage;   // +18
	ActorPackage* GetRunningPackage() { return kCurrentPackage.pPackage ? &kCurrentPackage : 0; }
};

class CombatController
{
public:
	void UpdatePackageData(TESPackage* apCurrentPackage);
	void UpdateCurrentCombatStyle();
	void SetInactive(bool abInactive);

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? DAT_1438cce04 : h.hUntyped);
	}

	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;
	uint8_t pad180[0x18c - 0x180];
	bool bInactive;   // 18c
};

// src: PC_PDB_2019 0x14089ec60
void CombatController::UpdatePackageData(TESPackage* apCurrentPackage)
{
	UpdateCurrentCombatStyle();
	if (bInactive)
	{
		ActorSmartPtr<Actor> spAttacker(GetAttacker());
		ActorPackage* pPackage = static_cast<Actor*>(spAttacker)->currentProcess->GetRunningPackage();
		if (!pPackage || pPackage->IsNotFlag27Set())
			SetInactive(false);
	}
}
}   // namespace f4m_14089ec60

// @f4 0x14089ed70
namespace f4m_14089ed70 {
// src: modding community, reference count shares its word with the handle index.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        const long previous = _InterlockedExchangeAdd(
            reinterpret_cast<long*>(&m_uiRefCount), -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor;
class HandleManager;

template <int IndexBits, int GenerationBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: reasoned layout of the smart pointer passed to the handle lookup.
template <class T>
class NiPointer
{
public:
    T* pointer;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

typedef BSPointerHandle<Actor> ActorHandle;
extern "C" const ActorHandle DAT_1438cce04;
extern "C" __declspec(thread) bool DAT_146a8c8b9;

class TESBoundObject;
class TESFile;
class TESObjectCELL;
class LOADED_REF_DATA;
class BaseExtraList;
class BGSObjectInstanceExtra;
class BGSLocation;
class ActionInput;
class bhkWorld;
class NiAVObject;
class NiNode;
class BSAnimationGraphManager;

// src: modding community, form identity and reference subobjects.
class TESForm
{
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public AnimationGraphEventSink,
                      public IAnimationGraphManagerHolder
{
public:
    TESObjectCELL* parentCell;
    LOADED_REF_DATA* loadedData;
    TESBoundObject* baseObject;
    NiPoint3 angle;
    NiPoint3 location;
    BGSObjectInstanceExtra* instanceExtra;
    BaseExtraList* extraList;
    BGSLocation* currentLocation;
    NiAVObject* object3D;
    NiNode* root;
    bhkWorld* physicsWorld;
    BSAnimationGraphManager* animationGraphManager;
    ActionInput* currentAction;
    BSTArrayHeapAllocator attachedReferences;
    BSTArrayHeapAllocator animationProjects;
    BSTArrayHeapAllocator animationEvents;
    BSTArrayHeapAllocator activeEffects;
    BSTArrayHeapAllocator updateListeners;
    BSTArrayHeapAllocator animationGraphChannels;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* postUpdateDispelList;
    unsigned int flags;
};

class ActorState
{
public:
    enum SitSleepState
    {
        kNormal = 0,
        kSitting = 1
    };

    virtual ~ActorState();

    SitSleepState GetSitSleepState() const
    {
        return static_cast<SitSleepState>((stateFlags2 & 0x3800) >> 11);
    }

    unsigned int stateFlags1;
    unsigned int stateFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019, event registration and controller fields.
class CombatDelegateBase;
class CombatPtr;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class CombatBehaviorTree;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class CombatEventSource
{
public:
    BSTArray<CombatDelegateBase*> delegates;
    BSTArray<CombatPtr*> pendingRemovals;
    BSSpinLock lock;
    unsigned int dispatchDepth;
    unsigned int nextDelegateID;
};

class AITimer
{
public:
    float startTime;
    float targetTime;
};

class BSFixedString
{
public:
    const char* data;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    Entry* entries;
    Entry* freeList;
    const void* allocatorState;
};

enum COMBAT_STANCE
{
    kUnspecifiedStance = 0,
    kStandingStance = 1,
    kCrouchedStance = 2,
    kCoverStance = 3,
    kLeftLeanStance = 4,
    kRightLeanStance = 5,
    kAlternateCoverStance = 5
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea>> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;

    bool UpdateStance();
};

// src: PC_PDB_2019, animation execute signature.
class ActionInput
{
public:
    struct Data
    {
        Data() : floatValue(0.0f) {}

        union
        {
            unsigned int intValue;
            float floatValue;
        };
    };
};

class CombatAnimation
{
public:
    enum ANIM
    {
        kChangeSneak = 0xc,
        kStopLeaning = 0x28
    };

    static bool Execute(Actor* actor, ANIM animation, ActionInput::Data data = ActionInput::Data());
};

namespace CombatCoverActorUtilities
{
    void ExitCoverLocation(Actor* actor);
}

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> lookup;
    T* actor;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.lookup.pointer = nullptr;
        if (arProxy.hObject.handle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
                arProxy.hObject, pair.lookup);
            pair.actor = pair.lookup.pointer;
        }
        else
        {
            pair.actor = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.lookup.pointer)
            m_pair.lookup.pointer->DecRefCount();
    }

    T* get() const { return m_pair.actor; }
    T* operator->() const { return m_pair.actor; }
};

// src: PC_PDB_2019 0x14089ed70
bool CombatController::UpdateStance()
{
    bool updated = true;
    if (!DAT_146a8c8b9)
    {
        ActorHandle attackerHandle = hAttacker;
        CombatHandlePtrProxy<Actor> proxy(spCachedAttacker.pointer, attackerHandle);
        DAT_146a8c8b9 = updated;
        CombatHandlePtr<Actor> spattacker(proxy);
        Actor* attacker = spattacker.get();

        eDesiredStance = eDesiredStance == kUnspecifiedStance ? kStandingStance : eDesiredStance;

        if (attacker && eCurrentStance != eDesiredStance)
        {
            if (eCurrentStance == kLeftLeanStance || eCurrentStance == kRightLeanStance)
            {
                const ActionInput::Data& d1 = ActionInput::Data(); // Q14: keep ActionInput::Data temporaries in separate stack slots
                updated = CombatAnimation::Execute(
                    attacker, CombatAnimation::kStopLeaning, d1);
            }

            if (eCurrentStance == kCoverStance || eCurrentStance == kAlternateCoverStance)
            {
                COMBAT_STANCE desiredStance = eDesiredStance;
                CombatCoverActorUtilities::ExitCoverLocation(attacker);
                eDesiredStance = desiredStance;
            }

            if ((eDesiredStance == kCrouchedStance && attacker->GetSitSleepState() != ActorState::kSitting) ||
                (eCurrentStance == kCrouchedStance && attacker->GetSitSleepState() == ActorState::kSitting))
            {
                const ActionInput::Data& d2 = ActionInput::Data(); // Q14: keep ActionInput::Data temporaries in separate stack slots
                updated = CombatAnimation::Execute(
                    attacker, CombatAnimation::kChangeSneak, d2);
            }

            if (updated)
                eCurrentStance = eDesiredStance;
        }

        DAT_146a8c8b9 = false;
    }

    return updated;
}
}   // namespace f4m_14089ed70

// @f4 0x14089efb0
namespace f4m_14089efb0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void ExpandBuffer(unsigned auiMinSize);
    void SaveFormID(const TESForm* apForm, unsigned flags);
    void SaveString(const char* apString, unsigned flags);
    void SaveVariableSizedValue(unsigned value);
    char* Buffer;
    unsigned iBufferSize, iBufferPosition;
    void SaveDataEndian(const void* source, unsigned bytes, unsigned elementSize, unsigned flags);
    template <class T>
    void SaveData(const T* source, unsigned bytes, unsigned flags = 0) {
        if (bytes == sizeof(T)) {
            T value = *source;
            unsigned end = iBufferPosition + sizeof(T);
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<T*>(Buffer + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            SaveDataEndian(source, bytes, sizeof(T), flags);
        }
    }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct ActorPtr {
    Actor* value;
    explicit ActorPtr(Actor* p) : value(p) {}
    ~ActorPtr() { release(); }
    void release() {
        Actor* old = value;
        if (old)
            old->BSHandleRefObject::DecRefCount();
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
// The resolver writes the actor to a single pointer slot, which the caller releases after saving.
extern bool FUN_140023740(ActorHandle&, Actor*&);

extern void FUN_140e8f060(const AITimer*, BGSSaveGameBuffer*);

class TESCombatStyle;
class CombatObject {};
class CombatAimController : public CombatObject {};
class CombatViewController : public CombatObject {};
class CombatArea : public CombatObject {};
class CombatTargetSelector : public CombatObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
extern void FUN_14108bbf0(BGSSaveGameBuffer*, CombatObject*);
extern void FUN_14108ec60(const CombatState*, BGSSaveFormBuffer*);
extern void FUN_14103fc60(const CombatInventory*, BGSSaveFormBuffer*);
extern void FUN_141001670(const CombatBlackboard*, BGSSaveGameBuffer*);
extern void FUN_1410c03c0(const CombatBehaviorController*, BGSSaveFormBuffer*);

struct CombatGroup {
    unsigned uiGroupID;
};
struct CombatBehaviorTree {
    void* vtable;
    BSFixedString Name;
};

template <class T, class Allocator>
class CombatArray : public BSTArray<T, Allocator> {
public:
    unsigned QSize() const { return size; }
    const T& operator[](unsigned i) const { return begin()[i]; }
    const T* begin() const { return static_cast<const T*>(this->data); }
    __forceinline unsigned IndexOf(CombatObject* p) const {
        unsigned idx = (unsigned)-1;
        for (unsigned i = 0; i < size && idx == (unsigned)-1; ++i)
            if (begin()[i] == p)
                idx = i;
        return idx;
    }
};

struct MapEntry {
    BSFixedString key;
    CombatBehaviorTree* value;
    void* next;
};
static __forceinline bool IsEmpty(const MapEntry* cur, const MapEntry* end) {
    return cur < end && cur->next == 0;
}
struct BehaviorTreeMapType {
    char pad0[0xc];
    unsigned capacity;
    unsigned freeCount;
    char pad1[0x28 - 0x14];
    MapEntry* entries;
    template<class Visitor>
    __forceinline void ForEach(Visitor visit) const {
        MapEntry* cur = 0;
        MapEntry* end = 0;
        MapEntry* first = entries;
        if (first) {
            cur = first;
            end = first + capacity;
            while (IsEmpty(cur, end))
                ++cur;
        }
        MapEntry* last = 0;
        if (first)
            last = first + capacity;
        while (cur != last) {
            visit(cur);
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
};


class CombatController {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    char combatEventSource[0x40];
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
    unsigned eCurrentStance;
    unsigned eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    CombatArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    CombatArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    CombatViewController* pActiveViewController;
    CombatArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    CombatArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    CombatArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BehaviorTreeMapType BehaviorTreeMap;
    unsigned uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// src: PC_PDB_2019 0x14089efb0
void CombatController::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const {
    {
        ActorHandle handle = hAttacker;
        Actor* ref = 0;
        FUN_140023740(handle, ref);
        ActorPtr resolved(ref);
        apSaveGameBuffer->SaveFormID(resolved.value, 0);
    }
    {
        ActorHandle handle = hTarget;
        Actor* ref = 0;
        FUN_140023740(handle, ref);
        ActorPtr resolved(ref);
        apSaveGameBuffer->SaveFormID(resolved.value, 0);
    }
    int icombatGroupID = pCombatGroup->uiGroupID;
    apSaveGameBuffer->SaveData(&icombatGroupID, 4);
    apSaveGameBuffer->SaveDataEndian(&eCurrentStance, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eDesiredStance, 4, 4, 0);
    apSaveGameBuffer->SaveData(&bFirstUpdate, 1);
    apSaveGameBuffer->SaveData(&bStopCombat, 1);
    apSaveGameBuffer->SaveData(&bStoppingCombat, 1);
    apSaveGameBuffer->SaveData(&bPaused, 1);
    apSaveGameBuffer->SaveData(&bInactive, 1);
    apSaveGameBuffer->SaveData(&fLowMovementDelta, 4);
    FUN_140e8f060(&UpdateTimer, apSaveGameBuffer);
    {
        unsigned count = &AimControllerArray ? AimControllerArray.QSize() : 0;
        const auto& items = AimControllerArray;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i)
            FUN_14108bbf0(apSaveGameBuffer, items[i]);
    }
    unsigned uiactiveAimControllerIndex = AimControllerArray.IndexOf(pActiveAimController);
    apSaveGameBuffer->SaveData(&uiactiveAimControllerIndex, 4);
    unsigned uicurrentAimControllerIndex = AimControllerArray.IndexOf(pCurrentAimController);
    apSaveGameBuffer->SaveData(&uicurrentAimControllerIndex, 4);
    {
        unsigned count = &ViewControllerArray ? ViewControllerArray.QSize() : 0;
        const auto& items = ViewControllerArray;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i) {
            const auto& item = items[i];
            FUN_14108bbf0(apSaveGameBuffer, item);
        }
    }
    const auto& views = ViewControllerArray;
    const auto& activeView = pActiveViewController;
    unsigned uiactiveViewControllerIndex = views.IndexOf(activeView);
    apSaveGameBuffer->SaveData(&uiactiveViewControllerIndex, 4);
    {
        unsigned count = &CombatAreaArray ? CombatAreaArray.QSize() : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        unsigned i = 0;
        const auto& items = CombatAreaArray;
        for (; i < count; ++i) {
            const auto& item = items[i];
            FUN_14108bbf0(apSaveGameBuffer, item);
        }
    }
    const auto& areas = CombatAreaArray;
    const auto& activeArea = pActiveCombatArea;
    unsigned uiactiveCombatAreaIndex = areas.IndexOf(activeArea);
    apSaveGameBuffer->SaveData(&uiactiveCombatAreaIndex, 4);
    {
        unsigned count = &TargetSelectorArray ? TargetSelectorArray.QSize() : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i) {
            const auto& item = TargetSelectorArray[i];
            FUN_14108bbf0(apSaveGameBuffer, item);
        }
    }
    FUN_14108bbf0(apSaveGameBuffer, spDefaultTargetSelector);
    FUN_14108bbf0(apSaveGameBuffer, pActiveTargetSelector);
    {
        unsigned count = &CombatObjectArray ? CombatObjectArray.QSize() : 0;
        const auto& items = CombatObjectArray;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i)
            FUN_14108bbf0(apSaveGameBuffer, items[i]);
    }
    apSaveGameBuffer->SaveVariableSizedValue(BehaviorTreeMap.capacity - BehaviorTreeMap.freeCount);
    BehaviorTreeMap.ForEach([&](MapEntry* cur) {
        apSaveGameBuffer->SaveString(cur->key.QString(), 0);
        apSaveGameBuffer->SaveString(cur->value->Name.QString(), 0);
    });
    FUN_14108ec60(pCombatState, apSaveGameBuffer);
    FUN_14103fc60(pCombatInventory, apSaveGameBuffer);
    FUN_141001670(pCombatBlackboard, apSaveGameBuffer);
    FUN_1410c03c0(pBehaviorController, apSaveGameBuffer);
}
}   // namespace f4m_14089efb0
