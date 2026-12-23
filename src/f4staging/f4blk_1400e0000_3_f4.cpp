// src/f4staging/f4blk_1400e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <string.h>
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x1400e30a0
namespace f4m_1400e30a0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT
{
public:
    size_t QLength() const { return (sLen == 0xFFFF) ? static_cast<uint32_t>(strlen(pString)) : sLen; }

private:
    // Names inferred from the fixed-capacity storage and its length fields.
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // guess: name
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    void LoadBipedAnimationGraphs();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            this->~BipedAnim();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESFileContainer
{
public:
    void* pFiles;   // meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool HasAnimationGraphManager() const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    // Unused placeholder slots: they only place GetBiped at its real vtable offset.
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018(); virtual void UnknownVirtual020();
    virtual void UnknownVirtual028(); virtual void UnknownVirtual030(); virtual void UnknownVirtual038(); virtual void UnknownVirtual040();
    virtual void UnknownVirtual048(); virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078(); virtual void UnknownVirtual080();
    virtual void UnknownVirtual088(); virtual void UnknownVirtual090(); virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8(); virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8(); virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0(); virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100();
    virtual void UnknownVirtual108(); virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138(); virtual void UnknownVirtual140();
    virtual void UnknownVirtual148(); virtual void UnknownVirtual150(); virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
    virtual void UnknownVirtual168(); virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198(); virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0(); virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8(); virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8(); virtual void UnknownVirtual200();
    virtual void UnknownVirtual208(); virtual void UnknownVirtual210(); virtual void UnknownVirtual218(); virtual void UnknownVirtual220();
    virtual void UnknownVirtual228(); virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248(); virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260();
    virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280();
    virtual void UnknownVirtual288(); virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8(); virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8(); virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300();
    virtual void UnknownVirtual308(); virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320();
    virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340();
    virtual void UnknownVirtual348(); virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360();
    virtual void UnknownVirtual368(); virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380();
    virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8(); virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(); virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400();
    virtual void UnknownVirtual408(); virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void UnknownVirtual428(); virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440();
    virtual void UnknownVirtual448(); virtual void UnknownVirtual450(); virtual void UnknownVirtual458(); virtual void UnknownVirtual460();
    virtual void UnknownVirtual468(); virtual void UnknownVirtual470(); virtual void UnknownVirtual478(); virtual void UnknownVirtual480();
    virtual void UnknownVirtual488(); virtual void UnknownVirtual490(); virtual void UnknownVirtual498(); virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8(); virtual void UnknownVirtual4B0(); virtual void UnknownVirtual4B8(); virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(); virtual void UnknownVirtual4D0(); virtual void UnknownVirtual4D8(); virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8(); virtual void UnknownVirtual4F0(); virtual void UnknownVirtual4F8(); virtual void UnknownVirtual500();
    // Reasoned names: GetCurrentBiped (next slot) calls slot 0x510; the game's TESObjectREFR returns an empty
    // pointer there and Actor its own; PlayerCharacter has GetBiped() and GetBiped(bool).
    virtual const BSTSmartPointer<BipedAnim>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // guess: parameter name

    bool GetEditorDead() const;
};

enum IO_TASK_PRIORITY
{
};

namespace BShkbHkxDB
{
    // 224 bytes (pdb); the fields of its bases are not used here.
    class QueuedHandles
    {
    public:
        virtual ~QueuedHandles();

        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint64_t uiUnknown60;   // meaning unknown
        uint64_t uiUnknown68;   // meaning unknown
        uint64_t uiUnknown70;   // meaning unknown
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
        uint64_t uiUnknown88;   // meaning unknown
        uint64_t uiUnknown90;   // meaning unknown
        uint64_t uiUnknown98;   // meaning unknown
        uint64_t uiUnknownA0;   // meaning unknown
        uint64_t uiUnknownA8;   // meaning unknown
        uint64_t uiUnknownB0;   // meaning unknown
        uint64_t uiUnknownB8;   // meaning unknown
        uint64_t uiUnknownC0;   // meaning unknown
        uint64_t uiUnknownC8;   // meaning unknown
        void* pArg;
        void* pCallback;
    };
}

class IAnimationGraphManagerLoadingTask : public BShkbHkxDB::QueuedHandles
{
public:
    virtual ~IAnimationGraphManagerLoadingTask();
    bool AttemptForceProcess();

