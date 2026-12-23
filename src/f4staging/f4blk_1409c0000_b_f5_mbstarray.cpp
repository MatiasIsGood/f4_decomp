// src/f4staging/f4blk_1409c0000_b_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x1409cbfb0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409cbfb0 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class ActorValueInfo;
struct ActorValue {
  char values[0x190];
  ActorValueInfo *pPOWER_ARMOR_BATTERY;
};
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(int, const ActorValueInfo &, float);
  virtual float GetModifier(int, const ActorValueInfo &) const;
  virtual void RestoreActorValue(const ActorValueInfo &, float);
  virtual void SetActorValue(const ActorValueInfo &, float);
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits) { this->iBits = bits; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

struct ExtraDataList {
  long refCount;
};
struct BSTSmartPointerIntrusiveRefCount {};
extern void FUN_140080790(ExtraDataList *) throw();
template <class T, class Policy> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&const_cast<ExtraDataList *>(ptr)->refCount);
  }
  __forceinline ~BSTSmartPointer() {
    ExtraDataList *extra = const_cast<ExtraDataList *>(ptr);
    if (extra && !_InterlockedDecrement(&extra->refCount)) {
      FUN_140080790(extra);
      MemoryManager::Instance().Deallocate(extra, false);
    }
  }
};
struct RemoveItemData;
struct Actor {
  struct Interface {
    void *formAndReferenceMethods[109];
    void (*RemoveItem)(Actor *, ObjectHandle *, RemoveItemData &);
  } *methods;
  char baseComponents[0x50];
  ActorValueOwner valueOwner;
  char referenceState[0x100 - 0x60];
  ExtraDataList *extra;
};
struct BSTSmallArrayHeapAllocatorCore {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    unsigned *heap;
    unsigned buffer[4];
  };
  BSTSmallArrayHeapAllocatorCore() {
    capacity = 0;
    local = 1;
  }
  unsigned *data() { return local ? buffer : heap; }
};
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *) throw();
extern const void *DAT_142c52e70[];
struct StackIndices : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  __forceinline ~StackIndices() {
    if (data()) {
      FUN_141b11be0(this);
      size = 0;
    }
  }
  __forceinline void Add(unsigned value) {
    struct Functor {
      const void **vtable;
      BSTSmallArrayHeapAllocatorCore *allocator;
    };
    Functor functor = {DAT_142c52e70, this};
    unsigned index =
        AddUninitialized(reinterpret_cast<const IAllocatorFunctor &>(functor), capacity, sizeof(unsigned));
    if (index != ~0u)
      new (data() + index) unsigned(value);
  }
};
struct RemoveItemData {
  StackIndices stacks;
  TESBoundObject *object;
  int count, reason;
  TESObjectREFR *otherContainer;
  void *dropLocation;
  void *rotation;
  RemoveItemData(TESBoundObject *obj)
      : object(obj), count(1), reason(0), otherContainer(0), dropLocation(0), rotation(0) {}
};
extern float DAT_14372a848;
extern Actor *DAT_1459d6fd0;
extern ActorValue &FUN_14006b1f0() throw();
extern bool FUN_1409cb2f0(const TESBoundObject *) throw();
extern bool FUN_140099b90(const ExtraDataList *, ObjectHandle &) throw();

extern bool FUN_1409cb2b0(TESObjectREFR &) throw();
extern float FUN_14008b320(const ExtraDataList *) throw();
extern void FUN_140df74d0(Actor *, const ActorValueInfo &) throw();
extern void FUN_1409ce4e0(Actor &, bool) throw();
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cbfb0
void HandleAddInventoryItem(Actor &arWearer, TESBoundObject *apObj,
                            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra) {
  if (&arWearer == DAT_1459d6fd0 && apObj) {
    const ActorValueInfo &battery = *FUN_14006b1f0().pPOWER_ARMOR_BATTERY;
    if (arWearer.valueOwner.GetActorValue(battery) <= 0.0f && FUN_1409cb2f0(apObj)) {
      ObjectHandle harmorFurn(0);
      FUN_140099b90(arWearer.extra, harmorFurn);
      NiPointer<TESObjectREFR> sparmorFurn;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurn, sparmorFurn);
      TESObjectREFR *furniture = sparmorFurn.m_pObject;
      if (furniture) {
        RemoveItemData data(apObj);
        data.stacks.Add(0);
        data.otherContainer = (!FUN_1409cb2b0(*furniture)) ? furniture : 0;
        ObjectHandle removed;
        arWearer.methods->RemoveItem(&arWearer, &removed, data);
      }
      float health = aspExtra.ptr ? FUN_14008b320(aspExtra.ptr) : -1.0f;
      float fullCharge = DAT_14372a848;
      const ActorValueInfo &newBattery = *FUN_14006b1f0().pPOWER_ARMOR_BATTERY;
      arWearer.valueOwner.SetActorValue(newBattery, fullCharge);
      FUN_140df74d0(&arWearer, *FUN_14006b1f0().pPOWER_ARMOR_BATTERY);
      if (health >= 0.0f) {
        float charge = DAT_14372a848;
        const ActorValueInfo &battery = *FUN_14006b1f0().pPOWER_ARMOR_BATTERY;
        arWearer.valueOwner.ModActorValue(2, battery, charge * health - charge);
      }
      FUN_1409ce4e0(arWearer, true);
    }
  }
}
} // namespace PowerArmor
}   // namespace f4m_1409cbfb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
