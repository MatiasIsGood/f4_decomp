// src/f4staging/f4blk_140130000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x14013c3d0
namespace f4m_14013c3d0 {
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
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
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
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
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
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct MapItem {
  MapItem *next;
  RefHandle key;
  unsigned value;
};
class DestructibleMap {
public:
  virtual ~DestructibleMap();
  virtual unsigned KeyToHashIndex(RefHandle key) const;
  unsigned size;
  MapItem **buckets;
  MapItem *GetFirstPos() const {
    for (unsigned i = 0; i < size; ++i)
      if (buckets[i])
        return buckets[i];
    return 0;
  }
  void GetNext(MapItem *&pos, RefHandle &key, unsigned &value) const {
    MapItem *entry = pos;
    key = entry->key;
    value = entry->value;
    if (entry->next) {
      pos = entry->next;
      return;
    }
    unsigned i = KeyToHashIndex(entry->key);
    for (++i; i < size; ++i) {
      entry = buckets[i];
      if (entry) {
        pos = entry;
        return;
      }
    }
    pos = 0;
  }
};
class TaskQueueInterface;
class ActorValueInfo;
extern void *FUN_14013d650();
extern void FUN_140d592a0(TaskQueueInterface *, TESObjectREFR *, float,
                          const ActorValueInfo *, bool);
extern bool FUN_14013ef20(DestructibleMap *, RefHandle);
extern TaskQueueInterface *DAT_145ac64f0;
extern float DAT_145b5b6d0;

class BGSDestructibleObjectForm {
public:
  static void UpdateDestructibleObjects();
};

// src: PC_PDB_2019 0x14013c3d0
void BGSDestructibleObjectForm::UpdateDestructibleObjects() {
  float seconds = DAT_145b5b6d0;
  MapItem *it = static_cast<DestructibleMap *>(FUN_14013d650())->GetFirstPos();
  while (it) {
    RefHandle href;
    unsigned rate;
    static_cast<DestructibleMap *>(FUN_14013d650())->GetNext(it, href, rate);
    NiPointer<TESObjectREFR> spref;
    RefManager::GetSmartPointer(href, spref);
    TESObjectREFR *ref = spref.ptr;
    if (ref && !ref->HasFlag(11) && !ref->HasFlag(5)) {
      FUN_140d592a0(DAT_145ac64f0, ref, rate * seconds, 0, true);
    } else {
      FUN_14013ef20(static_cast<DestructibleMap *>(FUN_14013d650()), href);
    }
  }
}
}   // namespace f4m_14013c3d0

// @f4 0x14013c700
namespace f4m_14013c700 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}


enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};

class QueuedFile : public IOTask {
public:
    void DeleteThis() { delete this; }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    void QueueMe();
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject) {
        apObject->DecRefCount();
    }
};

template <class T, class RefManager = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(T* apRhs) {
        if (apRhs != pObject) {
            T* pOld = pObject;
            if (apRhs)
                RefManager::Acquire(apRhs);
            pObject = apRhs;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

extern __declspec(thread) uint32_t DAT_146a8c6d4;

enum ENUM_LOD_MULT {
    LOD_MULT_NONE
};

class TESObject {
public:
    virtual ~TESObject();
};

class TESBoundObject : public TESObject {
};

class TES {
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObject);
};

class TESModel;

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType(ENUM_LOD_MULT aeLODMult, uint32_t auiFlags) : eLODMult(aeLODMult), uiFlags(auiFlags) {
                bUnk0 = true;
                bUnk1 = false;
                bUnk2 = true;
                bUnk3 = true;
                bUnk4 = false;
                bUnk5 = true;
            }

            ENUM_LOD_MULT eLODMult;
            uint32_t uiFlags;
            uint8_t bUnk0 : 1;
            uint8_t bUnk1 : 1;
            uint8_t bUnk2 : 1;
            uint8_t bUnk3 : 1;
            uint8_t bUnk4 : 1;
            uint8_t bUnk5 : 1;
        };
    };
}

namespace TESModelDB {
    class TESQueuedHandles : public QueuedFile {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils {
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {
    public:
        TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);

        uint8_t pad40[0xa0];
    };
}

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spQueue)
            spQueue->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

template <class T>
inline const BSTSmartPointer<T>& BSAutoQueuedResourceCollection<T>::operator->() {
    if (!spQueue) {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(T), 0, false);
        spQueue = pMemory ? new (pMemory) T(ePriority, pParent) : 0;
    }
    return spQueue;
}

typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> ModelAndAnimCollection;

class BGSPreloadable {
public:
    virtual ~BGSPreloadable();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void QueueFiles(ModelAndAnimCollection& arCollection, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, void* apExtra);
};

class BGSExplosionBase {
public:
    virtual ~BGSExplosionBase();
    uint8_t pad08[0xb8];
};

class BGSExplosion : public BGSExplosionBase, public BGSPreloadable {
};

class BGSDebrisBase {
public:
    virtual ~BGSDebrisBase();
    uint8_t pad08[0x18];
};

class BGSDebris : public BGSDebrisBase, public BGSPreloadable {
};

struct DestructionStageData {
    uint8_t pad00[8];
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    uint8_t pad18[8];
    TESModel* pReplacementModel;
};

struct DestructibleObjectData {
    uint32_t uiHealth;
    uint8_t ucNumStages;
    uint8_t pad05[3];
    DestructionStageData** ppStages;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    void QueueFiles(TESBoundObject* apObject, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);

    DestructibleObjectData* pData;
};

// src: PC_PDB_2019 0x14013c700
void BGSDestructibleObjectForm::QueueFiles(TESBoundObject* apObject, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    if (pData) {
        ModelAndAnimCollection queuedWithAnim(aePriority, apParent);
        for (uint32_t i = 0; i < pData->ucNumStages; ++i) {
            if (pData->ppStages[i]->pReplacementModel)
                queuedWithAnim->AddRequest(pData->ppStages[i]->pReplacementModel, BSModelDB::DBTraits::ArgsType(TES::GetLODMult(apObject), DAT_146a8c6d4));
            if (pData->ppStages[i]->pExplosion)
                pData->ppStages[i]->pExplosion->QueueFiles(queuedWithAnim, aePriority, apParent, 0);
            if (pData->ppStages[i]->pDebris)
                pData->ppStages[i]->pDebris->QueueFiles(queuedWithAnim, aePriority, apParent, 0);
        }
    }
}
}   // namespace f4m_14013c700
