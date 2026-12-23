// src/f4staging/f4blk_141050000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141058000
namespace f4m_141058000 {
class CombatController;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class CombatInventoryItemMagic;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class TESCombatStyle;
class MagicItem;
class TESAmmo;
class HandleManager;

// src: modding community, handle-managed reference counting on world references
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community for the form type and weapon ammunition
class TESForm {
public:
    enum FormType : uint8_t {
        Weapon = 0x2b
    };

    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI and modding community, the handle reference-counting base
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}

    void Release()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    T* ptr;
};

// src: PC_PDB_2019 0x140023870
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;

    bool HasValue() const { return handle.value != 0; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;
extern const float DAT_143728d90;
extern const float DAT_143722190;

// src: PC_PDB_2019 0x140898120 and 0x1408aab30
struct CombatTargetPtrProxy {
    CombatTargetPtrProxy(Actor* cached, const BSPointerHandle<Actor>& targetHandle)
        : cachedActor(cached), handle(targetHandle)
    {}

    Actor* cachedActor;
    BSPointerHandle<Actor> handle;
};

struct CombatTargetPtr {
    explicit CombatTargetPtr(const CombatTargetPtrProxy& actorHandle)
    {
        if (actorHandle.handle.HasValue()) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(actorHandle.handle, ownedActor);
            actor = ownedActor.ptr;
        } else {
            actor = actorHandle.cachedActor;
        }
    }

    Actor* get() const { return actor; }

    NiPointer<Actor> ownedActor;
    Actor* actor;
};

// src: PC_PDB_2019 0x141058000
class CombatController {
public:
    bool IsFleeing() const;
    bool IsTargetReachable(float range) const;

    CombatTargetPtrProxy GetAttackerHandle() const
    {
        const BSPointerHandle<Actor> attackerHandle = hAttacker;
        Actor* cachedAttacker = spCachedAttacker.ptr;
        const BSPointerHandle<Actor>& handle = cachedAttacker ? DAT_1438cce04 : attackerHandle;
        return CombatTargetPtrProxy(cachedAttacker, handle);
    }

    std::aligned_storage<0x40, 8>::type combatEventSource;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    int eCurrentStance;
    int eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    std::aligned_storage<8, 4>::type UpdateTimer;
    float fLowMovementDelta;
    std::aligned_storage<24, 8>::type AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    std::aligned_storage<24, 8>::type ViewControllerArray;
    CombatViewController* pActiveViewController;
    std::aligned_storage<24, 8>::type CombatAreaArray;
    CombatArea* pActiveCombatArea;
    std::aligned_storage<24, 8>::type TargetSelectorArray;
    CombatTargetSelector* spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    std::aligned_storage<24, 8>::type CombatObjectArray;
    std::aligned_storage<48, 8>::type BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class TESObjectWEAP : public TESForm {
public:
    std::aligned_storage<0x1e0, 8>::type weaponComponents;
    TESAmmo* ammo;
};

// src: PC_PDB_2019 0x1402f7b50 and reasoned reference counting
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data = nullptr);

    void Release()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: reasoned name for the form associated with the bound-item effect
class EffectSetting {
public:
    std::aligned_storage<0x78, 8>::type effectProperties;
    TESForm* associatedForm;
};

class EffectItem {
public:
    float magnitude;
    uint32_t area;
    uint32_t duration;
    float rawCost;
    EffectSetting* effectSetting;
};

// src: PC_PDB_2019 0x141058000 and reasoned name for the virtual magic accessor
class CombatInventoryItem {
public:
    enum CATEGORY {
        Weapon
    };

    virtual ~CombatInventoryItem();

    // The remaining base-class virtual slots have yet to be identified.
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();

    std::aligned_storage<0x30, 8>::type inventoryItemState;
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual void UnidentifiedMagicSlot();
    virtual const MagicItem* GetMagicItem() const;

    EffectItem* pEffect;
};

// src: PC_PDB_2019 0x14103f730, with a reasoned name for the range threshold
class CombatInventory {
public:
    float GetMaximumScore(CombatInventoryItem::CATEGORY category) const;
    float CalculateItemScore(const BGSObjectInstance& instance, TESForm* ammo) const;

    std::aligned_storage<0x1c4, 4>::type inventoryState;
    float fMinimumWeaponRange;
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* actor, const BGSObjectInstance& instance, TESForm* ammo);
};

