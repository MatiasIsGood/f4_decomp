#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <limits>

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm {};
static inline bool IsDisabled(const TESObjectREFR &ref) {
  return ((ref.iFormFlags >> 11) & 1) != 0;
}
static inline bool IsDeleted(const TESObjectCELL &cell) {
  return ((cell.iFormFlags >> 4) & 1) != 0;
}
struct RADIO_DATA {
  float fRadioStation, fMinWeakSignalRange, fMaxWeakSignalRange;
  bool bIgnoreDistanceCheck;
};

struct RangeInfo {
  NiPoint3 transLoc, recLoc;
  void *pendingTask;
  unsigned transParent, rcvrParent;
  float distance, strength, recheckTime, effectiveDistance, effectiveStrength;
  bool effectiveInRange;
  unsigned char flags;
  bool inRange;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle,
                   NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

template <class T> struct RadioMap {
  struct Entry {
    ObjectRefHandle key;
    T *value;
    Entry *next;
  };
  struct Storage {
    unsigned flags, capacity, free, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    void Insert(const ObjectRefHandle &, T *const &);
  };
  void *policy;
  Storage storage;

  __forceinline Entry *Find(const ObjectRefHandle &key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key.iBits, 0);
    Entry *found = 0;
    if (storage.entries) {
      Entry *entry = &storage.entries[hash & (storage.capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != storage.sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const ObjectRefHandle &key, T *&result) const {
    Entry *found = Find(key);
    bool valid = found != 0;
    if (valid)
      result = found->value;
    return valid;
  }
};

static inline unsigned RadioHash(unsigned key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, key, 0);
  return hash;
}
typedef RadioMap<RangeInfo> RangeMap;
struct NoOpPreviousValueFunctor {};
extern bool FUN_140cd1bc0(RangeMap::Storage *, const ObjectRefHandle &,
                          RangeInfo *&);
extern RangeInfo *FUN_140cd01a0(void *);
extern char DAT_145a6d680;
extern bool FUN_140ccc570(RangeMap::Storage *, RangeMap::Entry *, unsigned,
                          const ObjectRefHandle &, RangeInfo *const &,
                          NoOpPreviousValueFunctor &);
extern void FUN_140cd3e60(RangeMap::Storage *);
template <>
__forceinline void
RadioMap<RangeInfo>::Storage::Insert(const ObjectRefHandle &ahTransRef,
                                     RangeInfo *const &apCurrRange) {
  unsigned hash = RadioHash(ahTransRef.iBits);
  NoOpPreviousValueFunctor previous;
  while (!FUN_140ccc570(this, entries, hash, ahTransRef, apCurrRange, previous))
    FUN_140cd3e60(this);
}
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *);
// The range object arrives as the first argument and the comparisons only read
// it.
// @f4-second-body 0x140cd26d0
bool FUN_140cd26d0(const RangeInfo *range, const NiPoint3 &arTransLoc,
                   const NiPoint3 &arRecLoc, unsigned auiTransParent,
                   unsigned auiRecParent) {
  return auiTransParent != range->transParent ||
         auiRecParent != range->rcvrParent || arTransLoc != range->transLoc ||
         arRecLoc != range->recLoc;
}
extern bool FUN_1403eb220(const TESObjectREFR *, const TESObjectREFR *, bool);
extern float FUN_14040f620(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool);
extern void FUN_140cc6560(const TESObjectREFR &, const TESObjectREFR &,
                          RangeInfo *);
extern const float DAT_143789578, DAT_143789560;
extern unsigned DAT_145a6be38;
extern const unsigned DAT_1437895a8;

struct RangeChange {
  RangeInfo *&range;
  const NiPoint3 &transLoc, &recLoc;
  unsigned &transParent, &rcvrParent;
  bool &dataChanged;
};
extern void FUN_140cc6ba0(const RangeChange *, float, float, float, float);
struct ReceiverData {
  RangeMap ranges;
  void *receiverState;
  ObjectRefHandle hReceiver;
  // Both incoming handle arguments point to writable handle words in the
  // caller.
  const RangeInfo &UpdateRangeInfo(ObjectRefHandle &, const RADIO_DATA &,
                                   ObjectRefHandle &, RangeInfo *);
};
extern bool FUN_140cc68b0(const ReceiverData *, const RADIO_DATA &,
                          RangeInfo *);
struct RepeaterData {
  void *policy;
  RangeMap::Storage ranges;
};
extern RadioMap<RepeaterData> DAT_143789660;

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  BSTArrayIterator(T *apCurrent) : pCurrent(apCurrent) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return pCurrent != other.pCurrent;
  }
  T *pCurrent;
};

