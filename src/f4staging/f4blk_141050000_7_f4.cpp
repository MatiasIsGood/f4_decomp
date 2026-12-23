// src/f4staging/f4blk_141050000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x141057170
namespace f4m_141057170 {
template <class T> class NiPointer { public: T *ptr; };
template <> class NiPointer<Actor> {
  typedef Actor T;

public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer<Actor> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

// GetSmartPointer reads a handle and writes the owning actor pointer through its second argument.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut.Set(static_cast<Actor*>(entry.object));
        if (!(entry.state & 0x4000000) ||
            (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index)
            spSmartPointerOut.Set(0);
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern const ActorHandle DAT_1438cce04;

// CanBeDisarmed takes only the actor in the first argument.
extern bool FUN_140d8fc20(const Actor *self);
template <class T> class CombatHandlePtrProxy {
public:
  T *pObject;
  ActorHandle hObject;
  CombatHandlePtrProxy(T *ptr, const ActorHandle &h)
      : pObject(ptr) { hObject.iBits = (ptr ? DAT_1438cce04 : h).iBits; }
};
typedef CombatHandlePtrProxy<Actor> ActorSource;
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  explicit CombatHandlePtr(const ActorSource &source) {
    if (source.hObject.iBits) {
      FUN_140023870(source.hObject, spObject);
      pObject = spObject.ptr;
    } else {
      pObject = source.pObject;
    }
  }
};

typedef CombatHandlePtr<Actor> ActorRef;
extern float DAT_145ac7a08;
static inline bool IsExpired(const AITimer &timer) {
  return DAT_145ac7a08 - timer.fStartTime >= timer.fTargetTime;
}
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T>
  T GetValue(const CombatBlackboardKey<T> &arKey) const;
};
extern const CombatBlackboardKey<AITimer> DAT_145ad7b20;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard; // 58
  char state2[0x8];
  ActorHandle hAttacker, hTarget; // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget; // 178
  const CombatBlackboard &GetBlackboard() const { return *pBlackboard; }
  ActorSource Attacker() const {
    ActorHandle attacker = hAttacker;
    return ActorSource(spCachedAttacker, attacker);
  }
};

class CombatInventoryItemMagic;
class CombatMagicCaster {
protected:
  virtual ~CombatMagicCaster();
  virtual void CasterSlot1();
  virtual void CasterSlot2();
  virtual void CasterSlot3();
  virtual void CasterSlot4();
  virtual void CasterSlot5();
  virtual void CasterSlot6();
  virtual void CasterSlot7();
  virtual void CasterSlot8();
  virtual void CasterSlot9();
  virtual ActorSource GetMagicTarget(const CombatController *) const;
  char casterState[8];
  NiPointer<CombatInventoryItemMagic> spMagicItem;
  bool CheckCost(const CombatController *) const;
  static bool CheckTargetValid(const CombatController *, Actor *,
                               const CombatInventoryItemMagic *);
};
class CombatUtilities {
public:
  struct CheckDistanceProxy {
    float fDistanceSquared, fOffsetDistance;
    CheckDistanceProxy(float distance, float extent)
        : fDistanceSquared(distance), fOffsetDistance(extent) {}
    bool operator<(float range) const {
      range += fOffsetDistance;
      return fDistanceSquared < range * range;
    }
  };
  static CheckDistanceProxy CheckRange(const TESObjectREFR *attacker,
                                       const TESObjectREFR *target) {
    return CheckDistanceProxy(CalculateDistanceSquared(attacker, target),
                              GetAttackerTargetExtents(attacker, target));
  }

  static float GetAttackerTargetExtents(const TESObjectREFR *,
                                        const TESObjectREFR *);
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
};
extern float FUN_1410b83e0(Actor *, TESObjectREFR *);
extern float DAT_1437220b8;
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
  virtual bool CheckStartCast(const CombatController *);
};

// src: PC_PDB_2019 0x141057170
bool CombatMagicCasterDisarm::CheckStartCast(
    const CombatController *apCombatController) {
  bool result = false;
  if (IsExpired(apCombatController->GetBlackboard().GetValue(DAT_145ad7b20))) {
    ActorRef sptarget(GetMagicTarget(apCombatController));
    if (sptarget && FUN_140d8fc20(sptarget)) {
      ActorRef spattacker(apCombatController->Attacker());
      if (CheckCost(apCombatController) &&
          CheckTargetValid(apCombatController, sptarget, spMagicItem.ptr)) {
        float attackRange = FUN_1410b83e0(sptarget, spattacker);
        float reach = DAT_1437220b8;
        if (CombatUtilities::CheckRange(spattacker, sptarget) <
            (attackRange + reach))
          result = true;
      }
    }
  }
  return result;
}
}   // namespace f4m_141057170

// @f4 0x1410576e0
namespace f4m_1410576e0 {
template <uint32_t INDEX_BITS, uint32_t AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_SHIFT) - 1) << INDEX_BITS,
        ACTIVE_BIT = 1u << (INDEX_BITS + AGE_SHIFT)
    };

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) { this->uiHandle = arHandle.uiHandle; }
    operator bool() const { return this->uiHandle != 0; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t GetHandleIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount(); 
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};