    BSStaticStringT<260> ProjectA[2];   // guess: name; the constructor copies up to two project paths here
    uint32_t uiProjectCount;            // guess: name
};

namespace AnimationSystemUtils
{
    class QueuedReferenceAnimationTask : public IAnimationGraphManagerLoadingTask
    {
    public:
        QueuedReferenceAnimationTask(const NiPointer<TESObjectREFR>& aspReference, const BSStaticStringT<260>* apProjects,
                                     unsigned int auiProjectCount, IO_TASK_PRIORITY aePriority);

        NiPointer<TESObjectREFR> spReference;   // guess: name
    };
}

// The fields of the base are not used here.
class QueuedModel
{
public:
    virtual ~QueuedModel();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
};

class QueuedReference : public QueuedModel
{
    bool CreateAnimationGraph(const NiPointer<TESObjectREFR>& aspHolder);

    BSStaticStringT<260> ProjectToLoadA[2];
};

// src: PC_PDB_2019 0x1400e30a0
bool QueuedReference::CreateAnimationGraph(const NiPointer<TESObjectREFR>& aspHolder)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, 0, 0);
    bool bResult = false;
    if (aspHolder && !aspHolder->HasAnimationGraphManager()) {
        if (ProjectToLoadA[0].QLength() != 0 && !aspHolder->GetEditorDead()) {
            AnimationSystemUtils::QueuedReferenceAnimationTask animloaderTask(aspHolder, ProjectToLoadA, 2,
                                                                              static_cast<IO_TASK_PRIORITY>(3));
            bResult = animloaderTask.AttemptForceProcess();
            BSTSmartPointer<BipedAnim> spbipedAnim;
            if (spbipedAnim = aspHolder->GetBiped())
                spbipedAnim->LoadBipedAnimationGraphs();
        }
    }
    return bResult;
}
}   // namespace f4m_1400e30a0

