// src/f4staging/f4blk_140180000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x14018c160
namespace f4m_14018c160 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor;
typedef BSPointerHandle<Actor> ActorHandle;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR* apRef);

    uint8_t unk00[0x44];
    uint8_t cCellState;  // 44
};

namespace DeferredDeleter {
    void Add(const ObjectRefHandle& ahRef);
}

class ExtraDataList;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void RemoveChange(uint32_t auiChangeFlags);
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual void Virtual046();
    virtual void Virtual047();
    virtual void Virtual048();
    virtual void Virtual049();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void Virtual052();
    virtual void Virtual053();
    virtual void Virtual054();
    virtual void Virtual055();
    virtual void Virtual056();
    virtual void Virtual057();
    virtual void Virtual058();
    virtual void Virtual059();
    virtual void Virtual060();
    virtual void Virtual061();
    virtual void Virtual062();
    virtual void Virtual063();
    virtual void Virtual064();
    virtual void Virtual065();
    virtual void Virtual066();
    virtual void Virtual067();
    virtual void Virtual068();
    virtual void Virtual069();
    virtual void Virtual070();
    virtual void Virtual071();
    virtual void Virtual072();
    virtual void Virtual073();
    virtual void Virtual074();
    virtual void Virtual075();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual void Virtual078();
    virtual void Virtual079();
    virtual void Virtual080();
    virtual void Virtual081();
    virtual void Virtual082();
    virtual void Virtual083();
    virtual void Virtual084();
    virtual void Virtual085();
    virtual void Virtual086();
    virtual void Virtual087();
    virtual void Virtual088();
    virtual bool CanBePromoted();
    virtual void Virtual090();
    virtual void Virtual091();
    virtual void Virtual092();
    virtual void Virtual093();
    virtual void Virtual094();
    virtual void Virtual095();
    virtual void Virtual096();
    virtual void Virtual097();
    virtual void Virtual098();
    virtual void Virtual099();
    virtual void Virtual100();
    virtual void Virtual101();
    virtual void Virtual102();
    virtual void Virtual103();
    virtual void Virtual104();
    virtual void Virtual105();
    virtual void Virtual106();
    virtual void Virtual107();
    virtual void Virtual108();
    virtual void Virtual109();
    virtual void Virtual110();
    virtual void Virtual111();
    virtual void Virtual112();
    virtual void Virtual113();
    virtual void Virtual114();
    virtual void Virtual115();
    virtual void Virtual116();
    virtual void Virtual117();
    virtual void Virtual118();
    virtual void Virtual119();
    virtual void Virtual120();
    virtual void Virtual121();
    virtual void Virtual122();
    virtual void Virtual123();
    virtual void Virtual124();
    virtual void Virtual125();
    virtual void Virtual126();
    virtual void Virtual127();
    virtual void Virtual128();
    virtual void Virtual129();
    virtual void Virtual130();
    virtual void Virtual131();
    virtual void Virtual132();
    virtual void Virtual133();
    virtual void Virtual134();
    virtual void Virtual135();
    virtual void Virtual136();
    virtual void Virtual137();
    virtual void Virtual138();
    virtual void Virtual139();
    virtual void* Get3D() const;

    uint8_t unk08[0x10 - 0x08];
    uint32_t uiFormFlags;  // 10
    uint32_t uiFormID;     // 14
    uint16_t usInGameFormFlags;  // 18
    uint8_t ucFormType;    // 1A

    bool IsCreated() const { return usInGameFormFlags & 1; }
};

enum {
    kFormType_ACHR = 0x41,
    kFormType_QUST = 0x3F
};

// src: PC_PDB_2019 (class and member names).  Layout from the 2019 symbols.
class TESObjectREFR : public TESForm {
public:
    void SetRefPersists(bool abPersists);
    bool GetPermanentlyPersistent() const;
    void EnsureStartingPosition();

    ObjectRefHandle GetHandle();

    uint8_t unk20[0xB8 - 0x20];
    TESObjectCELL* pParentCell;  // B8
    uint8_t unkC0[0x100 - 0xC0];
    ExtraDataList* pExtraList;   // 100
    uint8_t unk108[0x10A - 0x108];
    uint8_t eModelState;         // 10A
};

// src: PC_PDB_2019 (class and member names)
class Actor : public TESObjectREFR {
public:
    ActorHandle GetActorHandle();
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void AddPromotedRefOwner(TESForm* apOwner);
    bool RemovePromotedRefOwner(TESForm* apOwner);
};

// src: PC_PDB_2019 (class and member names)
class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm);
    void UnloadForm(TESForm* apForm, bool abForce);

    bool GetBit1() const { return (uiGlobalFlags >> 1) & 1; }
    bool GetBit3() const { return (uiGlobalFlags >> 3) & 1; }

    uint8_t unk000[0x360];
    uint32_t uiGlobalFlags;  // 360
};

