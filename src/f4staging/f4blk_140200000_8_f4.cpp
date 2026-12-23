// src/f4staging/f4blk_140200000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140208430
namespace f4m_140208430 {
struct BGSLocation;
struct BGSKeyword;
struct TESObjectREFR;

struct BSHandleRefObject {
    virtual void VFunc00();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR {
    uint8_t baseData[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* object;
    NiPointer() : object(0) {}
    NiPointer(T* p) : object(p) {}
    ~NiPointer() {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }
    operator T*() const { return object; }
};

struct ObjectRefHandle {
    uint32_t handle;
};

extern ObjectRefHandle DAT_1458dfdbc;
extern const BGSKeyword* DAT_1458dffb0;

extern bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& outRef);
extern BGSLocation* FUN_14040eff0(TESObjectREFR* ref);
extern BGSLocation* FUN_14037f0b0(BGSLocation* loc, const BGSKeyword* keyword);

static inline NiPointer<TESObjectREFR> GetWorkshopRef() {
    TESObjectREFR* ptr = 0;
    FUN_14000ab60(DAT_1458dfdbc, ptr);
    return NiPointer<TESObjectREFR>(ptr);
}

namespace Workshop {
    const BGSLocation* FindLocation();
}

// src: PC_PDB_2019 0x140208430
const BGSLocation* Workshop::FindLocation()
{
    NiPointer<TESObjectREFR> ref = GetWorkshopRef(); if (ref && FUN_14040eff0(ref)) { return FUN_14037f0b0(FUN_14040eff0(ref), DAT_1458dffb0); } return 0;
}
}   // namespace f4m_140208430

// @f4 0x1402084c0
namespace f4m_1402084c0 {
class ActorValueInfo;
class BGSKeyword;
class BGSLocation;
class BGSLocationRefType;
class ExtraDataList;
class HandleManager;
class TESObjectREFR;
class ActorValue {
public:
  char entries[0x340];
  ActorValueInfo *powerGenerated, *powerRadiation, *powerRequired;
};
class TESBoundObject {
public:
  char header[0x1a];
  unsigned char cFormType;
};
extern unsigned DAT_1438cce04;
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(unsigned v = DAT_1438cce04) : value(v) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class HandleRef {
public:
  virtual ~HandleRef();
  virtual void DeleteThis() throw();
  long count;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&count);
    if (!(remaining & 1023))
      DeleteThis();
  }
};
class KeywordBase {
public:
  virtual ~KeywordBase();
  virtual bool HasKeyword(BGSKeyword *, void *) const throw();
};
class ValueOwner {
public:
  virtual ~ValueOwner();
  virtual float GetValue(ActorValueInfo *) const throw();
  virtual void Other();
  virtual float GetBaseValue(ActorValueInfo *) const throw();
};
class TESForm {
public:
  virtual ~TESForm();
  char formFields[0x12];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public HandleRef {
public:
  struct Methods {
    void *beforeDisable[0xb0];
    void (*Disable)(TESObjectREFR *);
    void *beforeDead[15];
    bool (*IsDead)(TESObjectREFR *, bool);
  };
  Methods *MethodsTable() { return *reinterpret_cast<Methods **>(this); }
  char animation[0x50 - 0x30];
  KeywordBase keywords;
  ValueOwner values;
  char reference[0xe0 - 0x60];
  TESBoundObject *baseObject;
  char loaded[0x18];
  ExtraDataList *spExtraList;
  float GetValue(ActorValueInfo *v) const { return values.GetValue(v); }
  float GetBaseValue(ActorValueInfo *v) const { return values.GetBaseValue(v); }
  Handle GetHandle() throw();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *p;
  NiPointer() : p(0) {}
  NiPointer(T *ref) : p(ref) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  NiPointer(const NiPointer &other) : p(other.p) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  void Set(T *v) {
    T *old = p;
    if (old != v) {
      if (v)
        _InterlockedIncrement(&v->count);
      p = v;
      if (old)
        old->Release();
    }
  }
  ~NiPointer() {
    if (p)
      p->Release();
  }
};
struct HandleEntry {
  unsigned state;
  HandleRef *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.p->count) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.p != 0;
  }
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.p->count) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.p != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    HandleInterface;
template <class I>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};
typedef BSPointerHandleSmartPointer<
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>
    RefrPtr;
