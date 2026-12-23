// src/f4staging/f4blk_140c30000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x140c39080
namespace f4m_140c39080 {
struct ScatterKey {
    void* first;
    uint64_t second;
    __forceinline ScatterKey(const ScatterKey& o) : first(o.first), second(o.second) {}
    __forceinline bool operator==(const ScatterKey& o) const {
        return first == o.first && second == o.second;
    }
};
typedef void* ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_140c3a340(void* table, ScatterEntry* entries);
void __fastcall FUN_141b10740(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140c39080
    bool FUN_140c39080(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::FUN_140c39080(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = FUN_140c3a340(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10740(&homeHash, &slot->key, sizeof(ScatterKey), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c39080

// @f4 0x140c392c0
namespace f4m_140c392c0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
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
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  bool GetInterior() const;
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
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TeleportPath {};
class TESQuestTarget {
public:
  class REF_DATA : public TeleportPath {
  public:
    RefHandle GetReference(bool abAllowPickUpActor) const;
  };
  char pad00[0x20];
  REF_DATA **refData;
  unsigned refDataCapacity;
  unsigned refDataPad;
  unsigned refDataSize;
};
class MapMarker {
public:
  enum MARKER_SCOPE { kScopeExterior, kScopeInterior };
  static RefHandle GetTrackingRef(RefHandle ahTarget, const TeleportPath *apPathToRef, MARKER_SCOPE aeScope,
                                  bool abValidatePath);
};
extern TESObjectREFR *DAT_145aa4388;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T> struct BSTArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  int GetItemIndex(const T &item) const {
    int index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (data[i] == item)
        index = i;
    return index;
  }
};

namespace nsQuestMenuUtils {
class GetQuestTargetInfoFunctor {
public:
  const BSTArray<TESQuestTarget *> *pTargets;
  bool bFound;
  unsigned uiFormID;
  BSContainer::ForEachResult operator()(TESQuestTarget *apTarget) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (pTargets->GetItemIndex(apTarget) != -1 && apTarget->refDataSize > 0) {
      TESQuestTarget::REF_DATA *pRefData = apTarget->refData[0];
      if (pRefData) {
        RefHandle hRef = pRefData->GetReference(true);
        NiPointer<TESObjectREFR> spRef;
        RefManager::GetSmartPointer(hRef, spRef);
        MapMarker::MARKER_SCOPE eScope =
            (spRef && DAT_145aa4388->GetInterior() && spRef->parentCell == DAT_145aa4388->parentCell)
                ? MapMarker::kScopeInterior
                : MapMarker::kScopeExterior;
        RefHandle hMarker = MapMarker::GetTrackingRef(hRef, pRefData, eScope, true);
        NiPointer<TESObjectREFR> spMarker;
        RefManager::GetSmartPointer(hMarker, spMarker);
        if (spMarker) {
          bFound = true;
          uiFormID = spMarker->formID;
          eResult = BSContainer::kStop;
        }
      }
    }
    return eResult;
  }
};
} // namespace nsQuestMenuUtils

class BGSQuestObjective {
public:
  char pad00[0x10];
  TESQuestTarget **pTargets;
  unsigned uiNumTargets;
  template <class T> void VisitTargets(T &arFunc);
};

// src: PC_PDB_2019 0x140c392c0
template <class T> void BGSQuestObjective::VisitTargets(T &arFunc) {
  for (unsigned i = 0; i < uiNumTargets; ++i) {
    if (arFunc(pTargets[i]) != BSContainer::kContinue)
      i = uiNumTargets;
  }
}
template void BGSQuestObjective::VisitTargets<nsQuestMenuUtils::GetQuestTargetInfoFunctor>(
    nsQuestMenuUtils::GetQuestTargetInfoFunctor &);
}   // namespace f4m_140c392c0

// @f4 0x140c39a60
namespace f4m_140c39a60 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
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
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  bool GetInterior() const;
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
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TeleportPath {};
class TESQuestTarget {
public:
  class REF_DATA : public TeleportPath {
  public:
    RefHandle GetReference(bool abAllowPickUpActor) const;
  };
  char pad00[0x20];
  REF_DATA **refData;
  unsigned refDataCapacity;
  unsigned refDataPad;
  unsigned refDataSize;
};
class MapMarker {
public:
  enum MARKER_SCOPE { kScopeExterior, kScopeInterior };
  static RefHandle GetTrackingRef(RefHandle ahTarget, const TeleportPath *apPathToRef, MARKER_SCOPE aeScope,
                                  bool abValidatePath);
};
extern TESObjectREFR *DAT_145aa4388;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T> struct BSTArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned GetItemIndex(const T &item) const {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (data[i] == item)
        index = i;
    return index;
  }
};

class QuestTargetArray : public BSTArray<TESQuestTarget *> {};

namespace nsQuestMenuUtils {
class GetQuestTargetInfoFunctor {
public:
  QuestTargetArray &rActiveTargets;
  bool bFound;
  int iFormId;
  BSContainer::ForEachResult operator()(TESQuestTarget *apTarget);
};
} // namespace nsQuestMenuUtils

// src: PC_PDB_2019 0x140c39a60
BSContainer::ForEachResult nsQuestMenuUtils::GetQuestTargetInfoFunctor::operator()(TESQuestTarget *apTarget) {
  BSContainer::ForEachResult eResult = BSContainer::kContinue;
  if (rActiveTargets.GetItemIndex(apTarget) != -1 && apTarget->refDataSize > 0) {
    TESQuestTarget::REF_DATA *pRefData = apTarget->refData[0];
    if (pRefData) {
      RefHandle htargetRef = pRefData->GetReference(true);
      NiPointer<TESObjectREFR> sptargetRef;
      RefManager::GetSmartPointer(htargetRef, sptargetRef);
      MapMarker::MARKER_SCOPE eScope =
          (sptargetRef && DAT_145aa4388->GetInterior() && sptargetRef->parentCell == DAT_145aa4388->parentCell)
              ? MapMarker::kScopeInterior
              : MapMarker::kScopeExterior;
      RefHandle htrackingRef = MapMarker::GetTrackingRef(htargetRef, pRefData, eScope, true);
      NiPointer<TESObjectREFR> sptrackingRef;
      RefManager::GetSmartPointer(htrackingRef, sptrackingRef);
      if (sptrackingRef) {
        bFound = true;
        iFormId = sptrackingRef->formID;
        eResult = BSContainer::kStop;
      }
    }
  }
  return eResult;
}
}   // namespace f4m_140c39a60
