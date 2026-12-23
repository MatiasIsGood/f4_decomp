// src/f4staging/f4blk_1400e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1400e25a0
namespace f4m_1400e25a0 {
extern "C" void FUN_1400e20c0(void* self);
// src: PC_PDB_2019 0x1400e25a0
void FUN_1400e25a0(void* self) { FUN_1400e20c0(self); }
}   // namespace f4m_1400e25a0

// @f4 0x1400e25b0
namespace f4m_1400e25b0 {
class NiAVObject;
class ExtraDataList;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *pExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
      previous.Release();
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : value(other.value) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x14000ac90
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};

class BGSMaterialSwap;
class BGSModelMaterialSwap;
struct MaterialSwapArray {
  void *allocation;
  unsigned capacity;
  unsigned reserved;
  unsigned size;
};
class TBO_InstanceData {
public:
  struct Methods {
    void *instanceOperations[10];
    MaterialSwapArray *(*GetMaterialSwaps)(TBO_InstanceData *);
  } *methods;
  MaterialSwapArray *GetMaterialSwaps() {
    return methods->GetMaterialSwaps(this);
  }
};
class ExtraDataList {
public:
  bool HasExtra(unsigned char) const;
  TBO_InstanceData *GetInstanceData() const throw();
  BGSMaterialSwap *GetMaterialSwap() const throw();
};
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskData[7];
  unsigned char priority;
  char schedulerData[0x20];
  long referenceCount;
  unsigned state;
  char fileData[0x88 - 0x38];
  void QueueMe();
};
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {};
class QueuedHandlesWithCallback : public QueuedHandles {
public:
  char textureRequests[0xd0 - sizeof(QueuedHandles)];
  void *callbackData;
  void (*callback)(void *);
};
} // namespace BSTextureDB
template <class T> class BSAutoQueuedResourceCollection {
public:
  T *handles;
  QueuedFile *parent;
  unsigned priority;
  BSAutoQueuedResourceCollection(QueuedFile *task, unsigned p)
      : handles(0), parent(task), priority(p) {}
  virtual ~BSAutoQueuedResourceCollection() throw() {
    if (handles) {
      handles->QueueMe();
      T *collection = handles;
      if (collection) {
        long count = _InterlockedDecrement(&collection->referenceCount);
        if (!count)
          delete collection;
      }
    }
  }
};
typedef BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandlesWithCallback>
    SwapCollection;
extern BSTextureDB::QueuedHandlesWithCallback *const &
FUN_1400eb5b0(SwapCollection *) throw();
extern BSTextureDB::QueuedHandlesWithCallback &
FUN_1400eb7c0(SwapCollection *) throw();
class BGSModelMaterialSwap {
public:
  static void SwapMaterials(NiAVObject *, const BGSModelMaterialSwap *,
                            const BGSMaterialSwap *, const TBO_InstanceData *,
                            BSTextureDB::QueuedHandles *) throw();
};
struct ModelResource {
  char resourceKey[12];
  volatile unsigned state;
  char resourceData[16];
  NiAVObject *object;
  bool IsLoaded() const {
    unsigned stage = state & 0x70000000;
    return stage == 0x30000000 || stage == 0x40000000;
  }
};
class QueuedModel : public QueuedFile {
public:
  struct ModelEntry {
    ModelResource *model;
    char requestData[16];
  };
  unsigned capacity;
  union {
    ModelEntry *entries;
    ModelEntry localEntries[2];
  };
  unsigned count;
  char modelSettings[12];
  unsigned uiBaseModelIndex;
  ModelEntry *GetModels() {
    return capacity & 0x80000000 ? localEntries : entries;
  }
};
class QueuedReference : public QueuedModel {
  char ProjectToLoadA[560];
  RefHandle hRef;
  NiAVObject *spCloned3D;
  QueuedFile *spAttachDistant3DTask;
  long WaitCount;
  bool bQueuedAnimations;
  bool bQueuedSwapTextures;
  bool PopulateProjectToLoadArray(const TESObjectREFR &, const NiAVObject *);
  bool NeedsToBeQueued() const;
  void QueueAnimationData(const NiPointer<TESObjectREFR> &, bool);
  static void DoTaskFinishedWork(void *);
  virtual void DoOnCollectionFinished();
};

// src: PC_PDB_2019 0x1400e25b0
void QueuedReference::DoOnCollectionFinished() {
  if (state == 6)
    return;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(RefHandle(hRef), spref);
  TESObjectREFR *held = spref;
  if (held) {
    if (uiBaseModelIndex != ~0u) {
      ModelEntry &entry = GetModels()[uiBaseModelIndex];
      if (entry.model) {
        if (entry.model->IsLoaded()) {
          NiAVObject *model = entry.model->object;
          held = spref;
          if (PopulateProjectToLoadArray(*held, model) && NeedsToBeQueued())
            QueueAnimationData(spref, true);
          if (!bQueuedSwapTextures) {
            TBO_InstanceData *instance;
            if (held->pExtraList->HasExtra(0xb9) ||
                ((instance = held->pExtraList->GetInstanceData()) &&
                 instance->GetMaterialSwaps() &&
                 instance->GetMaterialSwaps()->size)) {
              SwapCollection queuedswap(this, priority);
              BSTextureDB::QueuedHandlesWithCallback *task =
                  FUN_1400eb5b0(&queuedswap);
              task->callbackData = this;
              task->callback = DoTaskFinishedWork;
              const TBO_InstanceData *data =
                  held->pExtraList->GetInstanceData();
              ExtraDataList *extras = held->pExtraList;
              NiAVObject *object = entry.model->object;
              BGSModelMaterialSwap::SwapMaterials(
                  object, 0, extras->GetMaterialSwap(), data,
                  &FUN_1400eb7c0(&queuedswap));
              bQueuedSwapTextures = true;
              _InterlockedIncrement(&WaitCount);
            } else
              goto finished;
          } else
            goto finished;
        }
        held = spref;
      }
    }
  finished:
    DoTaskFinishedWork(this);
    held->Release();
  }
}
}   // namespace f4m_1400e25b0

// @f4 0x1400e29e0
namespace f4m_1400e29e0 {
// src: reasoned name
bool HasNonemptyStringWhenEnabled(const void* object)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(object);
    if (bytes[0x324] == 0) {
        uint16_t storedLength = *reinterpret_cast<const uint16_t*>(bytes + 0x1e8);
        uint32_t length;
        if (storedLength == 0xffff) {
            const char* text = *reinterpret_cast<const char* const*>(bytes + 0x1e0);
            length = static_cast<uint32_t>(strlen(text));
        } else {
            length = storedLength;
        }
        if (length != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1400e29e0
