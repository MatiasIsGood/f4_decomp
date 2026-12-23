// src/f4staging/f4blk_140f50000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140f5f660
namespace f4m_140f5f660 {
// src: PC_PDB_2019 0x140f5f660
// Game/AI/Detection/DetectionListener.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

extern unsigned int DAT_145c08e70;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&DAT_145c08e70)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class ActorKnowledge;

class DetectionListener : public NiRefObject
{
public:
    virtual ~DetectionListener();
};

class DetectionCollector : public DetectionListener
{
public:
    DetectionCollector(unsigned int auiFlags);
    virtual ~DetectionCollector();

    BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> KnowledgeArray;
    unsigned int uiCount;
    unsigned int uiFlags;
};

DetectionCollector::DetectionCollector(unsigned int auiFlags) : uiCount(0), uiFlags(auiFlags)
{
}
}   // namespace f4m_140f5f660

// @f4 0x140f5f6d0
namespace f4m_140f5f6d0 {
extern volatile long DAT_145c08e70; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }

    uint32_t m_uiRefCount;
};

// The member destroyed by DetectionCollector's destructor.  src: reasoned
struct DetectionCollectorMember {
    void* data;
};

// destructor of the member
void FUN_140f5ead0(DetectionCollectorMember* member);

// src: RTTI (DetectionCollector)
class DetectionCollector : public NiRefObject {
public:
    virtual ~DetectionCollector();

    DetectionCollectorMember member;
};

// src: RTTI (DetectionCollector vtable, then NiRefObject's)
DetectionCollector::~DetectionCollector()
{
    FUN_140f5ead0(&member);
}
}   // namespace f4m_140f5f6d0

// @f4 0x140f5fba0
namespace f4m_140f5fba0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern float DAT_143845850, DAT_143845854, DAT_145ac7a08;
class MemoryManager;
class ScrapHeap;
extern void FUN_141b0f450(char *, unsigned *);
extern ScrapHeap *FUN_141b0e470(MemoryManager *);
extern void FUN_141b14720(ScrapHeap *);
extern void FUN_141b14730(ScrapHeap *);
extern __int64 FUN_141b158f0();
static inline ScrapHeap *GetThreadScrapHeap() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0e470(reinterpret_cast<MemoryManager *>(DAT_1438cc980));
}

typedef volatile long InterlockedCount;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  InterlockedCount refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (_InterlockedDecrement(&refCount) == 0)
      DeleteThis();
  }
};
class DetectionState : public NiRefObject {};
class AITimeStamp {
public:
  float fTimeStamp;
  float GetTime() const { return fTimeStamp; }
};
class ActorKnowledge : public NiRefObject {
public:
  char knowledgeState[0x18];
  DetectionState *spDetectionState;
  char listenerState[0x1c];
  AITimeStamp fDetectionQueuedTimeStamp;
  AITimeStamp GetQueuedTime() const { return fDetectionQueuedTimeStamp; }
  mutable BSSpinLock Lock;
};
class DetectionManager;
extern bool FUN_140f60dc0(void *, void *);
extern unsigned FUN_140f61820(void *, unsigned);
extern bool FUN_140f5d770(const ActorKnowledge *);
extern void FUN_140f60320(DetectionManager *, ActorKnowledge *);
extern void FUN_140f5d7b0(ActorKnowledge *, DetectionState *);

template <class T> struct DetectionArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned RemoveCount(unsigned index, unsigned count) const {
    unsigned n = size - index - count;
    return n < count ? n : count;
  }
  T **elements() { return static_cast<T **>(data); }
  void clear() {
    T **p = elements();
    if (p) {
      if (size) {
        size_t remaining = size;
        do {
          if (*p)
            (*p)->DecRefCount();
          ++p;
        } while (--remaining);
      }
      size = 0;
    }
  }
};
struct KnowledgeQueue : DetectionArray<ActorKnowledge> {};
static inline void Acquire(BSSpinLock &lock) {
  unsigned me = GetCurrentThreadId();

  if (lock.owningThread == me) {
    _InterlockedIncrement(
        reinterpret_cast<InterlockedCount *>(&lock.lockCount));
  } else {
    unsigned attempts = 0;
    while (_InterlockedCompareExchange(
        reinterpret_cast<InterlockedCount *>(&lock.lockCount), 1, 0)) {
      if (attempts < 10000) {
        ++attempts;
        Sleep(0);
      } else
        Sleep(1);
    }
    lock.owningThread = me;
    _mm_mfence();
  }
}
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  void Acquire(T *other) {
    if (other != ptr) {
      T *old = ptr;
      ptr = other;
      if (ptr)
        ptr->IncRefCount();
      if (old)
        old->DecRefCount();
    }
  }
};
class DetectionManager {
  KnowledgeQueue DetectionQueue;
  BSSpinLock DetectionQueueLock;
  DetectionArray<DetectionState> UpdatedDetectionStates, DetectionStateCache;

public:
  void RunDetection();
};

// src: PC_PDB_2019 0x140f5fba0
void DetectionManager::RunDetection() {
  MemoryContext context(112);
  FUN_141b14720(GetThreadScrapHeap());
  __int64 start = FUN_141b158f0();
  __int64 budget = static_cast<__int64>(DAT_143845850 * 2.0f);
  if (DetectionStateCache.size < 128)
    FUN_140f60dc0(&UpdatedDetectionStates, &DetectionStateCache);
  UpdatedDetectionStates.clear();
  bool done = DetectionQueue.size == 0;
  while (!done) {
    Acquire(DetectionQueueLock);
    NiPointer<ActorKnowledge> knowledge;
    if (DetectionQueue.size) {
      knowledge.Acquire(DetectionQueue.elements()[0]);
      float interval = knowledge->GetQueuedTime().GetTime() - DAT_145ac7a08;
      if (interval > 0 &&
          (FUN_141b158f0() - start) * DAT_143845854 > 0.5f - interval)
        done = true;
      else {
        if (DetectionQueue.size) {
          if (DetectionQueue.size == 1) {
            unsigned moved = DetectionQueue.RemoveCount(0, 1);
            if (DetectionQueue.elements()[0])
              DetectionQueue.elements()[0]->DecRefCount();
            DetectionQueue.MoveItems(DetectionQueue.data, 0,
                                     DetectionQueue.size - moved, moved,
                                     sizeof(ActorKnowledge *));
            --DetectionQueue.size;
          } else {
            ActorKnowledge **p = DetectionQueue.elements();
            unsigned last = DetectionQueue.size - 1;
            ActorKnowledge *&tail = p[last];
            ActorKnowledge *&first = p[0];
            ActorKnowledge *head = first;
            first = tail;
            tail = head;
            if (DetectionQueue.elements()[DetectionQueue.size - 1])
              DetectionQueue.elements()[DetectionQueue.size - 1]->DecRefCount();
            --DetectionQueue.size;
            FUN_140f61820(&DetectionQueue, 0);
          }
        }
      }
    } else
      done = true;
    DetectionQueueLock.Unlock();
    if (!done) {
      if (FUN_140f5d770(knowledge))
        FUN_140f60320(this, knowledge);
      else
        FUN_140f5d7b0(knowledge, knowledge->spDetectionState);
      done = FUN_141b158f0() - start > budget;
    }
  }
  FUN_141b14730(GetThreadScrapHeap());
}
}   // namespace f4m_140f5fba0
