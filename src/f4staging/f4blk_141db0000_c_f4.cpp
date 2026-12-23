// src/f4staging/f4blk_141db0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTEventSource.h"

// @f4 0x141dbc260
namespace f4m_141dbc260 {
class BSThread;

class hkMemorySystem {
public:
  enum FlagBits { kAll = 3 };
};
class bhkThreadMemoryRouter : public BSIntrusiveRefCounted {
public:
  char alignThreadMemory[4];
  char ThreadMemory[440];
  hkMemoryRouter Router;
  hkMemorySystem::FlagBits eMemFlags;
  BSFixedString Name;
  unsigned uiStackSize;
  int iThreadID;
  bool bInit;
  bhkThreadMemoryRouter(const BSFixedString &, unsigned, bool, hkMemorySystem::FlagBits);
  ~bhkThreadMemoryRouter();
  void Init();
  __forceinline void destroy() {
    this->~bhkThreadMemoryRouter();
    bhkThreadMemoryRouter::operator delete(this);
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
extern const BSFixedString DAT_1465442d8;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_145b07bd4;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void *);

// BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>: the game's assignment
// is out of line (FUN_141dbbbf0), the release is inline.
struct RouterPtr {
  bhkThreadMemoryRouter *p;
  RouterPtr() : p(0) {}
  void adopt(bhkThreadMemoryRouter *r) {
    if (r) {
      _InterlockedIncrement(reinterpret_cast<long *>(&r->uiRefCount));
      p = r;
    }
  }
};
// The assignment receives the addresses of the two pointer fields.
extern const RouterPtr &FUN_141dbbbf0(RouterPtr *, const RouterPtr *);
// BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter>, unsigned>
struct RouterEntry {
  RouterPtr router;
  unsigned worker;
  RouterEntry() : worker(0) {}
  RouterEntry &operator=(const RouterEntry &rhs) {
    if (&rhs != this) {
      FUN_141dbbbf0(&router, &rhs.router);
      worker = rhs.worker;
    }
    return *this;
  }
};
struct Bucket {
  const BSThread *key;
  RouterEntry value;
  Bucket *next;
};
struct RouterTableStorage {
  unsigned state;
  unsigned maskCapacity;
  unsigned freeCount;
  unsigned lastFree;
  Bucket *sentinel;
  Bucket inlineBuckets[128];
  Bucket *table;
};
extern RouterTableStorage DAT_143853c88;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct PreviousValue {};
// The table calls receive the storage and its current bucket array separately.
extern bool FUN_141dbb320(RouterTableStorage *, Bucket *, unsigned, const BSThread *const &,
                          const RouterEntry &, PreviousValue &);
extern void FUN_141dbc650(void *);
// BSTScatterTableKernel<...>::AlwaysMatchExtractValueFunctor: hands the removed value to the
// caller's pointer.
struct RemovedValue {
  bhkThreadMemoryRouter *router;
  unsigned worker;
  RemovedValue() : router(0) {}
};
struct AlwaysMatchExtractValueFunctor {
  RemovedValue *out;
};
extern bool FUN_141dbb070(RouterTableStorage *, Bucket *, unsigned, const BSThread *const &,
                          AlwaysMatchExtractValueFunctor &);
// `anonymous namespace'::UpdateDebugColor and bhkVisualDebugger::AddThread
extern void FUN_141dc9400();
namespace bhkVisualDebugger {
void AddThread();
}
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

static inline void acquire(BSNonReentrantSpinLock &lock) {
  SpinWait spin;
  while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0) != 0) {
    spin.wait();
  }
  _mm_mfence();
}
static inline void release(BSNonReentrantSpinLock &lock) {
  _mm_mfence();
  _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
}

extern BSNonReentrantSpinLock DAT_1465442d4;
struct BSThreadHash {
  static unsigned compute(const BSThread *const &key) {
    unsigned result;
    BSCRC32::GenerateCRC(result, reinterpret_cast<size_t>(key), 0);
    return result;
  }
};
struct RouterMap {
  static void remove(const BSThread *const &key, RemovedValue &removed) {
    const unsigned keyHash = BSThreadHash::compute(key);
    AlwaysMatchExtractValueFunctor extract;
    extract.out = &removed;
    FUN_141dbb070(&DAT_143853c88, DAT_143853c88.table, keyHash, key, extract);
  }
};
struct ScopedContext {
  unsigned previous;
  ScopedContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
  ~ScopedContext() { DAT_146a8c9c0 = previous; }
};

namespace BSThreadEvent {
struct ThreadEvent {
  const BSThread *pThread;
  unsigned eType; // 0: a thread started, 1: a thread ended
};
} // namespace BSThreadEvent
enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
class HavokThreadMemorySink : public BSTEventSink<BSThreadEvent::ThreadEvent> {
public:
  virtual BSEventNotifyControl ProcessEvent(const BSThreadEvent::ThreadEvent &aEvent,
                                            BSTEventSource<BSThreadEvent::ThreadEvent> *);
};

// src: PC_PDB_2019 0x141dbc260
BSEventNotifyControl
HavokThreadMemorySink::ProcessEvent(const BSThreadEvent::ThreadEvent &aEvent,
                                    BSTEventSource<BSThreadEvent::ThreadEvent> *) {
  ScopedContext scope(50);
  switch (aEvent.eType) {
  case 1: {
    FUN_141dc9400();
    RemovedValue removed;
    acquire(DAT_1465442d4);
    RouterMap::remove(aEvent.pThread, removed);
    release(DAT_1465442d4);
    bhkThreadMemoryRouter *released = removed.router;
    if (released && _InterlockedDecrement(reinterpret_cast<long *>(&released->uiRefCount)) == 0)
      released->destroy();
    break;
  }
  case 0: {
    _mm_setcsr(_mm_getcsr() | 0x8000);
    RouterEntry entry;
    acquire(DAT_1465442d4);
    unsigned hash = BSThreadHash::compute(aEvent.pThread);
    Bucket *found = 0;
    if (DAT_143853c88.table) {
      Bucket *b = DAT_143853c88.table + (hash & (DAT_143853c88.maskCapacity - 1));
      if (b && b->next)
        do {
          if (b->key == aEvent.pThread) {
            found = b;
            break;
          }
          b = b->next;
        } while (b && b != DAT_143853c88.sentinel);
    }
    const bool hasValue = found != 0;
    if (hasValue)
      entry = found->value;
    if (!hasValue) {
      bhkThreadMemoryRouter *router =
          new bhkThreadMemoryRouter(DAT_1465442d8, 0x5000, true, hkMemorySystem::kAll);
      entry.router.adopt(router);
      const unsigned keyHash = BSThreadHash::compute(aEvent.pThread);
      PreviousValue previousValue;
      while (!FUN_141dbb320(&DAT_143853c88, DAT_143853c88.table, keyHash, aEvent.pThread, entry,
                            previousValue))
        FUN_141dbc650(&DAT_143853c88);
    }
    release(DAT_1465442d4);
    bhkThreadMemoryRouter *router = entry.router.p;
    router->Init();
    if (entry.worker)
      TlsSetValue(DAT_145b07bd4,
                  reinterpret_cast<void *>(static_cast<__int64>(static_cast<int>(entry.worker))));
    bhkVisualDebugger::AddThread();
    // The decrement uses the pointer saved before Init. Destruction reads the entry again.
    if (router && _InterlockedDecrement(reinterpret_cast<long *>(&router->uiRefCount)) == 0)
      entry.router.p->destroy();
    break;
  }
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace f4m_141dbc260
