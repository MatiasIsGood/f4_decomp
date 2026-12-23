#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "Workshop_PlacementItemData.h"
#include "NiTransform.h"
#include "BSSpinLock.h"
#include <float.h>
#include "BSScrapArray.h"
#include "Actor.h"
#include "NiPointer.h"
#include "ActorValue.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"

class BGSLocationRefType;
class HandleManager;
class TESBoundObject : public TESForm {};
class Projectile;
// The primary reference table calls Get3D at slot 140 and IsProjectile at slot 181.
class NiAVObject;
struct ReferenceMethods {
  void *referenceMethods[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *otherMethods[40];
  const Projectile *(*IsProjectile)(const TESObjectREFR *);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class M> class BSPointerHandleManagerInterface;
template <class I> class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    RefrPtr;
// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// GetHandle receives the return buffer after the object and returns its address.
extern ObjectRefHandle &FUN_140411410(TESObjectREFR *self, ObjectRefHandle &result);
extern ObjectRefHandle DAT_1458dfdbc;
extern BGSKeyword *DAT_1458dffe8, *DAT_1458dff40;
extern bool DAT_1458df615;
extern const char *DAT_1436dc098, *DAT_1436dc0b0;
extern bool FUN_14014f2a0(class TESForm const *apForm);
extern bool FUN_1403f4070(TESObjectREFR const *self);
extern class BSExtraData *FUN_140045ee0(TESObjectREFR const *self, unsigned char aType);
extern void FUN_1401f7d20(Workshop::ExtraData *self, class TESObjectREFR const &arRefr);
extern void FUN_1412be320(char const *apSoundNameA);
namespace Workshop {
void FinishDestroyItem(const Workshop::ContextData &arContext, RefrPtr &arspRefr,
                       bool aRemovingAttachedWire);
}
extern class TESObjectREFR *FUN_140481000(TESObjectREFR const *self, class BGSKeyword *apKeyword);
extern int FUN_1403fb4e0(TESObjectREFR const *self, bool abPlayableCount, bool abEquippedCount);
extern bool FUN_1401eecf0(class TESObjectREFR const *apItem);
enum ITEM_REMOVE_REASON : int;
extern void FUN_1403fe6d0(TESObjectREFR *self, class TESObjectREFR *apOtherContainer,
                          ITEM_REMOVE_REASON aeReason);
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA, bool abThrottle,
                          bool abWarning);
extern void FUN_1401f5900();
extern short FUN_14008b350(ExtraDataList const *self);
extern void FUN_1403f9380(TESObjectREFR *self, class TESObjectREFR *apObject, int aiNumber);
extern bool FUN_1401f2e00(class TESObjectREFR const &arRefr);
extern void FUN_140481020(TESObjectREFR *self, class TESObjectREFR *apRef, class BGSKeyword *apKeyword);
extern class BGSLocationRefType *FUN_140480c40(TESObjectREFR const *self);
extern class BGSLocation *FUN_14040eff0(TESObjectREFR const *self);
extern void FUN_140380450(BGSLocation *self, class TESObjectREFR *apRef,
                          class BGSLocationRefType *apLRT);
extern class ActorValue &FUN_14006b1f0();
extern bool FUN_140201250(class TESObjectREFR const &arRefr);
extern bool FUN_140201210(class TESObjectREFR const &arRefr);
extern void FUN_1401f6170(class TESObjectREFR const &arWorkshop);
extern void FUN_1401f5d40(class TESObjectREFR &arWorkshop);
namespace Workshop {
struct ItemDestroyedEvent;
}
extern BSTEventSource<Workshop::ItemDestroyedEvent> &FUN_140229ee0();
extern void FUN_140245ac0(BSTEventSource<Workshop::ItemDestroyedEvent> *self,
                          const Workshop::ItemDestroyedEvent &arEvent);
extern void FUN_140205250(class TESObjectREFR &arObject);
extern void FUN_140207a30(class TESObjectREFR *apRefr);

static inline float GetRequiredPower(TESObjectREFR *ref) {
  ActorValue &av = FUN_14006b1f0();
  return ref->GetBaseActorValue(*av.pPOWER_REQUIRED);
}
namespace Workshop {

struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> spWorkshop, spObjectDestroyed;
  ItemDestroyedEvent(TESObjectREFR *workshop, TESObjectREFR *item)
      : spWorkshop(workshop), spObjectDestroyed(item) {}
};
// @f4-second-body 0x140207b10
void DestroyItem(const ContextData &arContext, RefrPtr &arspRefr, bool aPreExisting,
                 bool aRemovingAttachedWire, bool aBatch) {
  TESObjectREFR *ref = arspRefr;
  if (!ref)
    return;
  const bool notProjectile = !(*reinterpret_cast<ReferenceMethods **>(ref))->IsProjectile(ref);
  const bool canStore = FUN_14014f2a0(ref->data.pObjectReference) && notProjectile;
  NiPointer<TESObjectREFR> spworkshop;
  FUN_14000ab60(DAT_1458dfdbc, spworkshop);
  const bool spline = FUN_1403f4070(arspRefr);
  if (aPreExisting && !canStore && !spline && spworkshop) {
    BSExtraData *data = FUN_140045ee0(spworkshop, 191);
    if (data) {
      DAT_1458df615 = true;
      FUN_1401f7d20(static_cast<ExtraData *>(data), *arspRefr);
      if (!aBatch)
        FUN_1412be320("UIWorkshopModeItemStore");
    }
  }
  FinishDestroyItem(arContext, arspRefr, aRemovingAttachedWire);
  NiPointer<TESObjectREFR> spworkshopContainer;
  if (spworkshop) {
    if (spworkshop->data.pObjectReference->cFormType == 31) {
      ObjectRefHandle handle;
      FUN_14000ac90(FUN_140411410(spworkshop, handle), spworkshopContainer);
    } else
      spworkshopContainer = FUN_140481000(spworkshop, DAT_1458dffe8);
    if (spworkshopContainer) {
      Actor *actor = arspRefr->cFormType == 65 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(arspRefr)) : nullptr;
      if (aPreExisting) {
        if (FUN_1403fb4e0(arspRefr, true, false) > 0 &&
            (!actor || FUN_1401eecf0(arspRefr))) {
          FUN_1403fe6d0(arspRefr, spworkshopContainer,
                        static_cast<ITEM_REMOVE_REASON>(0));
          if (!aBatch && DAT_1436dc098 && *DAT_1436dc098)
            FUN_140ae1e90(DAT_1436dc098, 0, true, true);
          FUN_1401f5900();
        } else if (canStore) {
          ExtraDataList *extra = arspRefr->spExtraList.pPtr;
          const short count = FUN_14008b350(extra);
          FUN_1403f9380(spworkshop, arspRefr, count);
          if (!aBatch && DAT_1436dc0b0 && *DAT_1436dc0b0)
            FUN_140ae1e90(DAT_1436dc0b0, 0, true, true);
          FUN_1401f5900();
        }
      }
    }
  }
  if (FUN_1401f2e00(*arspRefr)) {
    TESObjectREFR *item = arspRefr;
    FUN_140481020(item, 0, DAT_1458dff40);
    if (spworkshop && FUN_140480c40(item))
      FUN_140380450(FUN_14040eff0(spworkshop), item, 0);
  }
  if (aPreExisting) {
    if (spworkshop &&
        (FUN_1403f4070(arspRefr) || GetRequiredPower(arspRefr) > 0 ||
         FUN_140201250(*arspRefr) || FUN_140201210(*arspRefr))) {
      FUN_1401f6170(*spworkshop);
      FUN_1401f5d40(*spworkshop);
    }
    {
      ItemDestroyedEvent event(spworkshop, arspRefr);
      FUN_140245ac0(&FUN_140229ee0(), event);
    }
    FUN_140205250(*arspRefr);
  }
  FUN_140207a30(arspRefr);
}
} // namespace Workshop

