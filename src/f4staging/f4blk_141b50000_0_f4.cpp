// src/f4staging/f4blk_141b50000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x141b503d0
namespace f4m_141b503d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141b503d0
{
    explicit ScopedMemoryContext_141b503d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141b503d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Triple_141b503d0
{
    void* a;
    void* b;
    void* c;
};
struct TripleArray_141b503d0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10
};
struct Holder_141b503d0
{
    TripleArray_141b503d0* array;
    void FUN_141b503d0(void* a, void* b, void* c);
};
void Holder_141b503d0::FUN_141b503d0(void* a, void* b, void* c)
{
//@@BODY
    TripleArray_141b503d0* self = array;
    ScopedMemoryContext_141b503d0 scope(0x56);
    uint32_t cap = self->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, cap, sizeof(Triple_141b503d0));
    Triple_141b503d0* item = (Triple_141b503d0*)self->data + index;
    item->a = a;
    item->b = b;
    item->c = c;
}
}   // namespace f4m_141b503d0

// @f4 0x141b50830
namespace f4m_141b50830 {
extern "C" {
__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *) throw();
__declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *) throw();
__declspec(dllimport) unsigned long __stdcall GetLastError() throw();
}

struct CACHE_DESCRIPTOR {
  unsigned char Level;
  unsigned char Associativity;
  unsigned short LineSize;
  unsigned long Size;
  int Type;
};
struct SYSTEM_LOGICAL_PROCESSOR_INFORMATION {
  unsigned __int64 ProcessorMask;
  int Relationship;
  union {
    CACHE_DESCRIPTOR Cache;
    unsigned __int64 Reserved[2];
  };
};
typedef int(__stdcall *GLPI)(SYSTEM_LOGICAL_PROCESSOR_INFORMATION *,
                             unsigned long *);

class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired) throw();
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();
  friend MemoryManager &GetMemoryManager() throw();

protected:
  static void UpdateInitState(char *apInstanceBuffer,
                              unsigned int *apuiInitFence) throw();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() throw() {
  if (DAT_1438cce00 != 2)
    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *(MemoryManager *)DAT_1438cc980;
}
__forceinline void *bsmalloc(unsigned __int64 size) throw() {
  return GetMemoryManager().Allocate(size, 0, false);
}
__forceinline void bsfree(void *p) throw() {
  GetMemoryManager().Deallocate(p, false);
}

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace BSJobs {
struct cacheInfo_t {
  int count;
  unsigned int associativity;
  unsigned int lineSize;
  unsigned int size;
};
struct cpuInfo_t {
  int numPhysicalPackages;
  int numProcessorCores;
  int numLogicalProcessors;
  int numNUMANodes;
  cacheInfo_t cache[3];
};
unsigned int CountSetBits(unsigned __int64 bitMask) throw();

// src: PC_PDB_2019 0x141b50830
bool GetCPUInfo(cpuInfo_t &cpuInfo) {
  MemoryContext context(0x56);
  memset((unsigned __int64 *)&cpuInfo, 0, sizeof(cpuInfo));
  SYSTEM_LOGICAL_PROCESSOR_INFORMATION *buffer = 0;
  unsigned long returnLength = 0;
  unsigned int byteOffset = 0;
  GLPI glpi = (GLPI)GetProcAddress(GetModuleHandleA("kernel32"),
                                   "GetLogicalProcessorInformation");
  if (!glpi)
    return false;
  bool done = false;
  while (!done) {
    if (glpi(buffer, &returnLength)) {
      done = true;
    } else {
      if (GetLastError() != 0x7a)
        return false;
      if (buffer)
        bsfree(buffer);
      buffer = (SYSTEM_LOGICAL_PROCESSOR_INFORMATION *)bsmalloc(returnLength);
    }
  }
  SYSTEM_LOGICAL_PROCESSOR_INFORMATION *ptr = buffer;
  unsigned __int64 length = returnLength;
  while (byteOffset + sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION) <= length) {
    switch (ptr->Relationship) {
    case 0:
      cpuInfo.numProcessorCores++;
      cpuInfo.numLogicalProcessors += CountSetBits(ptr->ProcessorMask);
      break;
    case 1:
      cpuInfo.numNUMANodes++;
      break;
    case 2: {
      CACHE_DESCRIPTOR *Cache = &ptr->Cache;
      if (Cache->Level >= 1 && Cache->Level <= 3) {
        int idx = Cache->Level - 1;
        if (cpuInfo.cache[idx].count > 0) {
          cpuInfo.cache[idx].count++;
        } else {
          cpuInfo.cache[idx].associativity = Cache->Associativity;
          cpuInfo.cache[idx].lineSize = Cache->LineSize;
          cpuInfo.cache[idx].size = Cache->Size;
        }
      }
    } break;
    case 3:
      cpuInfo.numPhysicalPackages++;
      break;
    }
    byteOffset += sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION);
    ptr++;
  }
  bsfree(buffer);
  return true;
}
} // namespace BSJobs
}   // namespace f4m_141b50830

