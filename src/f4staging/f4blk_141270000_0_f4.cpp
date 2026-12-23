// src/f4staging/f4blk_141270000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141270140
namespace f4m_141270140 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

template <class T> class NiPointer {
public:
  NiPointer &operator=(T *apObject) {
    T *old = m_pObject;
    if (old != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      m_pObject = apObject;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class TESBoundObject {
public:
  char formHeader[26];
  unsigned char formType;
  char formData[229];
  BGSPreloadable preloadable;
};

class PipboyValue {
public:
  virtual ~PipboyValue();
  char valueState[16];
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};

class PipboyArray : public PipboyValue {
public:
  BSTArray<PipboyValue *> Elements;
};

class PipboyObject : public PipboyValue {
public:
  template <class T> const PipboyPrimitiveValue<T> *GetPrimitiveMember(const BSFixedString &arName) const;
  template <class T> const T *GetMember(const BSFixedString &arName) const;
};

class BGSInventoryInterface {
public:
  TESBoundObject *GetObjectA(const unsigned &arHandleID) const;
};

class TESObjectREFR {
public:
  TBO_InstanceData *GetInventoryItemInstanceData(TESBoundObject *apObject, unsigned auiStackID) const;
};

class BSCloneReserver;
extern void FUN_140d243d0(const NiPointer<BSCloneReserver> &aspCloneReserver);  // DeferredDeleter::Add

extern BSFixedString DAT_145a69378;
extern BSFixedString DAT_145a69380;
extern BGSInventoryInterface *DAT_1458d4980;
extern TESObjectREFR *DAT_145aa4388;

class FavoritesManager {
  char favoriteState[240];
  NiPointer<QueuedFile> spBufferedFavGeometryA[12];

  const PipboyObject *GetQuickkeyInvEntry(int aQuickkeyIndex);

public:
  void QueueBufferedGeometry(int aStoredSlot);
};

// src: PC_PDB_2019 0x141270140
void FavoritesManager::QueueBufferedGeometry(int aStoredSlot) {
  if (static_cast<unsigned>(aStoredSlot) > 11)
    return;
  const PipboyObject *entry = GetQuickkeyInvEntry(aStoredSlot);
  if (spBufferedFavGeometryA[aStoredSlot]) {
    FUN_140d243d0(reinterpret_cast<const NiPointer<BSCloneReserver> &>(spBufferedFavGeometryA[aStoredSlot]));
    spBufferedFavGeometryA[aStoredSlot] = 0;
  }
  if (entry) {
    unsigned handleID = entry->GetPrimitiveMember<unsigned int>(DAT_145a69378)->value;
    const PipboyArray *stackIDs = entry->GetMember<PipboyArray>(DAT_145a69380);
    unsigned stackID = static_cast<const PipboyPrimitiveValue<unsigned int> *>(stackIDs->Elements[0])->value;
    TESBoundObject *object = DAT_1458d4980->GetObjectA(handleID);
    if (object && object->formType == 43) {
      TBO_InstanceData *instance = DAT_145aa4388->GetInventoryItemInstanceData(object, stackID);
      spBufferedFavGeometryA[aStoredSlot] = new QueuedFile(IO_TASK_PRIORITY_DEFAULT, 0, true);
      BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(
          IO_TASK_PRIORITY_DEFAULT, spBufferedFavGeometryA[aStoredSlot]);
      object->preloadable.QueueModelsImpl(queued, IO_TASK_PRIORITY_DEFAULT, spBufferedFavGeometryA[aStoredSlot],
                                          instance);
    }
  }
}
}   // namespace f4m_141270140