extern void FUN_14040c060(TESObjectREFR *, const NiPoint3 &);
extern bool FUN_1403f8980(TESObjectREFR *);
extern void FUN_1401547a0(TESForm *, unsigned short, bool);
class hknpBSWorld;
class BaseExtraList;
class BGSKeyword : public TESForm {};
struct LOADED_REF_DATA {
  void *HandleList;
  NiPointer<NiAVObject> m_spData3D;
  class TESWaterForm *pCurrentWaterType;
  float fRelevantWaterHeight, fCachedRadius;
  unsigned short iFlags;
  short iUnderwaterCount;
  bool QActive() const { return (iFlags & 1) != 0; }
};
static inline bool Is3DActive(const TESObjectREFR &ref) {
  if (ref.pLoadedData)
    return ref.pLoadedData->QActive();
  return false;
}
struct KeywordMethods {
  void *destructor;
  bool (*HasKeyword)(IKeywordFormBase *, BGSKeyword *, void *);
};
// The keyword interface takes its owner and two arguments at slot one.
static inline bool HasKeyword(IKeywordFormBase *owner, BGSKeyword *keyword) {
  return (*reinterpret_cast<KeywordMethods **>(owner))->HasKeyword(owner, keyword, 0);
}
extern unsigned DAT_1438cce04;