template <class T, class V> struct BSTTuple {
  T first;
  V second;
};
typedef BSTTuple<TESBoundObject *, unsigned> Reward;
struct INSTANCE_FILTER;
class ExtraPtr {
public:
  ExtraDataList *p;
  ExtraPtr() : p(0) {}
  ExtraPtr(const ExtraPtr &v) : p(v.p) {}
};
extern Handle DAT_1458dfdbc;
extern BGSKeyword *DAT_1458dffe8, *DAT_1458dff40, *DAT_1458dfde8;
extern const char *DAT_1436dc098;
extern void FUN_1403fbb00(TESObjectREFR *, TESBoundObject *, ExtraPtr, unsigned,
                          TESObjectREFR *, const INSTANCE_FILTER *,
                          const TESObjectREFR *) throw();
extern void FUN_14008cb10(ExtraDataList *, Handle) throw();
extern BSSimpleList<Handle> *FUN_14008cc40(ExtraDataList *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
extern class TESObjectREFR *FUN_140481000(TESObjectREFR const *self,
                                          class BGSKeyword *apKeyword) throw();
extern bool FUN_1401eecf0(class TESObjectREFR const *apItem) throw();
extern bool FUN_1401fb180(class TESObjectREFR const *apItem) throw();
extern int FUN_1403fb4e0(TESObjectREFR const *self, bool abPlayableCount,
                         bool abEquippedCount) throw();
extern class Actor *FUN_1401fb0f0(class TESObjectREFR *apItem) throw();
extern void FUN_14008cc70(ExtraDataList *self) throw();
extern void FUN_1403fe6d0(TESObjectREFR *self,
                          class TESObjectREFR *apOtherContainer,
                          int aeReason) throw();
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning) throw();
extern void *FUN_14022a200() throw();
extern void FUN_1402469c0(void *self, void *arEvent) throw();
extern void FUN_140207eb0(void *arContext, void *arspRefr,
                          bool aRemovingAttachedWire) throw();
extern bool FUN_1401f3c00() throw();
extern void FUN_141b114b0(BSScrapArrayAllocator *self) throw();
extern void FUN_140212fb0(class TESObjectREFR &arRef) throw();
extern class TESObjectREFR *FUN_14008dc80(ExtraDataList const *self,
                                          class BGSKeyword *apKeyword,
                                          bool abWarn) throw();
extern void FUN_140481020(TESObjectREFR *self, class TESObjectREFR *apRef,
                          class BGSKeyword *apKeyword) throw();
extern class BGSLocationRefType *
FUN_140480c40(TESObjectREFR const *self) throw();
extern class BGSLocation *FUN_14040eff0(TESObjectREFR const *self) throw();
extern void FUN_140380450(BGSLocation *self, class TESObjectREFR *apRef,
                          class BGSLocationRefType *apLRT) throw();