// src: PC_PDB_2019 (class and member names)
class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (class and member names)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    void RemoveAt(unsigned int auiIndex)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

extern BGSSaveLoadGame* DAT_145a73360;  // the save/load manager
extern BSSpinLock DAT_1458d46d0;         // guards the promoted references
extern BSTArray<BSTTuple<ActorHandle, TESForm*>, BSTArrayHeapAllocator> DAT_1458d46d8;  // promoted actors and owners

// Records an actor's owner in the promoted-actor list (unnamed in the shared symbol map)
void FUN_14018d390(BSTArray<BSTTuple<ActorHandle, TESForm*>, BSTArrayHeapAllocator>* apList, const ActorHandle& ahActor,
                   TESForm* apOwner);

// src: PC_PDB_2019 (class and member names)
class BGSDynamicPersistenceManager {
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abAllowActors);
};

// src: PC_PDB_2019 0x14018c160
bool BGSDynamicPersistenceManager::DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abAllowActors)
{
    bool bStillPromoted = true;
    if (apRef && apRef->CanBePromoted()) {
        ScopedMemoryContext context(100);
        BSAutoLock<BSSpinLock> kLocker(DAT_1458d46d0);
        Actor* pActor = apRef->ucFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : nullptr;
        if (pActor && !abAllowActors && (!DAT_145a73360->GetBit1() || DAT_145a73360->GetBit3())) {
            FUN_14018d390(&DAT_1458d46d8, pActor->GetActorHandle(), apOwner);
        } else if (apRef->pExtraList->RemovePromotedRefOwner(apOwner)) {
            apRef->RemoveChange(0x2000000);
            bool bDelete = false;
            if (!apRef->GetPermanentlyPersistent()) {
                if (apRef->IsCreated() && !apRef->Get3D()) {
                    if (apRef->eModelState != 1) {
                        bDelete = true;
                    }
                }
                TESObjectCELL* pCell = apRef->pParentCell;
                if (!pCell || pCell->cCellState == 0) {
                    DAT_145a73360->UnloadForm(apRef, false);
                    bDelete = true;
                }
                apRef->SetRefPersists(false);
                if (bDelete) {
                    if (apRef->pParentCell) {
                        apRef->pParentCell->RemoveReference(apRef);
                    }
                    DeferredDeleter::Add(apRef->GetHandle());
                }
                bStillPromoted = false;
            }
        }
    }
    return !bStillPromoted;
}
}   // namespace f4m_14018c160

// @f4 0x14018c340
namespace f4m_14018c340 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
    void clear()
    {
        if (data)
            size = 0;
    }
};

// src: reasoned name (an actor queued for demotion and the form that owns its persistence)
struct QueuedActorDemote
{
    BSPointerHandle<Actor> hActor;  // 00
    TESForm* pOwner;                // 08
};

// src: PC_PDB_2019 (PromoteLock)
extern BSSpinLock DAT_1458d46d0;
// src: PC_PDB_2019 (QueuedActorDemoteA)
extern BSTArray<QueuedActorDemote> DAT_1458d46d8;

// src: reasoned name (the lock policy of the queue's guard: locks through BSSpinLock::Lock and releases with the
// engine's unlock written out in place, which drops the count and clears the owner when it reaches zero)
template <class T>
struct InlineUnlockPolicy
{
    static void Lock(T& arLock) { arLock.Lock(); }
    static void Unlock(T& arLock)
    {
        const uint32_t uiCount = arLock.lockCount;
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0)
        {
            arLock.owningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arLock.lockCount,
                static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        }
        else
        {
            _InterlockedDecrement((long*)&arLock.lockCount);
        }
    }
};

// src: PC_PDB_2019 (BGSDynamicPersistenceManager; 0x28 bytes, only the functions used here)
class BGSDynamicPersistenceManager
{
public:
    // src: PC_PDB_2019 0x14018c160
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abForce);
    void DemoteQueuedActors();
};

// src: PC_PDB_2019 0x14018c340
// Demotes every queued actor that still exists, then empties the queue.
void BGSDynamicPersistenceManager::DemoteQueuedActors()
{
    if (DAT_1458d46d8.size)
    {
        // Hold the promotion lock while the queue is processed.
        BSAutoLock<BSSpinLock, InlineUnlockPolicy> lock(DAT_1458d46d0);
        for (uint32_t i = 0; i < DAT_1458d46d8.size; ++i)
        {
            // Look the actor up by its handle.
            // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
            // handed straight to GetSmartPointer compiles to different code (16 bytes shorter).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(DAT_1458d46d8[i].hActor));
            // Demote it with the form that owns it; the holder drops the reference afterwards.
            if (spactor)
                DemoteReference(spactor, DAT_1458d46d8[i].pOwner, true);
        }
        // Empty the queue.
        DAT_1458d46d8.clear();
    }
}
}   // namespace f4m_14018c340