extern BSExtraData *FUN_140080680(BaseExtraList const *self, unsigned char acType);

struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &r) : lock(&r) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class BaseExtraList {
public:
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
};
class ExtraDataList {
public:
  unsigned int uiRefCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  __forceinline BSExtraData *Get(unsigned char type) {
    ReadGuard read(ExtraRWLock);
    return FUN_140080680(&ExtraData, type);
  }
};

class hkTaskQueue;
class bhkIWorldStepListener;
class hkbnpPhysicsInterface;
class bhkWorld : public NiRefObject {
public:
  hkRefPtr<hkTaskQueue> spTaskQueue;
  BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> StepListenerA;
  hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
  BSReadWriteLock CharProxyManagerLock, CharRigidBodyManagerLock, StepListenerALock;
  hkVector4f Origin;
  hkRefPtr<hknpBSWorld> spWorldNP;
};

extern bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);
extern TESObjectREFR *FUN_14008e480(ExtraDataList *self, BGSKeyword *apKeyword,
                                    TESObjectREFR *apFindAfter);
extern void FUN_140d241c0(const ObjectRefHandle &ahRef);
extern bool FUN_141d70d60(NiAVObject *apObject, bool abRecurse, bool abForce);
extern void FUN_140200f50(TESObjectREFR &arSpline);
extern void FUN_140218320(TESObjectREFR &arItem);

extern ObjectRefHandle DAT_1458dfdac;
extern ObjectRefHandle DAT_1458dfdb4;
extern ObjectRefHandle DAT_1458dfdb8;
extern unsigned DAT_1458df5f4;
extern unsigned DAT_1458df5fc;
extern unsigned DAT_1458df600;
extern BGSKeyword *DAT_1458df8e0;
extern BGSKeyword *DAT_1458df790;
extern TESForm *DAT_1458df6b0;

__forceinline bool IsPowerRelated(TESObjectREFR &arRefr) {
  ActorValueInfo &rInfo = *FUN_14006b1f0().pWORKSHOP_POWER_CONNECTION;
  return arRefr.GetActorValue(rInfo) != 0.0f || HasKeyword(&arRefr, DAT_1458df8e0);
}

__forceinline void RemoveLinkedChild(TESObjectREFR &arRefr) {
  BGSKeyword *pKeyword =
      DAT_1458df6b0 && DAT_1458df6b0->cFormType == 4 ? static_cast<BGSKeyword *>(DAT_1458df6b0) : 0;
  if (pKeyword) {
    TESObjectREFR *pchild = FUN_14008e480(arRefr.spExtraList.pPtr, pKeyword, 0);
    if (pchild) {
      FUN_140481020(pchild, 0, pKeyword);
      ObjectRefHandle hchild;
      FUN_140d241c0(FUN_140411410(pchild, hchild));
    }
  }
}

