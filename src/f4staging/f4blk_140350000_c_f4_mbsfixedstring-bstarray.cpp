// src/f4staging/f4blk_140350000_c_f4_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include <utility>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14035cbc0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14035cbc0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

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
namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
  // The entry constructor only clears the two pointer slots.
  struct StorageType {
    NiNode *spNode;
    LoadTask *spOwner;
    StorageType() : spNode(0), spOwner(0) {}
  };
  struct ArgsType {
    int eLODFadeMult;
    unsigned uiLoadLevel;
    bool bPrepareAfterLoad : 1;
    bool bFaceGenModel : 1;
    bool bUseErrorMarker : 1;
    bool bPerformProcess : 1;
    bool bCreateFadeNode : 1;
    bool bLoadTextures : 1;
    LoadTask *spOwner;
  };
};
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
using BGSCombinedCellGeometryDB::ModelDB::DBTraits;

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
  DBTraits::StorageType Data;
  unsigned UserFlags;
  ResourceEntry(const ID &arID)
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  // Construction is conditional on the allocator returning a nonnull address.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct Cache {
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  char reserved[128 - 36];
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
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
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
  void operator()(ResourceEntry &entry) const {
    SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d4354;
ResourceEntry **FUN_140370620(Cache *, const ID &, const ResourceEntry *);
ResourceEntry *FUN_1403690d0(Cache *, const ID &);
void FUN_14036ef30(Cache *);

// The cache lookup takes a cursor capture by reference as its third argument.
// @f4-second-body 0x14035fb50
ResourceEntry *FUN_14035fb50(Cache *cache, const ID &arID,
                             const CursorInitializer &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140370620(cache, arID, &DAT_1436d4354);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4354;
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
      result = FUN_1403690d0(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 && cache->TombstoneCount > cache->TableSize / 2) {
        FUN_14036ef30(cache);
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
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &DAT_1436d4354)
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

enum ErrorCode { Success, NotFound, Busy = 6 };
using SDirectory2::Cursor;
} // namespace BSResource
using namespace BSResource;

struct EntryQueue {
  char queue[24];
};
extern void FUN_1400f04e0(EntryQueue *, ResourceEntry *);
extern bool FUN_141b6e100(EntryBase *);
struct EntryDBBase {
  char entryDB[128];
  Cache ECache;
  char EStreamer[0x90700 - 0x200];
  struct {
    EntryQueue Buckets[4];
    volatile unsigned uiStep;
    unsigned Step() const { return uiStep; }
    EntryQueue &Bucket(unsigned index) { return Buckets[index]; }
    void Push(ResourceEntry *e, unsigned delay) {
      delay += Step();
      delay &= 3;
      FUN_1400f04e0(&Bucket(delay), e);
    }
  } ReleaseQueue;
  void ReleaseEntry(ResourceEntry *entry) {
    if (FUN_141b6e100(entry))
      ReleaseQueue.Push(entry, 3);
  }
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  static EntryDB *Instance();
  EntryDBBase &GetBase() { return base; }
};
extern EntryDB *DAT_1458d08a8;
inline EntryDB *EntryDB::Instance() { return DAT_1458d08a8; }

struct RHandleType {
  ResourceEntry *entry;
  RHandleType() : entry(0) {}
  RHandleType(RHandleType &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(ResourceEntry *entry) {
    if (entry) {
      EntryDB *db = EntryDB::Instance();
      db->GetBase().ReleaseEntry(entry);
    }
  }
  ~RHandleType() { Release(entry); }
  void reset(ResourceEntry *value) {
    if (value != entry) {
      ResourceEntry *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  RHandleType Handle;
  BSFixedString Name;
  unsigned NextBusy;
  HandleEntry(RHandleType &&h, BSFixedString &&n)
      : Handle(std::move(h)),
        Name(std::move(n)), NextBusy(~0u) {}
  HandleEntry(HandleEntry &&other)
      : Handle(std::move(other.Handle)),
        Name(std::move(other.Name)),
        NextBusy(other.NextBusy) {
    other.NextBusy = ~0u;
  }
};
struct HandleBuffer {
  unsigned capacity;
  union {
    char local[48];
    HandleEntry *heap;
  } storage;
};
typedef BSTSmallArrayHeapAllocator<48> HandleAllocator;
struct HandleArray : BSTArray<HandleEntry, HandleAllocator> {
  HandleBuffer &buffer() {
    return *reinterpret_cast<HandleBuffer *>(ExtendedBuffer);
  }
  unsigned LocalFlag() { return buffer().capacity & 0x80000000u; }
  unsigned QAllocSize() { return buffer().capacity & 0x7fffffff; }
  void *QBuffer() {
    return LocalFlag() ? static_cast<void *>(buffer().storage.local) : buffer().storage.heap;
  }
  HandleEntry *data() {
    return static_cast<HandleEntry *>(QBuffer());
  }
  HandleEntry &operator[](unsigned i) { return data()[i]; }
  __forceinline unsigned AddUninitializedEntry() {
    unsigned uiCapacity = QAllocSize();
    return AddUninitialized(BSTArrayAllocatorFunctor<HandleAllocator>(this),
                            uiCapacity, sizeof(HandleEntry));
  }
  __forceinline unsigned append(HandleEntry &&entry) {
    unsigned i = AddUninitializedEntry();
    new (&(*this)[i]) HandleEntry(std::move(entry));
    return i;
  }
};
extern ResourceEntry *FUN_14035f7c0(Cache *, const ID &,
                                void (&)(const ResourceEntry &));
extern void FUN_14036c070(const ResourceEntry &);
extern ResourceEntry *FUN_140367190(Cache *, const ID &);
extern void FUN_141b715e0(Cursor *);
struct Reader {
  Cursor *cursor;
  ~Reader() { FUN_141b715e0(cursor); }
};
// GetReader returns one cursor by value and its destructor releases that cursor.
extern Reader FUN_141b71700();
extern bool FUN_141b72000(Cursor &, const ID &);
enum RequestAction { NoAction, QueueToStreamer };
extern ErrorCode FUN_141b6d750(EntryDBBase *, EntryBase *, RequestAction &, unsigned);
extern ErrorCode FUN_14036de30(EntryDBBase *, const char *, ResourceEntry *, unsigned,
                               const DBTraits::ArgsType &);
extern bool FUN_141c8eb60(const ID &);
extern void (*DAT_1436d8c38)();
namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
class QueuedHandles {
  char taskHeader[8];
  unsigned __int64 iKey;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  // A busy cache entry triggers the notification before the handle joins the list.
  static __forceinline bool request(ErrorCode &result, EntryDBBase *db,
                                    const ID &aID, const DBTraits::ArgsType &arArgs,
                                    RHandleType &h, unsigned requestPriority,
                                    bool errorStream) {
    result = NotFound;
    ResourceEntry *e;
    if (errorStream)
      e = FUN_14035f7c0(&db->ECache, aID, FUN_14036c070);
    else {
      e = FUN_140367190(&db->ECache, aID);
      if (!e) {
        Reader reader = FUN_141b71700();
        if (FUN_141b72000(*reader.cursor, aID)) {
          e = FUN_14035fb50(&db->ECache, aID, CursorInitializer(reader.cursor));
        }
      }
    }
    if (e) {
      if (h.entry == e && h.entry)
        h.reset(0);
      RequestAction action = NoAction;
      ErrorCode requested = FUN_141b6d750(db, e, action, requestPriority);
      h.reset(e);
      if (action == QueueToStreamer)
        requested = FUN_14036de30(db, 0, e, requestPriority, arArgs);
      result = requested;
      return result == Busy;
    }
    return false;
  }
  __forceinline unsigned addHandle(RHandleType &h, BSFixedString &&name) {
    return HandlesA.append(HandleEntry(std::move(h), std::move(name)));
  }
  __forceinline void addReady(RHandleType &h, BSFixedString &&name) {
    if (h.entry)
      addHandle(h, std::move(name));
  }
  __forceinline void addBusy(RHandleType &h, BSFixedString &&name) {
    if (h.entry) {
      unsigned index = addHandle(h, std::move(name));
      ++uiBusyCount;
      HandlesA[index].NextBusy = BusyList;
      BusyList = index;
    }
  }

public:
  ErrorCode AddRequest(const ID &aID, const DBTraits::ArgsType &arArgs);
};
// src: PC_PDB_2019 0x14035cbc0
ErrorCode QueuedHandles::AddRequest(const ID &aID,
                                    const DBTraits::ArgsType &arArgs) {
  RHandleType h;
  bool errorStream = false;
  ErrorCode result;
  do {
    if (request(result, &EntryDB::Instance()->GetBase(), aID, arArgs, h,
                unsigned(iKey >> 56), errorStream)) {
      DAT_1436d8c38();
    } else if (result == Success) {
      addReady(h, BSFixedString());
      break;
    } else if (result != Busy) {
      if (errorStream || !arArgs.bUseErrorMarker)
        break;
      errorStream = FUN_141c8eb60(aID);
      continue;
    }
    addBusy(h, BSFixedString());
    break;
  } while (errorStream);
  return result;
}
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
}   // namespace f4m_14035cbc0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
