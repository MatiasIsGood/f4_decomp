// src/f4staging/f4blk_140e40000_6_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e465d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e465d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSLocation;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void *GetSceneObject() const {
    struct Methods {
      void *earlier[140];
      void *(*Get3D)(const TESObjectREFR *);
    };
    return (*reinterpret_cast<const Methods *const *>(this))->Get3D(this);
  }
  BGSLocation *GetCurrentLocation() const;
  bool IsAttractionEnabled() const { return (sInGameFormFlags >> 5) & 1; }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

class BGSKeyword;
class BGSAttractionRule {
public:
  char form[0x20];
  struct {
    unsigned flags;
    float minDelay, maxDelay;
  } Data;
};
class AITimeStamp {
public:
  float fTimeStamp;
};
class BGSAttractionObject {
public:
  unsigned hOwner, hAttractionObject;
  BGSLocation *pLocation;
  unsigned uiValue;
  BGSAttractionObject(TESObjectREFR *, TESObjectREFR *, BGSLocation *,
                      unsigned);
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  void LockForWrite();
  void UnlockWrite();
  unsigned writer, lock;
};
struct HighProcessData {
  char highState[0x2e8];
  struct KnowledgeList : BSTArrayHeapAllocator, BSTArrayBase {
  } KnowledgeArray;
  BSReadWriteLock KnowledgeLock;
};
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  void UpdateDetection(Actor *apOwner);
  void UpdateDetection(Actor *apOwner, Actor *apTarget);
};
class ProcessLists {
public:
  char managerState[0x30];
  bool bRunDetection;
  char processFlags[15];
  struct HighActors : BSTArrayHeapAllocator, BSTArrayBase {
  } HighActorHandleArray;
};
struct AttractionObjectEntry {
  ObjectHandle handle;
  const BGSKeyword *keyword;
};
class AttractionObjects : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  AttractionObjects() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 32,
                   sizeof(AttractionObjectEntry));
  }
  ~AttractionObjects() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  AttractionObjectEntry &operator[](unsigned index) {
    return static_cast<AttractionObjectEntry *>(data)[index];
  }
};
class BGSLoadedReferenceCollection {
public:
  char collections[0x118];
  struct AttractionMap {
    void *table;
  };
  struct LockedCollection {
    BSReadWriteLock lock;
    void *collectionData;
    AttractionMap entries;
  } attractionObjects;
};
struct AttractionVisitor {
  Actor *&owner;
  AttractionObjects &objects;
  void Visit(BGSLoadedReferenceCollection::LockedCollection &collection);
};
struct ReferenceHandleVisitor {
  AttractionVisitor &visitor;
};
struct RemoveInvalidKnowledge {
  RemoveInvalidKnowledge() {}
};
struct NoOpPreviousValueFunctor {};
class BGSStoryEventManager;
struct AttractionDelayMap {
  char kernel[0x20];
  void *table;
};
extern ProcessLists *DAT_1458cee98;
extern Actor *DAT_1459d6fd0, *DAT_145aa4388;
extern BGSLoadedReferenceCollection *DAT_1459d64c8;
extern unsigned DAT_14374ab5c;
extern float DAT_145ac7a08;
extern AttractionDelayMap DAT_143794df8;
extern void FUN_140e67b40(const BGSLoadedReferenceCollection::AttractionMap *,
                          const ReferenceHandleVisitor &);
extern void FUN_140e66180(HighProcessData::KnowledgeList *,
                          const RemoveInvalidKnowledge &, bool);
extern unsigned FUN_141b12c80(unsigned);
extern float FUN_141b12e50(float, float);
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned FUN_1407ed840(BGSStoryEventManager *, unsigned, const void *);
extern BGSAttractionRule *FUN_140568f70(const BGSKeyword *);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern bool FUN_140e68550(AttractionDelayMap *, void *, unsigned,
                          const BGSKeyword *const &, const AITimeStamp &,
                          NoOpPreviousValueFunctor &);
extern void FUN_140e6d580(AttractionDelayMap *);

__forceinline void AttractionVisitor::Visit(
    BGSLoadedReferenceCollection::LockedCollection &collection) {
  BSReadWriteLock *lock = &collection.lock;
  lock->LockForRead();
  ReferenceHandleVisitor handles = {*this};
  FUN_140e67b40(&collection.entries, handles);
  if (lock)
    lock->UnlockRead();
}
// src: PC_PDB_2019 0x140e465d0
void AIProcess::UpdateDetection(Actor *apOwner) {
  if (!pHigh)
    return;
  if (DAT_1458cee98->bRunDetection && apOwner != DAT_1459d6fd0) {
    for (unsigned index = 0; index < DAT_1458cee98->HighActorHandleArray.size;
         ++index) {
      NiPointer<Actor> sptarget;
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          static_cast<const BSPointerHandle<Actor> *>(
              DAT_1458cee98->HighActorHandleArray.data)[index],
          sptarget);
      if (sptarget.pObject && sptarget.pObject != apOwner &&
          sptarget.pObject->GetSceneObject())
        UpdateDetection(apOwner, sptarget.pObject);
    }
    UpdateDetection(apOwner, DAT_145aa4388);
    if (apOwner->IsAttractionEnabled()) {
      AttractionObjects attractObjects;
      AttractionVisitor visitor = {apOwner, attractObjects};
      visitor.Visit(DAT_1459d64c8->attractionObjects);
      if (attractObjects.size) {
        AttractionObjectEntry &entry =
            attractObjects[FUN_141b12c80(attractObjects.size)];
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<
            TESObjectREFR, HandleManager>::GetSmartPointer(entry.handle, spref);
        if (spref.pObject) {
          BGSAttractionObject attractionevent(
              apOwner, spref.pObject, spref.pObject->GetCurrentLocation(), 0);
          FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab5c, &attractionevent);
          if (entry.keyword) {
            BGSAttractionRule *rule = FUN_140568f70(entry.keyword);
            if (rule) {
              AITimeStamp when = {
                  FUN_141b12e50(rule->Data.minDelay, rule->Data.maxDelay) +
                  DAT_145ac7a08};
              unsigned hash;
              FUN_141b10830(
                  hash, reinterpret_cast<unsigned __int64>(entry.keyword), 0);
              const unsigned hashValue = hash;
              NoOpPreviousValueFunctor previous;
              while (!FUN_140e68550(&DAT_143794df8, DAT_143794df8.table,
                                    hashValue, entry.keyword, when, previous))
                FUN_140e6d580(&DAT_143794df8);
            }
          }
        }
      }
    }
  }
  BSReadWriteLock *lock = &pHigh->KnowledgeLock;
  lock->LockForWrite();
  FUN_140e66180(&pHigh->KnowledgeArray, RemoveInvalidKnowledge(), false);
  if (lock)
    lock->UnlockWrite();
}
}   // namespace f4m_140e465d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