extern void FUN_1401f69c0(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void FUN_1401f7440(Workshop::ExtraData *self, TESObjectREFR &arRefr0, TESObjectREFR &arRefr1,
                          TESObjectREFR *apConnectionRefr, bool abUpdatePowerOnRemoval);
extern void FUN_1402013c0(bool abEnable, Workshop::ContextData const &arContext);
struct SplineLinks {
  ObjectRefHandle &endpoint1;
  unsigned &linkType1;
  ObjectRefHandle &endpoint2;
  unsigned &linkType2;
};
// The visitor holds both handles and both link types by reference.
extern void FUN_140227a60(ExtraDataList *, SplineLinks &);

__forceinline void GatherSplineLinks(ExtraDataList *apList, ObjectRefHandle &arEndpoint1,
                                     unsigned &arLinkType1, ObjectRefHandle &arEndpoint2,
                                     unsigned &arLinkType2) {
  SplineLinks gatherWiresFunc = {arEndpoint1, arLinkType1, arEndpoint2, arLinkType2};
  FUN_140227a60(apList, gatherWiresFunc);
}
template <class T> class ArrayIterator {
  T *current;

public:
  ArrayIterator(T *p) : current(p) {}
  ArrayIterator(const ArrayIterator &rhs) : current(rhs.current) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
};
namespace SplineUtils {
class GatherDirectlyConnectedSplines : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~GatherDirectlyConnectedSplines() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  bool empty() const { return size == 0; }
  ArrayIterator<ObjectRefHandle> begin() const {
    return empty() ? 0 : static_cast<ObjectRefHandle *>(data);
  }
  ArrayIterator<ObjectRefHandle> end() const {
    return empty() ? 0 : static_cast<ObjectRefHandle *>(data) + size;
  }
};
} // namespace SplineUtils
// The iterator reads the connected handles from the visitor after the call.
extern void FUN_140227500(ExtraDataList *self, SplineUtils::GatherDirectlyConnectedSplines &arFunc);