// @f4 0x14018c5b0
namespace f4m_14018c5b0 {
class IOManager;
extern IOManager *DAT_145fff088;
enum BS_TASK_STATE : long { TASK_QUEUED = 0, TASK_FINISHED = 5 };
class IOTask {
public:
  virtual ~IOTask();
  unsigned __int64 iKey;
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  volatile long iRefCount;
  BS_TASK_STATE eState;
  const bool bPausable;
  void DecRef() {
    unsigned count = _InterlockedDecrement(&iRefCount);
    if (count == 0)
      delete this;
  }
};
extern bool FUN_141ca35a0(IOManager *, IOTask *, void *);
extern void FUN_141ca3710(IOManager *, IOTask *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned);
extern char DAT_142c49db8[], DAT_142c496c8[];
class QueuedPromoteReferencesTask : public IOTask {};
struct TaskPtr {
  QueuedPromoteReferencesTask *ptr;
  TaskPtr(const TaskPtr &other) : ptr(other.ptr) {
    QueuedPromoteReferencesTask *task = other.ptr;
    if (task)
      _InterlockedIncrement(&task->iRefCount);
    ptr = task;
  }
  ~TaskPtr() {
    QueuedPromoteReferencesTask *task = ptr;
    if (task)
      task->DecRef();
  }
};
struct HeapTasks : BSTArrayHeapAllocator, BSTArrayBase {};
extern unsigned FUN_14018e780(HeapTasks *, const TaskPtr &);
struct BSScrapArrayAllocator {
  void *heap;
  TaskPtr *data;
  unsigned capacity;
  void Deallocate();
};

struct ArrayIteratorBase {
  ~ArrayIteratorBase() {}
};
template <class T> struct ArrayIterator : ArrayIteratorBase {
  T *p;
  ArrayIterator(T *p) : p(p) {}
  T &operator*() const { return *p; }
  T *operator->() const { return p; }
  bool operator!=(T *other) const { return p != other; }
  ArrayIterator &operator++() {
    ++p;
    return *this;
  }
};
struct ScrapTasks;
extern void FUN_14018d220(ScrapTasks *, const HeapTasks &);
struct ScrapTasks : BSScrapArrayAllocator, BSTArrayBase {
  struct Functor {
    const void *table;
    BSScrapArrayAllocator *alloc;
  };
  ScrapTasks(unsigned n) {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
    Functor f = {DAT_142c49db8, this};
    FUN_141b10d50(this, &f, n, 8);
  }
  ScrapTasks(const HeapTasks &array) { FUN_14018d220(this, array); }
  ~ScrapTasks() {
    if (data) {
      TaskPtr *p = data;
      if (size) {
        size_t n = size;
        do {
          p->~TaskPtr();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  ArrayIterator<TaskPtr> begin() const {
    TaskPtr *start = data;
    if (!size)
      start = 0;
    return start;
  }
  TaskPtr *end() const {
    if (!size)
      return 0;
    return data + size;
  }
  void add(const TaskPtr &value) {
    Functor f = {DAT_142c49db8, this};
    unsigned i =
        AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f), capacity, 8);
    f.table = DAT_142c496c8;
    if (i != ~0u)
      new (data + i) TaskPtr(value);
  }
};
class BGSDynamicPersistenceManager {
public:
  HeapTasks TaskArray;
  BSSpinLock TaskArrayLock;
  volatile long iPauseCount;
  void Pause();
};
// src: PC_PDB_2019 0x14018c5b0
void BGSDynamicPersistenceManager::Pause() {
  if (_InterlockedIncrement(&iPauseCount) != 1)
    return;
  ScrapTasks runningTaskArray(TaskArray.size);
  {
    TaskArrayLock.Lock();
    ScrapTasks currentTaskArray(TaskArray);
    TaskArrayLock.Unlock();
    auto it = currentTaskArray.begin();
    TaskPtr *end = currentTaskArray.end();
    for (; it != end; ++it) {
      TaskPtr &task = *it;
      if (FUN_141ca35a0(DAT_145fff088, task.ptr, 0)) {
        IOTask *current = task.ptr;
        BS_TASK_STATE state = current->eState;
        if (state != TASK_FINISHED) {
          _InterlockedCompareExchange(
              reinterpret_cast<long *>(&current->eState), TASK_QUEUED, state);
          BSAutoLock<BSSpinLock> guard(TaskArrayLock);
          FUN_14018e780(&TaskArray, task);
          continue;
        }
      }
      runningTaskArray.add(task);
    }
  }
  auto wait = runningTaskArray.begin();
  TaskPtr *last = runningTaskArray.end();
  for (; wait != last; ++wait)
    FUN_141ca3710(DAT_145fff088, wait->ptr);
}
}   // namespace f4m_14018c5b0