class CombatMagicCaster {
protected:
    static bool CheckCost(const CombatController* controller, const CombatInventoryItemMagic* item);
    static bool CheckAlreadyCast(Actor* actor, const MagicItem* magic);
    static bool CheckTargetValid(const CombatController* controller, Actor* actor, const CombatInventoryItemMagic* item);
};

class CombatMagicCasterBoundItem : public CombatMagicCaster {
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141058000
bool CombatMagicCasterBoundItem::CheckShouldEquip(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    bool shouldEquip = false;
    if (!apCombatController->IsFleeing() && CheckCost(apCombatController, apMagicItem)) {
        CombatTargetPtr spattacker(apCombatController->GetAttackerHandle());
        Actor* attacker = spattacker.get();
        if (!CheckAlreadyCast(attacker, apMagicItem->GetMagicItem())
            && CheckTargetValid(apCombatController, attacker, apMagicItem)) {
            TESForm* form = apMagicItem->pEffect->effectSetting->associatedForm;
            if (form) {
                const CombatInventory* inventory = apCombatController->pCombatInventory;
                TESForm* ammo = nullptr;
                if (form->formType == TESForm::Weapon)
                    ammo = reinterpret_cast<TESForm*>(static_cast<TESObjectWEAP*>(form)->ammo);

                float score;
                {
                    BGSObjectInstance instance(form);
                    score = apCombatController->pCombatInventory->CalculateItemScore(instance, ammo);
                    if (instance.instanceData) {
                        instance.Release();
                        attacker = spattacker.get();
                    }
                }
                if (score - DAT_143728d90 > apCombatController->pCombatInventory->GetMaximumScore(CombatInventoryItem::Weapon)) {
                    float range;
                    {
                        BGSObjectInstance instance(form);
                        range = CombatUtilities::CalculateItemMaxRange(attacker, instance, ammo);
                        instance.Release();
                    }
                    if (DAT_143722190 + range > inventory->fMinimumWeaponRange
                        && apCombatController->IsTargetReachable(range))
                        shouldEquip = true;
                }
            }
        }
        spattacker.ownedActor.Release();
    }
    return shouldEquip;
}
}   // namespace f4m_141058000