struct RangeUpdates : BSScrapArrayAllocator, BSTArrayBase {
  explicit RangeUpdates(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(this);
    InitialReserve(alloc, count, sizeof(RangeInfo *));
  }
  ~RangeUpdates() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  BSTArrayIterator<RangeInfo *> begin() {
    RangeInfo **first;
    if (!size)
      first = 0;
    else
      first = static_cast<RangeInfo **>(data);
    return BSTArrayIterator<RangeInfo *>(first);
  }
  BSTArrayIterator<RangeInfo *> end() {
    RangeInfo **last = !size ? 0 : static_cast<RangeInfo **>(data) + size;
    return BSTArrayIterator<RangeInfo *>(last);
  }
};
struct CollectRanges {
  ReceiverData *receiver;
  RangeInfo *&source;
  RangeUpdates &ranges;
};
struct VisitRanges {
  CollectRanges &collect;
};
extern void FUN_140ccafa0(RangeMap::Storage *, const VisitRanges &);

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x140cc3b60
const RangeInfo &ReceiverData::UpdateRangeInfo(
    ObjectRefHandle &ahTransRef, const RADIO_DATA &arRadioData,
    ObjectRefHandle &aRepeaterSourceRef, RangeInfo *apCurrRange) {
  MemoryContext context(47);
  if (!apCurrRange &&
      !FUN_140cd1bc0(&ranges.storage, ahTransRef, apCurrRange)) {
    apCurrRange = FUN_140cd01a0(&DAT_145a6d680);
    ranges.storage.Insert(ahTransRef, apCurrRange);
  }

  bool dataChanged = false;
  if (!(apCurrRange->recheckTime > 0) && !apCurrRange->pendingTask) {
    NiPointer<TESObjectREFR> sptransRef;
    FUN_14000ab60(ahTransRef, sptransRef);
    NiPointer<TESObjectREFR> sprcvrRef;
    FUN_14000ab60(hReceiver, sprcvrRef);
    NiPointer<TESObjectREFR> sprepeaterSourceRef;
    FUN_14000ab60(aRepeaterSourceRef, sprepeaterSourceRef);
    if (!sptransRef || !sprcvrRef || IsDisabled(*sptransRef) ||
        IsDisabled(*sprcvrRef) ||
        (sprepeaterSourceRef && IsDisabled(*sprepeaterSourceRef))) {
      apCurrRange->transParent = 0;
      apCurrRange->rcvrParent = 0;
      apCurrRange->distance = FLT_MAX;
      apCurrRange->strength = 0;
      apCurrRange->recheckTime = 0;
      apCurrRange->inRange = false;
      dataChanged = true;
    } else if ((sptransRef->pParentCell &&
                IsDeleted(*sptransRef->pParentCell)) ||
               (sprcvrRef->pParentCell && IsDeleted(*sprcvrRef->pParentCell))) {
      apCurrRange->recheckTime = DAT_143789578;
    } else if (arRadioData.bIgnoreDistanceCheck) {
      apCurrRange->distance = 0;
      apCurrRange->strength = 1;
      apCurrRange->recheckTime = std::numeric_limits<float>::infinity();
      apCurrRange->inRange = true;
      dataChanged = true;
    } else {
      const TESWorldSpace *transWorld = FUN_14040f290(sptransRef),
                          *rcvrWorld = FUN_14040f290(sprcvrRef);
      unsigned transParent = transWorld ? transWorld->GetFormID() : 0;
      if (!transParent && sptransRef->pParentCell)
        transParent = sptransRef->pParentCell->GetFormID();
      unsigned rcvrParent = rcvrWorld ? rcvrWorld->GetFormID() : 0;
      if (!rcvrParent && sprcvrRef->pParentCell)
        rcvrParent = sprcvrRef->pParentCell->GetFormID();

      if (FUN_140cd26d0(apCurrRange, sptransRef->data.Location,
                        sprcvrRef->data.Location, transParent, rcvrParent)) {
        const NiPoint3 &transLoc = sptransRef->data.Location,
                       &recLoc = sprcvrRef->data.Location;
        RangeChange change = {apCurrRange, transLoc,   recLoc,
                              transParent, rcvrParent, dataChanged};
        if (FUN_1403eb220(sptransRef, sprcvrRef, true)) {
          float distance = FUN_14040f620(sprcvrRef, sptransRef, false, true);
          FUN_140cc6ba0(&change, distance, arRadioData.fMinWeakSignalRange,
                        arRadioData.fMaxWeakSignalRange, DAT_143789560);
        } else if (DAT_145a6be38 < DAT_1437895a8) {
          ++DAT_145a6be38;
          FUN_140cc6560(*sptransRef, *sprcvrRef, apCurrRange);
          apCurrRange->transLoc = transLoc;
          apCurrRange->recLoc = recLoc;
          apCurrRange->transParent = transParent;
          apCurrRange->rcvrParent = rcvrParent;
          apCurrRange->recheckTime = FLT_MAX;
          dataChanged = false;
        }
      } else {
        apCurrRange->recheckTime = DAT_143789578;
      }
    }
  } else if (apCurrRange->pendingTask &&
             FUN_140cc68b0(this, arRadioData, apCurrRange)) {
    dataChanged = true;
  }

  if (dataChanged) {
    RangeInfo *psourceRange = 0;
    ObjectRefHandle key =
        aRepeaterSourceRef.iBits ? aRepeaterSourceRef : ahTransRef;
    if (ranges.GetAt(key, psourceRange)) {
      psourceRange->effectiveDistance = psourceRange->distance;
      psourceRange->effectiveStrength = psourceRange->strength;
      psourceRange->effectiveInRange = psourceRange->inRange;
      RepeaterData *repeater;
      if (DAT_143789660.GetAt(key, repeater)) {
        RangeMap::Storage &table = repeater->ranges;
        RangeUpdates RangesToUpdate(table.capacity - table.free);
        CollectRanges collect = {this, psourceRange, RangesToUpdate};
        VisitRanges visitor = {collect};
        FUN_140ccafa0(&table, visitor);
        for (RangeInfo *range : RangesToUpdate) {
          range->effectiveDistance = psourceRange->effectiveDistance;
          range->effectiveStrength = psourceRange->effectiveStrength;
          range->effectiveInRange = psourceRange->effectiveInRange;
        }
      }
    }
  }
  return *apCurrRange;
}