struct ContextPowerLinks {
  const Workshop::ContextData *&context;
  unsigned &count;
};
// The power link callback receives the keyword after its capture record.
extern void FUN_140226520(ExtraDataList *self, ContextPowerLinks &arFunc, BGSKeyword *apKeyword);
__forceinline void NotifyPowerLinks(const Workshop::ContextData &arContext, TESObjectREFR *apRefr,
                                    BGSKeyword *apKeyword) {
  const Workshop::ContextData *pContext = &arContext;
  __declspec(align(8)) unsigned uiCount = 0;
  if (apRefr && apKeyword) {
    ContextPowerLinks powerLinks = {pContext, uiCount};
    FUN_140226520(apRefr->spExtraList.pPtr, powerLinks, apKeyword);
  }
}
struct AabbVisitor {
  hkAabb &aabb;
};
// The visitor writes the bounds through its only captured reference.
extern void FUN_14022b520(NiAVObject *apObject, AabbVisitor &arVisit);
// The world held by the physics wrapper is passed directly as the base world.
extern void FUN_1414c0960(hknpBSWorld *self, hkAabb const &aabb);
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) : world(w), mode(access) {
    if (!DAT_146a8d539) {
      if (world) {
        if (mode == Write)
          FUN_141d6d890(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

namespace Workshop {
// @f4-second-body 0x140207eb0
void FinishDestroyItem(const ContextData &arContext, RefrPtr &arspRefr,
                                 bool aRemovingAttachedWire) {
  if (arspRefr) {
    NiPointer<TESObjectREFR> spworkshop;
    FUN_14000ab60(DAT_1458dfdbc, spworkshop);
    ExtraData *pWorkshopExtra =
        spworkshop ? reinterpret_cast<ExtraData *>(spworkshop->spExtraList.pPtr->Get(0xbf))
                             : 0;
    bool bSpline = FUN_1403f4070(arspRefr);
    if ((*reinterpret_cast<ReferenceMethods **>(arspRefr.operator->()))->Get3D(arspRefr) &&
        arspRefr->pParentCell && FUN_1401f2e00(*arspRefr) && pWorkshopExtra && !bSpline) {
      FUN_1401f69c0(pWorkshopExtra, *arspRefr);
    } else if (bSpline) {
      NiPointer<TESObjectREFR> spwire;
      FUN_14000ab60(DAT_1458dfdac, spwire);
      if (spwire) {
        ObjectRefHandle invalid;
        invalid.iBits = DAT_1438cce04;
        DAT_1458df5f4 = 0;
        DAT_1458df600 = 0;
        DAT_1458df5fc = 0;
        DAT_1458dfdac = invalid;
        DAT_1458dfdb8 = invalid;
        DAT_1458dfdb4 = invalid;
        FUN_1402013c0(false, arContext);
      }
      if (!aRemovingAttachedWire) {
        unsigned linkType1 = 0;
        unsigned linkType2 = 0;
        ObjectRefHandle hendpoint2;
        ObjectRefHandle hendpoint1;
        hendpoint2.iBits = DAT_1438cce04;
        hendpoint1.iBits = DAT_1438cce04;
        GatherSplineLinks(arspRefr->spExtraList.pPtr, hendpoint1, linkType1, hendpoint2, linkType2);
        FUN_140200f50(*arspRefr);
        NiPointer<TESObjectREFR> spendPoint1;
        FUN_14000ab60(hendpoint1, spendPoint1);
        NiPointer<TESObjectREFR> spendPoint2;
        FUN_14000ab60(hendpoint2, spendPoint2);
        if (pWorkshopExtra && spendPoint1 && spendPoint2)
          FUN_1401f7440(pWorkshopExtra, *spendPoint1, *spendPoint2,
                        arspRefr, true);
      } else {
        FUN_140200f50(*arspRefr);
      }
      FUN_141d70d60(
          (*reinterpret_cast<ReferenceMethods **>(arspRefr.operator->()))->Get3D(arspRefr), true,
          true);
    }
    if (IsPowerRelated(*arspRefr)) {
      SplineUtils::GatherDirectlyConnectedSplines handles;
      FUN_140227500(arspRefr->spExtraList.pPtr, handles);
      ArrayIterator<ObjectRefHandle> it = handles.begin();
      ArrayIterator<ObjectRefHandle> *pIt = &it;
      for (ArrayIterator<ObjectRefHandle> itEnd = handles.end(); *pIt != itEnd; ++*pIt) {
        ObjectRefHandle hspline = **pIt;
        RefrPtr spspline;
        FUN_14000ab60(hspline, spspline);
        if (spspline)
          Workshop::DestroyItem(arContext, spspline, true, true, true);
      }
    }
    FUN_140218320(*arspRefr);
    if (DAT_1458df790)
      FUN_140481020(arspRefr, 0, DAT_1458df790);
    NotifyPowerLinks(arContext, arspRefr, DAT_1458df790);
    RemoveLinkedChild(*arspRefr);
    TESObjectCELL *pCell;
    if (Is3DActive(*arspRefr) && (pCell = arspRefr->pParentCell) != 0) {
      bhkWorld *pbhkWorld = FUN_1403b49a0(pCell);
      if (pbhkWorld && pbhkWorld->spWorldNP.val()) {
        hknpBSWorld *pWorld = pbhkWorld->spWorldNP.val();
        WorldLock lock(pWorld);
        hkAabb refrAabb;
        AabbVisitor visit = {refrAabb};
        FUN_14022b520(
            (*reinterpret_cast<ReferenceMethods **>(arspRefr.operator->()))->Get3D(arspRefr),
            visit);
        FUN_1414c0960(pWorld, refrAabb);
      }
    }
  }
}
} // namespace Workshop

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  T *p;
  BSTArrayIterator(T *a) : p(a) {}
  bool operator!=(const BSTArrayIterator &o) const { return p != o.p; }
  BSTArrayIterator &operator++() {
    ++p;
    return *this;
  }
  T &operator*() const { return *p; }
};

template <class T> struct ItemArray : BSTArray<T, BSTArrayHeapAllocator> {
  BSTArrayIterator<T> begin() {
    T *first = static_cast<T *>(this->data);
    if (!this->size)
      first = 0;
    return first;
  }
  BSTArrayIterator<T> end() {
    T *finish = nullptr;
    if (this->size)
      finish = static_cast<T *>(this->data) + this->size;
    return finish;
  }
  void clear() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
template <class T> struct ScopedArray : ItemArray<T> {
  ~ScopedArray() { this->clear(); }
};
namespace Workshop {
static inline ObjectRefHandle EmptyHandle() {
  ObjectRefHandle h;
  h.iBits = 0;
  return h;
}
inline PlacementItemData::PlacementItemData(TESObjectREFR &ref) : hPlacementItem(EmptyHandle()) {
  spRecenterPoint.pPtr = 0;
  Set(ref);
}
struct GroundInfo {
  ScopedArray<TESObjectREFR *> SupportingRefsA;
  NiPoint3 ForwardClampPosWS;
  TESObjectREFR *pSettledRef, *pCeilingRef;
  float GroundHeight, GroundHeightAtCenter, CeilingHeight, DepthSunk, BoundHeight, BoundMaxZ;
  unsigned SettledBody, CeilingBody;
  bool SinkValid, IsGround, Unsupported, Intersects;
  GroundInfo()
      : pSettledRef(0), pCeilingRef(0), GroundHeight(-FLT_MAX), GroundHeightAtCenter(-FLT_MAX),
        CeilingHeight(-FLT_MAX), DepthSunk(-FLT_MAX), BoundHeight(0), BoundMaxZ(0),
        SettledBody(0x7fffffff), CeilingBody(0x7fffffff), SinkValid(true), IsGround(false),
        Unsupported(false), Intersects(false) {}
};
} // namespace Workshop
extern BSSpinLock DAT_1458e0790;
extern ItemArray<ObjectRefHandle> DAT_1458e0798, DAT_1458df740;
extern const char *DAT_1436dc0c8;
namespace Workshop {
void GetGroundInfo(GroundInfo &, const PlacementItemData &, TESObjectREFR *, const NiTransform &,
                   const TESObjectREFR *, bool);
}
extern unsigned FUN_14021f080(BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> &,
                              const ObjectRefHandle &);
namespace Workshop {
bool ItemCanBeMoved(TESObjectREFR &);
}
extern bool FUN_1401ff400(const TESObjectREFR *);
namespace UIUtils {
void PlayMenuSound(const char *);
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool);
}
namespace Workshop {
// src: PC_PDB_2019 0x14020fc00
void DropUnsupportedItems(const ContextData &arContext) {
  BSAutoLock<BSSpinLock> guard(DAT_1458e0790);
  bool stored = false;
  for (ObjectRefHandle &h : DAT_1458e0798) {
    RefrPtr spitem;
    FUN_14000ab60(h, spitem);
    TESObjectREFR *item = spitem;
    if (!item)
      continue;
    PlacementItemData data(*item);
    if (!data.ForwardCast && !data.ClampUp && spitem->data.pObjectReference->cFormType != 0x29) {
      NiTransform itemTransform;
      itemTransform.m_fScale = 1.f;
      itemTransform.m_Translate = spitem->data.Location;
      itemTransform.m_Rotate.FromEulerAnglesZXY(spitem->data.Angle.z, 0, 0);
      itemTransform.m_fScale = 1;
      GroundInfo groundInfo;
      GetGroundInfo(groundInfo, data, item, itemTransform, item, true);
      NiPoint3 groundLoc = itemTransform.m_Translate;
      const float heightOnGround = groundInfo.GroundHeight;
      if (data.ClampUp) {
        if (groundLoc.z - data.ZOffset < heightOnGround)
          groundLoc.z = data.ZOffset + heightOnGround;
      } else if ((data.SinkDepth == 0 || !groundInfo.SinkValid) && heightOnGround > -FLT_MAX) {
        const float height = data.ZOffset + heightOnGround;
        if (!data.ForwardCast || groundLoc.z < height)
          groundLoc.z = height;
      }
      FUN_14040c060(item, groundLoc);
      ObjectRefHandle hitem;
      FUN_14021f080(DAT_1458df740, FUN_140411410(item, hitem));
      if (!FUN_1403f8980(item)) {
        FUN_1401547a0(item, 0x100, true);
        item->AddChange(0x2000);
      }
      if (groundInfo.pSettledRef) {
        ObjectRefHandle hparent;
        FUN_140411410(groundInfo.pSettledRef, hparent);
        RefrPtr parent;
        FUN_14000ab60(hparent, parent);
        TESObjectREFR *support = parent;
        if (support) {
          const bool isNonProjectile =
              (*reinterpret_cast<ReferenceMethods **>(support))->IsProjectile(support) == 0;
          if ((!FUN_14014f2a0(support->data.pObjectReference) || !isNonProjectile) &&
              ItemCanBeMoved(*support) && !FUN_1401ff400(item) && !FUN_1403f4070(item) && DAT_1458df790)
            FUN_140481020(item, support, DAT_1458df790);
        }
      } else if (DAT_1458df790)
        FUN_140481020(item, 0, DAT_1458df790);
    } else {
      if (DAT_1458df790)
        FUN_140481020(item, 0, DAT_1458df790);
      DestroyItem(arContext, spitem, true, false, true);
      stored = true;
    }
  }
  DAT_1458e0798.clear();
  if (stored) {
    UIUtils::PlayMenuSound("UIWorkshopModeItemStore");
    SendHUDMessage::ShowHUDMessage(DAT_1436dc0c8, 0, true, true);
  }
}
} // namespace Workshop