class Actor : public TESObjectREFR {
public:
};

class HandleManager;
struct BSHandleEntry
{
    uint32_t uiBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut)
    {
        const uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            const uint32_t uiIndex = uiHandle & BSPointerHandle<T>::INDEX_MASK;
            const uint32_t uiAge = uiHandle & BSPointerHandle<T>::AGE_MASK;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.uiBits & BSPointerHandle<T>::ACTIVE_BIT)
                || (rEntry.uiBits & BSPointerHandle<T>::AGE_MASK) != uiAge
                || aspSmartPointerOut->GetHandleIndex() != uiIndex)
            {
                aspSmartPointerOut = 0;
            }
        }
        else
        {
            aspSmartPointerOut = 0;
        }
        return aspSmartPointerOut != 0;
    } 
};

extern BSPointerHandle<Actor> DAT_1438cce04;

struct CombatActorRef {
    CombatActorRef(Actor* apActor, const BSPointerHandle<Actor>& arHandle) : pActor(apActor), Handle(apActor ? DAT_1438cce04 : arHandle) {}

    Actor* pActor;
    BSPointerHandle<Actor> Handle;
};

class CombatActorPtr {
public:
    CombatActorPtr(const CombatActorRef& arRef)
    {
        if (arRef.Handle) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.Handle, spActor);
            pActor = spActor;
        } else {
            pActor = arRef.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatInventory {
public:
    char pad000[0x1c4];
    float fMaximumRange;
};

class CombatController {
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatActorRef GetAttacker() const { return CombatActorRef(spCachedAttacker, GetAttackerHandle()); }
    CombatActorRef GetTarget() const { return CombatActorRef(spCachedTarget, GetTargetHandle()); }

    char pad000[0x50];
    CombatInventory* pCombatInventory;
    char pad058[0x10];
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    char pad070[0x178 - 0x70];
    Actor* spCachedAttacker;
    Actor* spCachedTarget;
};

class CombatUtilities {
public:
    static float CalculateDesiredAttackRange(Actor* apActor, TESObjectREFR* apTarget);
};

class EffectItem {
public:
    float GetMagnitude() const;
};

class CombatMagicItemData {
public:
    char pad00[0x38];
    EffectItem* GetEffect() const { return pEffect; }
    EffectItem* pEffect;
    float fRange;
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();
    virtual bool CheckStartCast(const CombatController* apCombatController);

protected:
    bool CheckCost(const CombatController* apCombatController) const;
    bool CheckAlreadyCast(const CombatController* apCombatController) const;

public:
    uint64_t unk08;
    CombatMagicItemData* pItemData;
    uint64_t unk18;
};

class CombatMagicCasterCloak : public CombatMagicCaster {
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

extern float DAT_143721d58;
extern float DAT_143722100;
extern float DAT_14372d328;

// src: PC_PDB_2019 0x1410576e0
bool CombatMagicCasterCloak::CheckStartCast(const CombatController* apCombatController)
{
    bool bresult = false;
    if (CheckCost(apCombatController) && !CheckAlreadyCast(apCombatController)) {
        const float fscale = DAT_14372d328;
        float frange = pItemData->GetEffect()->GetMagnitude() * fscale + DAT_143722100;
        if (frange > apCombatController->pCombatInventory->fMaximumRange) {
            bresult = true;
        } else if (!(DAT_143721d58 > pItemData->fRange)) {
            CombatActorPtr spattacker(apCombatController->GetAttacker());
            CombatActorPtr sptarget(apCombatController->GetTarget());
            if (frange > CombatUtilities::CalculateDesiredAttackRange(sptarget, spattacker))
                bresult = true;
        }
    }
    return bresult;
}
}   // namespace f4m_1410576e0

// @f4 0x141057e20
namespace f4m_141057e20 {
class MagicItem;

class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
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

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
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

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> DAT_1438cce04;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    class CombatGroup* pCombatGroup;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    BSPointerHandle<Actor> hTarget;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatInventoryItemMagic)
// src: reasoned layout (the spell it casts is returned by virtual slot 22)
class CombatInventoryItemMagic
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    // src: reasoned name (the spell this inventory item stands for)
    virtual MagicItem* GetMagicItem() const;
};

// src: PC_PDB_2019 (CombatMagicCaster)
class CombatMagicCaster
{
protected:
    // src: PC_PDB_2019 0x1410546e0
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    // src: PC_PDB_2019 0x141054980
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);
};

// src: PC_PDB_2019 (CombatMagicCasterChameleon)
class CombatMagicCasterChameleon : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141057e20
bool CombatMagicCasterChameleon::CheckShouldEquip(const CombatController* apCombatController,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bResult = false;
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttacker());
    if (CheckCost(apCombatController, apMagicItem)) {
        if (!CheckAlreadyCast(spattacker, apMagicItem->GetMagicItem()))
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141057e20
