// src/f4staging/f4blk_140190000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1401931c0
namespace f4m_1401931c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class NiNode;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
};
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool FUN_141b71b00(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

struct ResourceEntry : EntryBase {
  ResourceEntry *pNext;
  NiPointer<NiNode> Data;
  unsigned UserFlags;
  ResourceEntry(const ID &arID) : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  // Construction is conditional on the allocator returning a nonnull address.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct Cache {
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count, ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
};
struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  explicit CursorInitializer(SDirectory2::Cursor *&c) : cursor(c) {}
  void operator()(ResourceEntry &entry) const { SDirectory2::FUN_141b71b00(*cursor, entry.pStream); }
};
extern ResourceEntry DAT_1436d4100;
ResourceEntry **FUN_140198660(Cache *, const ID &, const ResourceEntry *);
ResourceEntry *FUN_140196950(Cache *, const ID &);
void FUN_140198020(Cache *);

// The cache lookup takes a cursor capture by reference as its third argument.
// @f4-second-body 0x140193a50
ResourceEntry *FUN_140193a50(Cache *cache, const ID &arID, const CursorInitializer &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140198660(cache, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      cache->Ctrl.decrement();
    } else if (slot && cache->Active + 1 < cache->MaxActive) {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_140196950(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 && cache->TombstoneCount > cache->TableSize / 2) {
        FUN_140198020(cache);
        Cache::insert(cache->ppTable, cache->TableSize, result);
      } else {
        *slot = result;
        cache->TombstoneCount -= reused;
      }
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    } else {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = cache->TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots =
          static_cast<ResourceEntry **>(FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &DAT_1436d4100)
          Cache::insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      Cache::insert(slots, count, result);
      FUN_141b7dbe0(cache->ppTable);
      cache->TableSize = count;
      cache->ppTable = slots;
      cache->TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      cache->MaxActive = limit < 16 ? 16 : limit;
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}

enum ErrorCode { Success, NotExist, Busy = 6 };
struct EntryHandle {
  ResourceEntry *pEntry;
};

struct EntryDBBase {
  char storage[0x80];
  Cache cache;
};
struct EntryDB {
  char databaseState[0x100];
  EntryDBBase base;
};
} // namespace BSResource
using namespace BSResource;
using BSResource::SDirectory2::Cursor;
extern EntryDB *DAT_1458cd0a0;
struct Reader {
  Cursor *pCursor;
  ~Reader();
};

struct ModelArgs {
  int eLODFadeMult;
  unsigned uiLoadLevel;
  unsigned char flags;
};
extern ModelArgs DAT_1458d4730;
extern unsigned DAT_1458d473c;
extern void DAT_142b59110();
extern void (*DAT_1436d8c38)();
namespace BSResource {
class IEntryDB {
public:
  static bool QCanRequestWait();
};
} // namespace BSResource
// AcquireIfExist receives the embedded cache and the resource ID.
extern ResourceEntry *FUN_140196000(Cache *cache, const ID &id);
// GetReader returns a single cursor with ownership transferred to the caller.
extern Reader FUN_141b71700();
namespace BSResource {
namespace SDirectory2 {
bool Exists(Cursor &cursor, const ID &id);
}
} // namespace BSResource
extern void FUN_141b715e0(Cursor *cursor);
inline Reader::~Reader() { FUN_141b715e0(pCursor); }
// The handle assignment and database methods receive the object first.
// RequestEntryAction writes its action through a 32-bit reference.
extern EntryHandle &FUN_140195840(EntryHandle *self, ResourceEntry *entry);
extern ErrorCode FUN_141b6d750(EntryDBBase *self, ResourceEntry *entry, unsigned &action, unsigned priority);
extern ErrorCode FUN_140197ac0(EntryDBBase *self, const char *name, ResourceEntry *entry, unsigned priority,
                               ModelArgs &args);
extern ErrorCode FUN_140198b90(EntryDB *db, EntryHandle &handle, bool flush, unsigned maxPriority);
extern ErrorCode FUN_140196c20(EntryDBBase *self, const char *name, ResourceEntry *entry, EntryHandle &handle,
                               ModelArgs &args, bool search);

static __forceinline ResourceEntry *AcquireEntry(Cache &cache, const ID &id) {
  ResourceEntry *entry = FUN_140196000(&cache, id);
  if (!entry) {
    Reader reader = FUN_141b71700();
    if (SDirectory2::Exists(*reader.pCursor, id)) {
      entry = FUN_140193a50(&cache, id, CursorInitializer(reader.pCursor));
    }
  }
  return entry;
}

static __forceinline ErrorCode RequestModel(EntryDBBase *db, const ID &id, EntryHandle &handle) {
  ErrorCode result = NotExist;
  ResourceEntry *entry = AcquireEntry(db->cache, id);
  if (entry) {
    if (handle.pEntry == entry)
      FUN_140195840(&handle, 0);
    unsigned action = 0;
    ErrorCode code = FUN_141b6d750(db, entry, action, 1);
    FUN_140195840(&handle, entry);
    if (action == 1)
      code = FUN_140197ac0(db, 0, entry, 1, DAT_1458d4730);
    result = code;
    if (code == Busy)
      DAT_1436d8c38();
  }
  return result;
}

static __forceinline ErrorCode DemandModel(EntryDBBase *db, const ID &id, EntryHandle &handle) {
  ErrorCode result = NotExist;
  ResourceEntry *entry = AcquireEntry(db->cache, id);
  if (entry) {
    if (handle.pEntry == entry)
      FUN_140195840(&handle, 0);
    result = FUN_140196c20(db, 0, entry, handle, DAT_1458d4730, false);
  }
  return result;
}

// Request the model and wait when allowed, otherwise load it synchronously.
ErrorCode FUN_1401931c0(const ID &id, EntryHandle &handle) {
  if (!(DAT_1458d473c & 1)) {
    DAT_1458d473c |= 1;
    DAT_1458d4730.eLODFadeMult = 0;
    DAT_1458d4730.uiLoadLevel = 3;
    DAT_1458d4730.flags = (DAT_1458d4730.flags & 0xe0) | 0x20;
    atexit(DAT_142b59110);
  }
  ErrorCode result;
  if (IEntryDB::QCanRequestWait()) {
    result = RequestModel(&DAT_1458cd0a0->base, id, handle);
    if (result == Busy)
      result = FUN_140198b90(DAT_1458cd0a0, handle, false, 7);
  } else {
    result = DemandModel(&DAT_1458cd0a0->base, id, handle);
  }
  return result;
}
}   // namespace f4m_1401931c0