// @f4 0x1400e3510
namespace f4m_1400e3510 {
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
extern "C" long _InterlockedIncrement(long volatile *);
extern "C" long _InterlockedDecrement(long volatile *);
extern "C" long _InterlockedCompareExchange(long volatile *, long, long);

class BSEventFlag {
public:
  void *event;
  BSEventFlag() { event = CreateEventA(0, 0, 0, 0); }
  ~BSEventFlag() { CloseHandle(event); }
  void Wait() { WaitForSingleObjectEx(event, 0xFFFFFFFF, 0); }
  void Set() { SetEvent(event); }
};

namespace BSSystemFileStreamer {
BSEventFlag *SetThreadEventFlag(BSEventFlag *apEventFlag);
void WaitInactive(unsigned int aWaitTimeMS);
}

namespace BSGraphics {
class Context;
class Renderer {
public:
  char pad[0x43];
  bool bContextReady;
  void SetContext(Context *apContext);
};
}
extern BSGraphics::Renderer DAT_1461e0900;

class bhkWorld {
public:
  static void GarbageCollectHavokThreadMemory();
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class IOTask {
public:
  virtual ~IOTask();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual bool Run();
  char pad[0x28];
  volatile long iRefCount;
  volatile long eState;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    T *p = m_pObject;
    if (p) {
      unsigned newRefCount = _InterlockedDecrement(&p->iRefCount);
      if (newRefCount == 0)
        delete p;
    }
  }
  operator T *() const { return m_pObject; }
};

class IOManager {
public:
  struct ProcessQueue {
    char state[0x1280];
    void Pop(NiPointer<IOTask> &aspTask);
  };
  void AddPostProcessTask(IOTask *apTask);
};
extern IOManager *DAT_145fff088;

class BSThread {
public:
  char threadData[0x48];
  virtual ~BSThread();
  virtual unsigned ThreadProc() = 0;
};

class BSTaskThread : public BSThread {
public:
  char taskData[0x40];
  char cState;
  char pad[0x6f];

protected:
  void WaitTask(unsigned int aTimeoutMS);
};

class BackgroundProcessThread : public BSTaskThread {
public:
  IOManager::ProcessQueue ProcessTaskQueue;
  BSEventFlag PauseEvent;
  volatile long iRunningCount;
  unsigned ThreadProc();
};

// src: PC_PDB_2019 0x1400e3510
unsigned BackgroundProcessThread::ThreadProc() {
  BSEventFlag streamerEventFlag;
  BSSystemFileStreamer::SetThreadEventFlag(&streamerEventFlag);
  if (DAT_1461e0900.bContextReady)
    DAT_1461e0900.SetContext(0);
  while (cState != 1) {
    MemoryContext context(0x56);
    WaitTask(0xFFFFFFFF);
    _InterlockedIncrement(&iRunningCount);
    NiPointer<IOTask> sptask;
    ProcessTaskQueue.Pop(sptask);
    if (sptask) {
      while (sptask && cState == 0) {
        PauseEvent.Wait();
        IOTask *task = sptask;
        long state = task->eState;
        if (state != 6 &&
            _InterlockedCompareExchange(&task->eState, 3, state) == state) {
          if (task->Run())
            DAT_145fff088->AddPostProcessTask(task);
          _InterlockedCompareExchange(&task->eState, 5, 3);
        }
        ProcessTaskQueue.Pop(sptask);
        PauseEvent.Set();
      }
      bhkWorld::GarbageCollectHavokThreadMemory();
    } else {
      PauseEvent.Wait();
      PauseEvent.Set();
    }
    _InterlockedDecrement(&iRunningCount);
  }
  BSSystemFileStreamer::WaitInactive(0xFFFFFFFF);
  return 0;
}
}   // namespace f4m_1400e3510

// @f4 0x1400e3840
namespace f4m_1400e3840 {
class MemoryManager;
class BSThread;
class ModelLoader;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern ModelLoader *DAT_1458cee90;
template <class T> struct BSTSingletonSDM {
    char cPadding;
    BSTSingletonSDM() { DAT_1458cee90 = static_cast<T *>(this); }
};

extern const char DAT_1436d4348;
struct QueuedReferenceMap {
    char policy[12];
    unsigned capacity, freeCount, freeOffset;
    const void *sentinel;
    void *allocator;
    void *entries;
    QueuedReferenceMap() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436d4348), entries(0) {}
};

class BSReadWriteLock {
public:
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock();
};

class IOManager {
public:
    struct __declspec(align(128)) ProcessQueue {
        ProcessQueue();
        char state[0x1280];
    };
    char managerData[0x13e8];
    void (*pfnCallback13e8)();
    void (*pfnCallback13f0)();
    void (*pfnCallback13f8)();
    void (*pfnCallback1400)();
    void (*pfnCallback1408)();
    void (*pfnWaitForWorker)();
    void (*pfnSignalWorker)();
};
extern IOManager *DAT_145fff088;

class BSThread {
public:
    enum StackSize { STACK_SIZE_256K = 0x40000 };
    bool Initialize(StackSize aeStackSize, const char *apName);
    void SetThreadPriority(int aiPriority);
};

class BackgroundProcessThread : public BSThread {
public:
    static void *operator new(size_t aSize) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0x40, true);
    }
    BackgroundProcessThread();
    char threadData[0x1400];
};

extern void FUN_1400e6790();
extern void FUN_1400e67a0();
extern void FUN_1400e6820();
extern void FUN_1400e6860();
extern void FUN_1400e6890();
void WaitForWorkerThread();
void SignalWorkerFromOtherThread();

class ModelLoader : public BSTSingletonSDM<ModelLoader> {
public:
    ModelLoader();

    QueuedReferenceMap QueuedReferences;
    QueuedReferenceMap DelayedQueue;
    BSReadWriteLock LockReferences;
    IOManager::ProcessQueue AttachDistant3DTaskQueue;
    BackgroundProcessThread *pBackgroundProcessThread;
    bool bHasDelayedFree;
};
static_assert(sizeof(ModelLoader) == 0x1380, "ModelLoader size");