extern bool FUN_1403f4070(TESObjectREFR const *self) throw();
extern class ActorValue &FUN_14006b1f0() throw();
extern void FUN_1401f6170(class TESObjectREFR const &arWorkshop) throw();
extern void FUN_1401f5d40(class TESObjectREFR &arWorkshop) throw();
extern void FUN_140205250(class TESObjectREFR &arObject) throw();
extern void *FUN_140229ee0() throw();
extern void FUN_140245ac0(void *self, void *arEvent) throw();
extern void FUN_140207a30(class TESObjectREFR *apRefr) throw();
extern void FUN_1401e82a0(bool abClearTargets) throw();
extern void FUN_1401f5900() throw();
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *p;
    Iterator(T *v) : p(v) {}
    T &operator*() const { return *p; }
    bool operator!=(const Iterator &v) const { return p != v.p; }
    void operator++() { ++p; }
  };
  Iterator begin() { return !size ? 0 : static_cast<T *>(data); }
  Iterator end() { return !size ? 0 : static_cast<T *>(data) + size; }
};
typedef BSTArray<Reward, BSTArrayHeapAllocator> Rewards;
class ScrapRewards : public BSTArray<Reward, BSScrapArrayAllocator> {
public:
  ScrapRewards() { FUN_141b10d00(this); }
  ~ScrapRewards() {
    if (data) {
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct CollectRewards {
  ScrapRewards &rewards;
};
extern void FUN_1402280c0(TESObjectREFR *, unsigned, CollectRewards &) throw();
static inline float GetRequiredPower(TESObjectREFR *ref) {
  return ref->GetValue(FUN_14006b1f0().powerRequired);
}
static inline float GetRadiatedPower(TESObjectREFR *ref) {
  return ref->GetBaseValue(FUN_14006b1f0().powerRadiation);
}
static inline float GetGeneratedPower(TESObjectREFR *ref) {
  return ref->GetBaseValue(FUN_14006b1f0().powerGenerated);
}
namespace Workshop {
struct ContextData;
struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> workshop, item;
  ItemDestroyedEvent(TESObjectREFR *w, TESObjectREFR *i)
      : workshop(w), item(i) {}
};
struct ItemScrappedEvent {};
// src: PC_PDB_2019 0x1402084c0
void ScrapReference(const ContextData &arContext, RefrPtr &arspScrapRef,
                    Rewards *apRewardsA) {
  NiPointer<TESObjectREFR> spworkshop;
  HandleInterface::GetSmartPointer(DAT_1458dfdbc, spworkshop);
  NiPointer<TESObjectREFR> spworkshopContainer;

  if (spworkshop.p) {
    if (spworkshop.p->baseObject->cFormType == 0x1f) {
      HandleInterface::GetSmartPointer(spworkshop.p->GetHandle(),
                                       spworkshopContainer);
    } else {
      TESObjectREFR *linked = FUN_140481000(spworkshop.p, DAT_1458dffe8);
      spworkshopContainer.Set(linked);
    }
    if (spworkshopContainer.p &&
        (FUN_1401eecf0(arspScrapRef.p) || FUN_1401fb180(arspScrapRef.p) ||
         arspScrapRef.p->baseObject->cFormType == 0x1f) &&
        FUN_1403fb4e0(arspScrapRef.p, true, false)) {
      TESObjectREFR *item = arspScrapRef.p;
      Actor *ash = FUN_1401fb0f0(item);
      if (ash)
        item = ash;
      BSSimpleList<Handle> *list = FUN_14008cc40(item->spExtraList);
      if (list) {
        auto node = list;
        while (node && (node->m_pkNext || node->m_item.value)) {
          NiPointer<TESObjectREFR> spdropref;
          HandleInterface::GetSmartPointer(
              static_cast<const Handle &>(node->m_item), spdropref);
          if (spdropref.p)
            FUN_14008cb10(spdropref.p->spExtraList, Handle());
          node = node->m_pkNext;
        }
        FUN_14008cc70(item->spExtraList);
      }
      FUN_1403fe6d0(item, spworkshopContainer.p, 0);
      if (DAT_1436dc098 && *DAT_1436dc098)
        FUN_140ae1e90(DAT_1436dc098, 0, true, true);
    }
  }
  arspScrapRef.p->MethodsTable()->Disable(arspScrapRef.p);
  ItemScrappedEvent scrapped;
  FUN_1402469c0(FUN_14022a200(), &scrapped);
  FUN_140207eb0((void *)&arContext, &arspScrapRef, false);
  if (spworkshopContainer.p) {
    if (!FUN_1401f3c00()) {
      if (apRewardsA) {
        for (const auto &entry : *apRewardsA)
          FUN_1403fbb00(spworkshopContainer.p, entry.first, ExtraPtr(),
                        entry.second, 0, 0, 0);
      } else {
        ScrapRewards rewardsA;
        TESObjectREFR *item = arspScrapRef.p;
        if (!FUN_1401f3c00()) {
          CollectRewards collect = {rewardsA};
          FUN_1402280c0(item, 0, collect);
        }
        for (const auto &entry : rewardsA)
          FUN_1403fbb00(spworkshopContainer.p, entry.first, ExtraPtr(),
                        entry.second, 0, 0, 0);
      }
    }
    FUN_140212fb0(*arspScrapRef.p);
  }
  TESObjectREFR *item = arspScrapRef.p;
  Actor *actor = item->cFormType == 0x41 ? static_cast<Actor *>(item) : 0;
  bool canUnlink = true;
  if (actor)
    canUnlink = !item->MethodsTable()->IsDead(item, true);
  if (canUnlink) {
    TESObjectREFR *linked =
        FUN_14008dc80(item->spExtraList, DAT_1458dff40, true);
    if (linked && DAT_1458dfde8 &&
        linked->keywords.HasKeyword(DAT_1458dfde8, 0)) {
      item = arspScrapRef.p;
      FUN_140481020(item, 0, DAT_1458dff40);
      if (spworkshop.p && FUN_140480c40(item))
        FUN_140380450(FUN_14040eff0(spworkshop.p), item, 0);
    }
  }
  if (spworkshop.p &&
      (FUN_1403f4070(arspScrapRef.p) || GetRequiredPower(arspScrapRef.p) > 0 ||
       GetRadiatedPower(arspScrapRef.p) > 0 ||
       GetGeneratedPower(arspScrapRef.p) > 0)) {
    FUN_1401f6170(*spworkshop.p);
    FUN_1401f5d40(*spworkshop.p);
  }
  FUN_140205250(*arspScrapRef.p);
  {
    ItemDestroyedEvent event(spworkshop.p, arspScrapRef.p);
    FUN_140245ac0(FUN_140229ee0(), &event);
  }
  FUN_140207a30(arspScrapRef.p);
  FUN_1401e82a0(true);
  FUN_1401f5900();
}
} // namespace Workshop
}   // namespace f4m_1402084c0

// @f4 0x140208ab0
namespace f4m_140208ab0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140208ab0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140208ab0SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::SetAngleOnReferenceX)
    void SetAngleOnReferenceX(float afAngle);
    // src: f4decomp_symbols.json (TESObjectREFR::SetAngleOnReferenceY)
    void SetAngleOnReferenceY(float afAngle);

    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140208ab0Array<void*> actorValueSinks;
    Unknown140208ab0Array<void*> actorValuePendingRegisters;
    Unknown140208ab0Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140208ab0SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Whether workshop items are dropped instead of placed.