// @f4 0x141b50a90
namespace f4m_141b50a90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141b50a90
{
    explicit ScopedMemoryContext_141b50a90(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141b50a90() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Triple_141b50a90
{
    void* a;
    void* b;
    void* c;
};
struct TripleArray_141b50a90 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10
    void FUN_141b50a90(void* a, void* b, void* c);
};
void TripleArray_141b50a90::FUN_141b50a90(void* a, void* b, void* c)
{
    ScopedMemoryContext_141b50a90 scope(0x56);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Triple_141b50a90));
    Triple_141b50a90* item = (Triple_141b50a90*)data + index;
    item->a = a;
    item->b = b;
    item->c = c;
}
}   // namespace f4m_141b50a90

// @f4 0x141b50b40
namespace f4m_141b50b40 {
// Adds a sync point to a job list: a signal job closing the current group, or a wait job after a signal.

// Files the thread's allocations under one memory context for the life of the object.
class ScopedMemoryContext_
{
public:
    explicit ScopedMemoryContext_(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_() { DAT_146a8c9c0 = uiOldContext; }

    uint32_t uiOldContext;
};

template <class T>
class BSTAtomicValue
{
public:
    BSTAtomicValue() : value(0) {}
    BSTAtomicValue& operator=(T aValue) { value = aValue; return *this; }

    T value;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;

    template <class U>
    uint32_t Add(U aItem);

    uint32_t AddDefault_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T();
        return uiIndex;
    }
    uint32_t AddUninitialized_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, capacity, sizeof(T));
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

class BSEventFlag;
extern char DAT_141b53380;
extern char DAT_145be8080;
extern char DAT_145be8084;

namespace BSJobs
{
    enum SyncType
    {
        SYNC_NONE = 0,
        SYNC_SIGNAL = 1,
        SYNC_WAIT = 2
    };

    class JobListLocal
    {
    public:
        struct JobInstance
        {
            void* pJob;
            void* pData;
            const char* pName;
        };

        enum
        {
            FLAG_SIGNALLED = 0x4,
            FLAG_TERMINATED = 0x8,
            FLAG_STATIC_SIGNALS = 0x10
        };

        void InsertSyncPoint(SyncType aeSyncType);

        BSTArray<JobInstance> JobA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountAStatic;
        BSTArray<BSTAtomicValue<unsigned int> > StalledJobCountA;
        BSFixedString Name;
        BSEventFlag* ThreadSignOffEvent;
        BSTAtomicValue<__int64> lDoneGuards[4];
        BSTAtomicValue<__int64> CurrentJob;
        BSTAtomicValue<__int64> lNumThreadsSignedUp;
        BSTAtomicValue<__int64> lVersion;
        BSTAtomicValue<__int64>* lpWaitForGuard;
        BSEventFlag* pEventFlag;
        unsigned int NumSyncs;
        unsigned int LastSignalJob;
        unsigned int CurrentDoneGuard;
        unsigned int UsedThreads;
        unsigned int Flags;
        unsigned char OverallPriority;
    };
}

// src: PC_PDB_2019 0x141b50b40
void BSJobs::JobListLocal::InsertSyncPoint(BSJobs::SyncType aeSyncType)
{
    ScopedMemoryContext_ context(0x56);
    switch (aeSyncType)
    {
    case SYNC_SIGNAL:
        if (JobA.GetSize())
        {
            SignalJobCountA.Add(JobA.GetSize() - LastSignalJob);
            LastSignalJob = JobA.GetSize();
            JobInstance& rJob = JobA[JobA.AddUninitialized_()];
            rJob.pJob = &DAT_141b53380;
            rJob.pData = &DAT_145be8080;
            rJob.pName = "Signal";
            Flags |= FLAG_SIGNALLED;
        }
        break;
    case SYNC_WAIT:
        if (static_cast<unsigned char>(Flags >> 2) & 1)
        {
            JobInstance& rJob = JobA[JobA.AddUninitialized_()];
            rJob.pJob = &DAT_141b53380;
            rJob.pData = &DAT_145be8084;
            rJob.pName = "Sync";
            Flags &= ~FLAG_SIGNALLED;
            StalledJobCountA.Add(0);
            ++NumSyncs;
        }
        break;
    }
}
}   // namespace f4m_141b50b40