// src: PC_PDB_2019 0x1400e3840
ModelLoader::ModelLoader() {
    MemoryContext context(0x56);
    pBackgroundProcessThread = new BackgroundProcessThread;
    pBackgroundProcessThread->Initialize(BSThread::STACK_SIZE_256K, "BackgroundProcessThread");
    pBackgroundProcessThread->SetThreadPriority(0);
    bHasDelayedFree = false;
    if (DAT_145fff088) {
        DAT_145fff088->pfnCallback13f0 = FUN_1400e6790;
        DAT_145fff088->pfnCallback13f8 = FUN_1400e67a0;
        DAT_145fff088->pfnCallback1400 = FUN_1400e6820;
        DAT_145fff088->pfnCallback1408 = FUN_1400e6860;
        DAT_145fff088->pfnCallback13e8 = FUN_1400e6890;
        DAT_145fff088->pfnWaitForWorker = WaitForWorkerThread;
        DAT_145fff088->pfnSignalWorker = SignalWorkerFromOtherThread;
    }
}
}   // namespace f4m_1400e3840

// @f4 0x1400e3b80
namespace f4m_1400e3b80 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw()
      : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

  uint32_t saved;
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (apObject)
      apObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &aRhs) { return *this = aRhs.m_pObject; }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
};

class Actor : public TESObjectREFR {
public:
  char pad_0030[0x410];
  unsigned int uiMoreFlags; // 0x440
  bool GetFlag5() const { return (uiMoreFlags >> 5) & 1; }
};
inline Actor *TESObjectREFR::AsActor() {
  return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
extern Actor *DAT_1459d6fd0;
extern bool DAT_143733ce0;

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };
class TESNPC;

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      delete this;
  }
};

class BSFaceGenPendingHeadData : public QueuedFile {
public:
  BSFaceGenPendingHeadData(TESNPC *, ObjectRefHandle, bool, bool, bool,
                           IO_TASK_PRIORITY, QueuedFile *);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }

  TESNPC *pNPC;
  ObjectRefHandle hRef;
  char pad_006c[0x17];
  bool bCancelled;
  bool bFaceChanged;
  char pad_0085[0x3];
};

class QueuedHead : public BSFaceGenPendingHeadData {
public:
  QueuedHead(TESNPC *apNPC, ObjectRefHandle ahRef, bool abA, bool abB, bool abC,
             IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : BSFaceGenPendingHeadData(apNPC, ahRef, abA, abB, abC, aePriority,
                                 apParent),
        bGeneticsApplied(false), bCustomMorphsApplied(false) {}
  virtual bool TryCompleteTask();

  bool bGeneticsApplied;
  bool bCustomMorphsApplied;
};

class ModelLoader {
public:
  void QueueHead(ObjectRefHandle ahActor, NiPointer<QueuedHead> &aspQueuedHead,
                 IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
};

// src: PC_PDB_2019 0x1400e3b80
void ModelLoader::QueueHead(ObjectRefHandle ahActor,
                            NiPointer<QueuedHead> &aspQueuedHead,
                            IO_TASK_PRIORITY aePriority,
                            QueuedFile *apParent) {
  ScopedMemoryContext scope(0x4f);
  NiPointer<TESObjectREFR> spref;
  RefManager::GetSmartPointer(ahActor, spref);
  bool bIsActorFlagged = spref->AsActor() && static_cast<Actor *>(spref.m_pObject)->GetFlag5();
  bool bLoadNow = (spref->AsActor() && spref.m_pObject == DAT_1459d6fd0) ||
                  !DAT_143733ce0;
  NiPointer<QueuedHead> spQueuedHead(new QueuedHead(
      0, ahActor, bIsActorFlagged, true, bLoadNow, aePriority, apParent));
  spQueuedHead->QueueMe();
  aspQueuedHead = spQueuedHead;
}
}   // namespace f4m_1400e3b80
