#include "BSSpinLock.h"
#include "BSTArray.h"
struct CRITICAL_SECTION {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owningThread, *lockSemaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void __stdcall
InitializeCriticalSection(CRITICAL_SECTION *);
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
inline void *allocate(size_t size, unsigned align, bool aligned) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980, size, align, aligned);
}
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct IOArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  IOArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
};
template <class Event> struct BSTEventSource {
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } lock;
  IOArray sinks, pendingAdd, pendingRemove;
  bool notifying;
  BSTEventSource() : lock(), notifying(false) {}
};
enum BSTaskManagerWaitAction { Wait };
struct BSTaskManagerTaskCycleComleteEvent;
template <class T> class BSTAtomicValue {
public:
  T Value;
  BSTAtomicValue(T initial) : Value(initial) {}
};
struct IOManagerThread;
extern bool FUN_141b15a30(IOManagerThread *, int, const char *);
extern void FUN_141b6d6e0(unsigned);
typedef void (*RequestQueuedCB)();
extern RequestQueuedCB FUN_141b6d670(RequestQueuedCB);
struct SystemTaskLock {
  CRITICAL_SECTION lock;
  SystemTaskLock() { InitializeCriticalSection(&lock); }
};
class IOManager : BSTEventSource<BSTaskManagerWaitAction>,
                  BSTEventSource<BSTaskManagerTaskCycleComleteEvent> {
public:
  virtual ~IOManager();
  IOManager();
  static void OnRequestQueuedCB();
  struct ProcessQueue {
    char state[0x1280];
    ProcessQueue();
  };
  char queueAlignment[0x48];
  ProcessQueue PostProcessQueue;
  IOArray ResourceDBA;
  SystemTaskLock SystemTaskProt;
  IOManagerThread *pThread;
  volatile int *pBucketCounts;
  void *pSchedRoot, *pSchedLowest, *pSystemTasks, *pGetExternalCountCallback,
      *pUpdateQueueCallback, *pUpdateSecondaryQueueCallback,
      *pLoadQueuedPriorityCallback, *pLoadQueuedPriorityStartedCallback,
      *pPauseCallback, *pResumeCallback;
  unsigned iIOManagerThreadID, eLoadingQueuedPriority;
  const unsigned uiNumTaskBuckets;
  volatile unsigned uiBucketCountTotal, uiQueuedCount;
  BSTAtomicValue<unsigned> Ctrl;
  bool bTasksPaused;
};
struct IOManagerThread {
  char threadState[0x40];
  unsigned threadID;
  char processState[0x100 - 0x44];
  IOManagerThread(IOManager *);
  static void *operator new(size_t size) throw() {
    return allocate(size, 0x40, true);
  }
};
inline void *operator new[](size_t size) throw() {
  return allocate(size, 0, false);
}
// src: PC_PDB_2019 0x141ca2cf0
IOManager::IOManager()
    : pThread(0), pBucketCounts(0), pSchedRoot(0), pSchedLowest(0),
      pSystemTasks(0), pGetExternalCountCallback(0), pUpdateQueueCallback(0),
      pUpdateSecondaryQueueCallback(0), pLoadQueuedPriorityCallback(0),
      pPauseCallback(0), pResumeCallback(0), eLoadingQueuedPriority(6),
      uiNumTaskBuckets(30), uiBucketCountTotal(0), uiQueuedCount(0), Ctrl(0),
      bTasksPaused(false) {
  pBucketCounts = new int[uiNumTaskBuckets];
  memset(const_cast<int *>(pBucketCounts), 0, uiNumTaskBuckets * sizeof(int));
  pThread = new IOManagerThread(this);
  FUN_141b15a30(pThread, 0x40000, "IOManager");
  iIOManagerThreadID = pThread->threadID;
  FUN_141b6d6e0(iIOManagerThreadID);
  FUN_141b6d670(OnRequestQueuedCB);
}
