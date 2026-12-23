// src/f4staging/f4blk_1400f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1400fd120
namespace f4m_1400fd120 {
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

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) uint32_t DAT_146a8c6d4;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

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
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abQueueMe);
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
    void QueueMe();
    void DeleteThis() { delete this; }

    uint8_t pad40[0x20];
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apRhs) {
        T* pOld = pObject;
        if (pOld != apRhs) {
            if (apRhs)
                apRhs->IncRefCount();
            pObject = apRhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Release(T* apObject) { apObject->DecRefCount(); }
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
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class TESModel;

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType() : pUnk00(0) {
                bUnk0 = true;
                bUnk1 = false;
                bUnk2 = true;
                bUnk3 = true;
                bUnk4 = false;
                bUnk5 = true;
            }

            void* pUnk00;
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

class TESModel {
public:
    void QueueChildData(QueuedFile* apParent, uint32_t auiFlags) const;
};

class BGSAddonNode {
public:
    uint8_t pad00[0x68];
    TESModel Model;
    uint8_t pad69[0xc2 - 0x69];
    uint8_t ucFlags;
};

class TESDataHandler {
public:
    BGSAddonNode* GetAddonNode(uint32_t auiIndex);

    uint8_t pad00[0xf82];
    uint16_t usAddonNodeCount;
    static TESDataHandler* GetSingleton();
    uint32_t GetAddonNodeCount() const { return usAddonNodeCount; }
};

extern TESDataHandler* DAT_1458cf080;
inline TESDataHandler* TESDataHandler::GetSingleton() { return DAT_1458cf080; }

class TES {
public:
    void PreloadAddonNodes();

    uint8_t pad00[0xf8];
    NiPointer<QueuedFile> spPreloadedAddonNodes;
};

// src: PC_PDB_2019 0x1400fd120
void TES::PreloadAddonNodes()
{
    if (!spPreloadedAddonNodes) {
        MemoryContextScope scope(0x5c);
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(QueuedFile), 0, false);
        spPreloadedAddonNodes = pMemory ? new (pMemory) QueuedFile(IO_TASK_PRIORITY_VERY_LOW, 0, true) : 0;
        uint32_t uiFlags = DAT_146a8c6d4;
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(IO_TASK_PRIORITY_LOW, spPreloadedAddonNodes);
        const uint32_t uiCount = DAT_1458cf080->usAddonNodeCount;
        for (uint32_t i = 0; i < uiCount; ++i) {
            BGSAddonNode* pNode = DAT_1458cf080->GetAddonNode(i);
            if (pNode && (pNode->ucFlags & 2)) {
                pNode->Model.QueueChildData(spPreloadedAddonNodes, uiFlags);
                queued->AddRequest(&pNode->Model, BSModelDB::DBTraits::ArgsType());
            }
        }
    }
}
}   // namespace f4m_1400fd120

// @f4 0x1400fd7b0
namespace f4m_1400fd7b0 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3, IO_TASK_PRIORITY_PRELOAD = 5 };

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

  uint32_t saved;
};

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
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
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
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
}  // namespace AnimationSystemUtils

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

class PreloadSource {
public:
  char sourcePad[0x100];
  BGSPreloadable preloadable;  // 0x100
};
extern PreloadSource *DAT_1459d6f70;

class TES {
public:
  char tesPad[0x108];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spPreloadedForms;  // 0x108
  void PreloadForms();
};

// src: PC_PDB_2019 0x1400fd7b0
void TES::PreloadForms() {
  if (!spPreloadedForms.ptr) {
    ScopedMemoryContext context(0x5c);
    spPreloadedForms = new QueuedFile(IO_TASK_PRIORITY_PRELOAD, 0, true);
    PreloadSource *pSource = DAT_1459d6f70;
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(IO_TASK_PRIORITY_PRELOAD, spPreloadedForms.ptr);
    if (pSource)
      pSource->preloadable.QueueModelsImpl(queued, IO_TASK_PRIORITY_PRELOAD, spPreloadedForms.ptr, 0);
  }
}
}   // namespace f4m_1400fd7b0

// @f4 0x1400fdf30
namespace f4m_1400fdf30 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned t):old(DAT_146a8c9c0){DAT_146a8c9c0=t;}~Tag(){DAT_146a8c9c0=old;}};struct Renderer{virtual ~Renderer();};struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;Renderer* renderer;void FUN_1400fdf30(Renderer*);};void Owner::FUN_1400fdf30(Renderer* value){if(renderer){ {Tag tag(0x49);delete renderer;}renderer=value;}else renderer=value;}
}   // namespace f4m_1400fdf30

// @f4 0x1400fdfd0
namespace f4m_1400fdfd0 {
// The memory context of the current thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of a scope under a memory context.
struct Unknown1400fdfd0ContextScope {
    Unknown1400fdfd0ContextScope(uint32_t context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown1400fdfd0ContextScope() { DAT_146a8c9c0 = previousContext; }

    uint32_t previousContext;
};

// src: f4decomp_symbols.json (the InitSDM functions and constructors)
class BSFaceGenAnimationData {
public:
    static void InitSDM();
};
class BSFaceGenModelExtraData {
public:
    static void InitSDM();
};
class BSFaceGenBaseMorphExtraData {
public:
    static void InitSDM();
};
class BGSAddonNodeSoundHandleExtra {
public:
    static void InitSDM();
};
class BSSplatterExtraData {
public:
    static void InitSDM();
};
namespace BGSBtrDB {
    void InitSDM();
}
namespace BGSBtoDB {
    void InitSDM();
}
namespace BGSBttDB {
    void InitSDM();
}
class TESQuest {
public:
    static void InitSDM();
};
class TESIdleManager {
public:
    TESIdleManager();
};

class TES {
public:
    static void InitSDM();
};

// The idle manager singleton and its storage.
extern TESIdleManager* DAT_1458d0aa0;
extern TESIdleManager DAT_1458d2ea0;

// Creates the singletons of the game world under its memory context.
// src: PC_PDB_2019 0x1400fdfd0
void TES::InitSDM()
{
    Unknown1400fdfd0ContextScope context(0x56);
    BSFaceGenAnimationData::InitSDM();
    BSFaceGenModelExtraData::InitSDM();
    BSFaceGenBaseMorphExtraData::InitSDM();
    if (!DAT_1458d0aa0) {
        DAT_1458d0aa0 = new (&DAT_1458d2ea0) TESIdleManager;
    }
    BGSAddonNodeSoundHandleExtra::InitSDM();
    BSSplatterExtraData::InitSDM();
    BGSBtrDB::InitSDM();
    BGSBtoDB::InitSDM();
    BGSBttDB::InitSDM();
    TESQuest::InitSDM();
}
}   // namespace f4m_1400fdfd0
