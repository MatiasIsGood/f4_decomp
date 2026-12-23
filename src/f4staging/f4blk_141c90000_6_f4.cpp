// src/f4staging/f4blk_141c90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"

// @f4 0x141c961e0
namespace f4m_141c961e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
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
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw() : EntryBase(arID), pNext(0) {
    Data.m_pObject = 0;
    UserFlags = 0;
  }
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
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
} // namespace BSResource
namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class CursorInitializer {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436f10c8;
ResourceEntry **FUN_140cbad60(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_140cb8a50(Cache *, const ID &);
void FUN_140cba9e0(Cache *);

// The cache is the receiver and the final argument holds the captured cursor.
// @f4-second-body 0x141c987d0
ResourceEntry *FUN_141c987d0(Cache *cache, const ID &arID,
              const CursorInitializer &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140cbad60(cache, arID, &DAT_1436f10c8);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436f10c8;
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
      result = FUN_140cb8a50(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 &&
          cache->TombstoneCount > cache->TableSize / 2) {
        FUN_140cba9e0(cache);
        cache->insert(cache->ppTable, cache->TableSize, result);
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
        if (old && old != &DAT_1436f10c8)
          cache->insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      cache->insert(slots, count, result);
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
} // namespace BSResource

namespace BSTextureDB {
struct DBTraits {
  class ArgsType {
  public:
    unsigned uiLoadLevel;
    bool bIsCubeMap, bReplicateCubeMap, bIsDDX, bIsSRGB, AllowDegrade;
  };
};
} // namespace BSTextureDB

namespace BSResource {
struct ID;
enum ErrorCode { Success, NotFound, Busy = 6 };
template <class Traits> class EntryDB;

template <class Value, class Args> class Entry;
template <class E, class DB> class RHandleType {
public:
  E *pEntry;
  RHandleType &operator=(E *);
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
} // namespace SDirectory2
} // namespace BSResource

namespace BSTextureDB {
using namespace BSResource;
typedef EntryDB<DBTraits> Database;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<DBTraits, Database>::CArgs>
    TextureEntry;
typedef RHandleType<TextureEntry, Database> TextureHandle;
} // namespace BSTextureDB

namespace BSResource {
template <> class EntryDB<BSTextureDB::DBTraits> {
public:
  char dbState[0x100];
  struct EntryDBBase {
    struct EntryDBBaseUtil {
      char state[0x80];
    } utility;
    Cache cache;
  } base;
};
} // namespace BSResource

using namespace BSTextureDB;
using namespace BSResource;
extern Database *DAT_1458d0800;
extern TextureEntry *FUN_140cb7e50(void *, const ID &);
extern void FUN_141b715e0(SDirectory2::Cursor *);
template <class T, class Policy> class BSTSmartPointer;
template <>
class BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy> {
public:
  SDirectory2::Cursor *ptr;
  ~BSTSmartPointer() { FUN_141b715e0(ptr); }
};
typedef BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>
    Reader;
namespace BSResource {
namespace SDirectory2 {
Reader GetReader();
}
} // namespace BSResource
extern bool FUN_141b72000(SDirectory2::Cursor &, const ID &);

extern ErrorCode FUN_141b6d750(void *, TextureEntry *, int &, unsigned);
extern ErrorCode FUN_141c9bc00(void *, const char *, TextureEntry *, unsigned,
                               const DBTraits::ArgsType &);
extern void (*DAT_1436d8c38)();

namespace BSTextureDB {
extern ErrorCode StreamerRequest(TextureHandle &, const ID &, bool, unsigned,
                                 unsigned, bool);
static __forceinline ErrorCode requestEntry(const ID &arID,
                                            TextureHandle &arResult,
                                            const DBTraits::ArgsType &args,
                                            unsigned auiPriority) {
  ErrorCode result = NotFound;
  Database::EntryDBBase &db = DAT_1458d0800->base;
  TextureEntry *entry = FUN_140cb7e50(&db.cache, arID);
  if (!entry) {
    Reader reader = SDirectory2::GetReader();
    if (FUN_141b72000(*reader.ptr, arID)) {
      CursorInitializer init = {reader.ptr};
      entry = FUN_141c987d0(&db.cache, arID, init);
    }
  }
  if (entry) {
    if (arResult.pEntry == entry)
      arResult = 0;
    int action = 0;
    result = FUN_141b6d750(&db.utility, entry, action, auiPriority);
    arResult = entry;
    if (action == 1)
      result = FUN_141c9bc00(&db.utility, 0, entry, auiPriority, args);
    if (result == Busy)
      DAT_1436d8c38();
  }
  return result;
}

// src: PC_PDB_2019 0x141c961e0
ErrorCode Request(const ID &arID, TextureHandle &arResult, bool abIsCubeMap,
                  unsigned auiLoadLevel, unsigned auiPriority,
                  bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade) {
  ErrorCode result = BSTextureDB::StreamerRequest(
      arResult, arID, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
  if (result == NotFound) {
    DBTraits::ArgsType args;
    args.AllowDegrade = aAllowDegrade;
    args.uiLoadLevel = auiLoadLevel;
    args.bIsCubeMap = abIsCubeMap;
    args.bReplicateCubeMap = abReplicateCubeMap;
    args.bIsDDX = false;
    args.bIsSRGB = abIsSRGB;
    result = requestEntry(arID, arResult, args, auiPriority);
  }
  if (result != Success && result != Busy)
    arResult = 0;
  return result;
}
} // namespace BSTextureDB
}   // namespace f4m_141c961e0