// @f4 0x141058340
namespace f4m_141058340 {
extern uint32_t DAT_145ad8104, DAT_145ad8100;
extern const char DAT_142d5d698[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterBoundItem; caches the registered type ID.
uint32_t FUN_141058340() {
    if (!(DAT_145ad8104 & 1)) {
        DAT_145ad8104 |= 1;
        return DAT_145ad8100 = FUN_14108a550(DAT_142d5d698);
    }
    return DAT_145ad8100;
}
}   // namespace f4m_141058340

// @f4 0x1410583a0
namespace f4m_1410583a0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_1410583a0(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_1410583a0

// @f4 0x1410583c0
namespace f4m_1410583c0 {
class TESObjectCELL;

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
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
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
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

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

class CombatInventory {
public:
  char itemAndRangeState[0x1c4];
  float fEffectiveDistanceMin;
};
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};
class CombatUtilities {
public:
  static float CalculatePhysicalAttackRange(Actor *apAttacker,
                                            TESObjectREFR *apTarget) throw();
};
extern float FUN_1410b8360(Actor *apAttacker, TESObjectREFR *apTarget) throw();
extern float DAT_143721d58, DAT_1437221c0;
class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
};
class CombatMagicCasterArmor : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
// src: PC_PDB_2019 0x1410583c0
bool CombatMagicCasterArmor::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing()) {
    ActorRef spattacker(apCombatController->Attacker());
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem())) {
      ActorRef sptarget(apCombatController->Target());
      float fRange = FUN_1410b8360(sptarget.actor, spattacker.actor);
      if (fRange > 0.0f) {
        if (!(DAT_143721d58 > apMagicItem->fDuration))
          result = true;
        else if (fRange + DAT_1437221c0 >
                 apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace f4m_1410583c0

// @f4 0x1410585d0
namespace f4m_1410585d0 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_1410585d0
{
	bool FUN_141054cc0(void* a_target);
	bool FUN_141054e80(void* a_target);

	bool FUN_1410585d0(void* a_target);
};

// True when FUN_141054cc0 passes for the target and FUN_141054e80 fails for the target.
bool CheckedObject_1410585d0::FUN_1410585d0(void* a_target)
{
	bool result = false;
	if (FUN_141054cc0(a_target)) {
		if (!FUN_141054e80(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_1410585d0

// @f4 0x1410587d0
namespace f4m_1410587d0 {
extern uint32_t DAT_145ad810c, DAT_145ad8108;
extern const char DAT_142d5d738[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterArmor; caches the registered type ID.
uint32_t FUN_1410587d0() {
    if (!(DAT_145ad810c & 1)) {
        DAT_145ad810c |= 1;
        return DAT_145ad8108 = FUN_14108a550(DAT_142d5d738);
    }
    return DAT_145ad8108;
}
}   // namespace f4m_1410587d0

// @f4 0x141058870
namespace f4m_141058870 {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x141058870

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char DAT_1438cce04[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *reinterpret_cast<const unsigned int *>(DAT_1438cce04);
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;

// src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 3> > &a_handle,
                                NiPointer<T> &a_spObject);
};

// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(DAT_1438cce04)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool FUN_140023870(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool FUN_1410546e0(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool FUN_141054980(Actor *apActor, const MagicItem *apMagicItem) throw();
bool FUN_141054800(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

// src: PC_PDB_2019 0x141058870
bool CombatMagicCasterTargetEffect::CheckShouldEquip(const CombatController *apCombatController,
                                                     const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;

    if (!apCombatController->IsFleeing())
    {
        MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
        CombatHandleSource source =
            pMagic->vtable->GetDelivery(pMagic) == 0
                ? CombatHandleSource(apCombatController->spCachedAttacker.m_pObject,
                                     apCombatController->hAttacker)
                : CombatHandleSource(apCombatController->spCachedTarget.m_pObject,
                                     apCombatController->hTarget);

        Actor *pResolved = nullptr;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;
        Actor *pActor = source.pObject;

        if (source.hHandle.iBits != 0)
        {
            FUN_140023870(source.hHandle,
                                                                                  sptarget.spObject);
            pResolved = sptarget.spObject.m_pObject;
            pActor = sptarget.spObject.m_pObject ? pResolved : nullptr;
            sptarget.pObject = pActor;
        }
        else
        {
            sptarget.pObject = pActor;
        }

        if (FUN_1410546e0(apCombatController, apMagicItem))
        {
            MagicItem *pCastedMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!FUN_141054980(pActor, pCastedMagic))
            {
                if (FUN_141054800(apCombatController, pActor, apMagicItem))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }

    return bShouldEquip;
}
}   // namespace f4m_141058870

// @f4 0x141058a00
namespace f4m_141058a00 {
class CombatMagicCasterTargetEffect
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool FUN_141058a00(void* target);       // slot 6

    bool FUN_141054cc0(void* target);
    bool FUN_141054e80(void* target);
    bool FUN_141054de0(void* target);
};

bool CombatMagicCasterTargetEffect::FUN_141058a00(void* target)
{
    bool result = false;
    if (FUN_141054cc0(target) && !FUN_141054e80(target))
    {
        if (FUN_141054de0(target))
            result = true;
    }
    return result;
}
}   // namespace f4m_141058a00

// @f4 0x141058a80
namespace f4m_141058a80 {
extern uint32_t DAT_145ad8114, DAT_145ad8110;
extern const char DAT_142d5d7c8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterTargetEffect; caches the registered type ID.
uint32_t FUN_141058a80() {
    if (!(DAT_145ad8114 & 1)) {
        DAT_145ad8114 |= 1;
        return DAT_145ad8110 = FUN_14108a550(DAT_142d5d7c8);
    }
    return DAT_145ad8110;
}
}   // namespace f4m_141058a80

// @f4 0x141058b00
namespace f4m_141058b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object3* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void* vf22(Object2*);
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5cfb8[];
extern unsigned char DAT_142d5d7f8[];

void* FUN_141058b00(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_142d5cfb8;
    (&apArg1->m10)[0] = (Object3*)apArg2;
    if (apArg2 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m8);
    }
    apArg1->m18 = apArg1->m10->vf22(apArg2);
    apArg1->m0 = DAT_142d5d7f8;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_141058b00

// @f4 0x141058b80
namespace f4m_141058b80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    uint8_t pad18[0x8];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d5cfb8[];
extern unsigned char DAT_142d5d7f8[];
void FUN_14108a530(void*);

void FUN_141058b80(Object* apArg1)
{
    apArg1->m0 = DAT_142d5d7f8;
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf1();
        }
    }
    Object3* value3 = apArg1->m10;
    apArg1->m0 = DAT_142d5cfb8;
    if (value3 != 0)
    {
        long count1 = _InterlockedDecrement((long*)&value3->m8);
        if (count1 == 0)
        {
            value3->vf1();
        }
    }
    FUN_14108a530(apArg1);
}
}   // namespace f4m_141058b80

// @f4 0x141058c40
namespace f4m_141058c40 {
extern float DAT_143721d58;

class EffectSetting {
public:
    char precedingFields[0xD0];
    uint32_t archetype;
};

struct EffectItem {
    float magnitude;
    unsigned int area;
    unsigned int duration;
    EffectSetting* baseEffect;
};

class CombatInventoryItem {
public:
    enum CATEGORY { LongRangeMagic = 4, ShortRangeMagic = 5 };
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    char precedingFields[0x38];
    EffectItem* effect;
    float range;

    float GetReanimateRange() const {
        const uint32_t unlimitedRangeArchetype = 0x2f;
        return effect->baseEffect->archetype == unlimitedRangeArchetype ? FLT_MAX : range;
    }
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    uint32_t refCount;
    CombatInventoryItemMagic* item;
};

class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

// src: PC_PDB_2019 0x141058c40
CombatInventoryItem::CATEGORY CombatMagicCasterReanimate::GetCategory() const {
    return item->GetReanimateRange() >= DAT_143721d58 ? CombatInventoryItem::LongRangeMagic
                                                   : CombatInventoryItem::ShortRangeMagic;
}
}   // namespace f4m_141058c40

// @f4 0x141058c90
namespace f4m_141058c90 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};



Arg1* FUN_141058c90(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u28;
	apArg1->u0 = 0;
	apArg1->u8 = v0;
	return apArg1;
}
}   // namespace f4m_141058c90

// @f4 0x141058df0
namespace f4m_141058df0 {
class TESObjectCELL;


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *const &value) throw() {
    if (ptr != value) {
      T *old = ptr;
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:

};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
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
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(ActorHandle h) throw() {
    ActorManager::GetSmartPointer(h, held);
    actor = held.ptr;
  }
  void Assign(const ActorRef& rhs) throw() {
    held.Set(rhs.held.ptr);
    actor = rhs.actor;
  }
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
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> DAT_145ad7b30;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }

};

class CombatInventoryItemMagic;
class MagicItem;
class CombatProjectileAimController {
public:
  char aimState[0x24];
  ActorHandle hTarget;
  void SetTarget(ActorHandle h) { hTarget = h; }
};
class CombatMagicCaster {
protected:
  virtual ~CombatMagicCaster();
  char casterState[8];
  CombatInventoryItemMagic* pMagicItem;
  MagicItem* pMagic;
  bool CheckCost(const CombatController*) const throw();
  static bool CheckAlreadyCast(Actor*, const MagicItem*) throw();
};
class CombatMagicCasterReanimate : public CombatMagicCaster {
protected:
  static ActorHandle FindTarget(const CombatController*, const CombatInventoryItemMagic*) throw();
  static bool IsTargetValid(const CombatController*, const CombatInventoryItemMagic*, Actor*) throw();
  CombatProjectileAimController* spAimController;
  ActorHandle hTarget;
public:
  virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141058df0
bool CombatMagicCasterReanimate::CheckStartCast(const CombatController* apCombatController) {
  bool result = false;
  ActorRef spattacker(apCombatController->Attacker());
  if (apCombatController->pBlackboard->GetValue(DAT_145ad7b30).IsExpired() &&
      CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.actor, pMagic)) {
    ActorRef sptarget(hTarget);
    if (!IsTargetValid(apCombatController, pMagicItem, sptarget.actor)) {
      hTarget = FindTarget(apCombatController, pMagicItem);
      sptarget.Assign(ActorRef(hTarget));
      if (spAimController) spAimController->SetTarget(hTarget);
    }
    if (sptarget.actor) result = true;
  }
  return result;
}
}   // namespace f4m_141058df0