extern bool DAT_1458df5df;

// The workshop item being placed.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458df96c;

namespace Workshop {
void ToggleDropMode();
}

// Switches drop mode and levels the item being placed.
// src: PC_PDB_2019 0x140208ab0
void Workshop::ToggleDropMode()
{
    DAT_1458df5df = !DAT_1458df5df;
    NiPointer<TESObjectREFR> spworkshopItem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, spworkshopItem);
    if (spworkshopItem) {
        spworkshopItem->SetAngleOnReferenceX(0.0f);
        spworkshopItem->SetAngleOnReferenceY(0.0f);
    }
}
}   // namespace f4m_140208ab0

// @f4 0x140208b30
namespace f4m_140208b30 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle { public: uint32_t m_uiHandleValue; };

template <class T, class U>
class BSPointerHandle { public: U m_Handle; };

class HandleManager;

struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR
{
public:
    char pad000[0x20];
    HandleRefObject handleRef;              // 0x20
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            HandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct GridCell;
struct TESObjectCELL
{
    char pad000[0x40];
    uint16_t sCellFlags;        // 0x40
    uint16_t sCellGameFlags;
    uint8_t cCellState;         // 0x44
};

struct GridCell { TESObjectCELL* pCell; };

class GridCellArray
{
public:
    GridCell* Get(uint32_t x, uint32_t y) const;
    char pad[0x10];
    uint32_t length;            // 0x10
};

struct TES
{
    char pad[0x18];
    GridCellArray* gridCells;   // 0x18
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdb8;
extern TES* DAT_145aa4288;

struct HighlightConnectionsFunc_140208b30
{
    NiPointer<TESObjectREFR>* sproot;
};

void FUN_140227de0(TESObjectCELL* cell, HighlightConnectionsFunc_140208b30* func);

namespace Workshop { void HighlightPowerConnections(TESObjectCELL* apCell); }

// src: PC_PDB_2019 0x140208b30
void Workshop::HighlightPowerConnections(TESObjectCELL* apCell)
{
    NiPointer<TESObjectREFR> sproot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdb8, sproot);
    HighlightConnectionsFunc_140208b30 highlightConnectionsFunc = { &sproot };
    if (apCell && (apCell->sCellFlags & 1))
    {
        FUN_140227de0(apCell, &highlightConnectionsFunc);
    }
    else
    {
        GridCellArray* grid = DAT_145aa4288->gridCells;
        for (uint32_t x = 0; x < grid->length; ++x)
        {
            for (uint32_t y = 0; y < grid->length; ++y)
            {
                TESObjectCELL* cell = grid->Get(x, y)->pCell;
                if (cell && cell->cCellState == 8)
                    FUN_140227de0(cell, &highlightConnectionsFunc);
            }
        }
    }
}
}   // namespace f4m_140208b30
