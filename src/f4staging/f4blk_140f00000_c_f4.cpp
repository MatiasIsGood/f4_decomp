// src/f4staging/f4blk_140f00000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140f0c0d0
namespace f4m_140f0c0d0 {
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
class Actor : public TESObjectREFR {};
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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> RefHandle;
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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> RefManager;
class Actor;
class BGSAIOperationsMeter;
class MenuTopicManager;
class ProcessLists;
extern void FUN_1406a2d60(BGSAIOperationsMeter *self);
extern void FUN_140f118b0(ProcessLists *self);
extern void FUN_140f07150(ProcessLists *self);
extern void FUN_140f0bd00(ProcessLists *self, class Actor *apActor,
                          bool abOnlyPackages, float afTimeDelta);
extern void FUN_140e34ac0();
extern void FUN_140f058c0(ProcessLists *self, float afDeltaTime);
extern void FUN_140e34ad0();
extern void FUN_140ca32e0(MenuTopicManager *self);

extern BGSAIOperationsMeter *DAT_145a01710;
extern MenuTopicManager *DAT_1458ceb30;
extern float DAT_145b5b6d0;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<RefHandle> Iterator;
  Iterator begin() const {
    RefHandle *first = nullptr;
    if (size)
      first = static_cast<RefHandle *>(data);
    return Iterator(first);
  }
  Iterator end() const {
    RefHandle *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<RefHandle *>(data) + size;
    return Iterator(last);
  }
};
class ProcessLists {
  char processState[64];
  ActorHandleArray HighActorHandleArray;
  char otherProcessLists[444];
  bool bRunSchedules;

public:
  void RunActorUpdates(float afTimeDelta, bool abOnlyPackages);
};

// src: PC_PDB_2019 0x140f0c0d0
void ProcessLists::RunActorUpdates(float afTimeDelta, bool abOnlyPackages) {
  ScopedMemoryContext context(109);
  FUN_1406a2d60(DAT_145a01710);
  FUN_140f118b0(this);
  if (bRunSchedules) {
    FUN_140f07150(this);
    if (afTimeDelta > 0.0f) {
      for (auto hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        RefManager::GetSmartPointer(hactor, spactor);
        if (spactor.ptr)
          FUN_140f0bd00(this, spactor.ptr, abOnlyPackages, afTimeDelta);
      }
    }
    FUN_140e34ac0();
    FUN_140f058c0(this, DAT_145b5b6d0);
    FUN_140e34ad0();
    FUN_140ca32e0(DAT_1458ceb30);
  }
}
}   // namespace f4m_140f0c0d0

// @f4 0x140f0c260
namespace f4m_140f0c260 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = -1;
        count = _InterlockedExchangeAdd(&uiRefCount, count) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long uiRefCount;
};

class TESObjectREFR
{
public:
    char reserved[0x20];
    BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->handleRef.DecRefCount();
    }

private:
    T* pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

private:
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T items[N];
        Page* pNext;
    };

public:
    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T& operator*() const { return *pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->items + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->items;
            }
            return *this;
        }

        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0)
    {}
    ~BSTObjectArena();

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->items + N && pTail->pNext)
            p = pTail->pNext->items;
        return iterator(p, 0);
    }

    bool empty() const { return uiSize == 0; }

private:
    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

namespace BSJobs
{
    enum SyncType
    {
        kSyncStart = 1,
        kSyncEnd = 2
    };

    class JobList
    {
    public:
        void InsertSyncPoint(SyncType aeType);
    };
}

class ProcessLists
{
public:
    void QueueActorProcesses(BSJobs::JobList& arProcessJobList, BSJobs::JobList& arSGUpdateJobList);
    void UpdateReferenceMuzzleFlashes(BSJobs::JobList& arSGUpdateJobList, float afDelta);

private:
    char reserved[0x216];
    bool bRunAnimations;
};

class VATS
{
public:
    float GetUpdateMult(const TESObjectREFR* apReference) const;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

typedef BSTObjectArena<BSPointerHandle<Actor>, BSTObjectArenaScrapAlloc, 32> ActorHandleArena;

struct ActorJobAdder
{
    ProcessLists* pLists;
    BSJobs::JobList& rProcessJobs;
    BSJobs::JobList& rSGUpdateJobs;
};

struct GatherDependentActors
{
    ActorHandleArena& rHandles;
    ActorJobAdder& rAddJobs;
};

struct VisitReferenceHandle
{
    const GatherDependentActors& rGather;
};

class ReferenceHandleTable
{
public:
    void ForEach(const GatherDependentActors& arGather) const;
};

struct DependentReferenceIndex
{
    BSReadWriteLock lock;
    char lockState[0xf];
    ReferenceHandleTable handles;
};

struct ReferenceRegistry
{
    char reserved[0xe0];
    DependentReferenceIndex dependentReferences;
};

extern "C" ReferenceRegistry* DAT_1459d64c8;
extern "C" VATS* DAT_1458e2a30;
extern "C" float DAT_145b5b6d0;

void FUN_140f16910(const ReferenceHandleTable* apHandles, const VisitReferenceHandle& arVisit);
void FUN_140f12780(const ActorJobAdder* apAddJobs, const NiPointer<Actor>& arActor);

inline void ReferenceHandleTable::ForEach(const GatherDependentActors& arGather) const
{
    VisitReferenceHandle visit = { arGather };
    FUN_140f16910(this, visit);
}

// src: PC_PDB_2019 0x140f0c260
void ProcessLists::QueueActorProcesses(BSJobs::JobList& arProcessJobList, BSJobs::JobList& arSGUpdateJobList)
{
    ActorJobAdder addJobs = { this, arProcessJobList, arSGUpdateJobList };
    if (!bRunAnimations)
        return;

    ActorHandleArena dependentA;
    GatherDependentActors gather = { dependentA, addJobs };
    {
        DependentReferenceIndex& index = DAT_1459d64c8->dependentReferences;
        BSAutoReadLock lock(&index.lock);
        index.handles.ForEach(gather);
    }

    if (!dependentA.empty()) {
        arProcessJobList.InsertSyncPoint(BSJobs::kSyncStart);
        arProcessJobList.InsertSyncPoint(BSJobs::kSyncEnd);
        arSGUpdateJobList.InsertSyncPoint(BSJobs::kSyncStart);
        arSGUpdateJobList.InsertSyncPoint(BSJobs::kSyncEnd);
        for (const BSPointerHandle<Actor>& handle : dependentA) {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
            FUN_140f12780(&addJobs, spactor);
        }
    }

    const float fFrameTime = DAT_145b5b6d0;
    const float fDelta = fFrameTime * DAT_1458e2a30->GetUpdateMult(0);
    UpdateReferenceMuzzleFlashes(arSGUpdateJobList, fDelta);
}
}   // namespace f4m_140f0c260
