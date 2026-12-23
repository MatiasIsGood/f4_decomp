// src/f4staging/f4blk_140660000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14066d080
namespace f4m_14066d080 {
namespace BSResource {

struct FileID_14066d080 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_14066d080 : public FileID_14066d080 {
    uint32_t uiDir;
};

struct Entry_14066d080 {
    ID_14066d080 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_14066d080 {
    volatile long v;
    explicit VolInt_14066d080(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d434c;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_14066d080* FUN_140672e90(void* self, const BSResource::ID_14066d080& arID);
extern void FUN_140676040(void* self);
extern BSResource::Entry_14066d080** FUN_140677930(void* self, const BSResource::ID_14066d080& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_14066d080& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_14066d080 {
    volatile long lock;
    uint32_t pad04;
    Entry_14066d080** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_14066d080 expected(cur);
        VolInt_14066d080 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_14066d080 exp2(cur);
            VolInt_14066d080 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_14066d080 desired((long)0x80000000);
        VolInt_14066d080 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_14066d080 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_14066d080** table, uint32_t cap, Entry_14066d080* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_14066d080* Acquire(const ID_14066d080& arID, void (&arFunctor)(const Entry_14066d080&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14066d080
Entry_14066d080* REntryCache_14066d080::Acquire(const ID_14066d080& arID, void (&arFunctor)(const Entry_14066d080&)) {
    Entry_14066d080* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_14066d080** ppSlot = FUN_140677930(this, arID, &DAT_1436d434c);
        if (ppSlot) {
            Entry_14066d080* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_14066d080*)&DAT_1436d434c);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_140672e90(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_140676040(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_14066d080** newTable = (Entry_14066d080**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_14066d080* e = pTable[i];
                if (e && e != (Entry_14066d080*)&DAT_1436d434c) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_14066d080* e = (Entry_14066d080*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_14066d080), 0, false);
            if (e) {
                FUN_141b6cfb0(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            FUN_141b7dbe0(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_14066d080

// @f4 0x14066d410
namespace f4m_14066d410 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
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
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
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

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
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
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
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
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSFaceGenDB {
namespace TRI {
struct DBTraits;
class TriData;
} // namespace TRI
} // namespace BSFaceGenDB
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSFaceGenDB::TRI::TriData,
                    BSTSmartPointerIntrusiveRefCount>,
    EntryDBTraits<BSFaceGenDB::TRI::DBTraits,
                  EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d434c;
ResourceEntry **FUN_140677930(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_140672e90(Cache *, const ID &);
void FUN_140676040(Cache *);

// src: PC_PDB_2019 0x14066d410
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140677930(this, arID, &DAT_1436d434c);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d434c;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_140672e90(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_140676040(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d434c)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_14066d410

// @f4 0x14066d7c0
namespace f4m_14066d7c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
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
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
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

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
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
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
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
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSFaceGenDB {
namespace FG {
struct DBTraits;
class CoordData;
} // namespace FG
} // namespace BSFaceGenDB
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSFaceGenDB::FG::CoordData,
                    BSTSmartPointerIntrusiveRefCount>,
    EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                  EntryDB<BSFaceGenDB::FG::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d4350;
ResourceEntry **FUN_140677870(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_140672e10(Cache *, const ID &);
void FUN_140675dd0(Cache *);

// src: PC_PDB_2019 0x14066d7c0
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140677870(this, arID, &DAT_1436d4350);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4350;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_140672e10(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_140675dd0(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4350)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_14066d7c0

// @f4 0x14066db80
namespace f4m_14066db80 {
struct EntryNode_14066db80 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_14066db80* apEntry);
extern "C" void FUN_1400f0580(void* apQueue, EntryNode_14066db80* apEntry);

struct QueueSlot_14066db80 {
    EntryNode_14066db80* pHead;
    EntryNode_14066db80** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14066db80* apEntry) {
        FUN_1400f0580(this, apEntry);
    }
};

struct BucketQueue_14066db80 {
    QueueSlot_14066db80 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14066db80* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14066db80 {
    uint64_t aHeader[8416];
    BucketQueue_14066db80 ReleaseQueue;

    void Release(EntryNode_14066db80* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_14066db80* DAT_1459de828;

struct LockCtx_14066db80 {
    void* pArg;
    EntryNode_14066db80** ppOutEntry;
};

extern "C" void FUN_14066de20(void* apLock, LockCtx_14066db80* apCtx);

struct CacheOwner_14066db80 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x14066db80
void CacheOwner_14066db80::CachedForEach(void* apArg) {
    EntryNode_14066db80* pEntry = 0;
    LockCtx_14066db80 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_14066de20(&uiLock, &ctx);
    if (pEntry) {
        DAT_1459de828->Release(pEntry);
    }
}
}   // namespace f4m_14066db80

// @f4 0x14066dc00
namespace f4m_14066dc00 {
struct EntryNode_14066dc00 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_14066dc00* apEntry);
extern "C" void FUN_1400f0620(void* apQueue, EntryNode_14066dc00* apEntry);

struct QueueSlot_14066dc00 {
    EntryNode_14066dc00* pHead;
    EntryNode_14066dc00** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14066dc00* apEntry) {
        FUN_1400f0620(this, apEntry);
    }
};

struct BucketQueue_14066dc00 {
    QueueSlot_14066dc00 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14066dc00* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14066dc00 {
    uint64_t aHeader[8928];
    BucketQueue_14066dc00 ReleaseQueue;

    void Release(EntryNode_14066dc00* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_14066dc00* DAT_1458d08a0;

struct LockCtx_14066dc00 {
    void* pArg;
    EntryNode_14066dc00** ppOutEntry;
};

extern "C" void FUN_14066ded0(void* apLock, LockCtx_14066dc00* apCtx);

struct CacheOwner_14066dc00 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x14066dc00
void CacheOwner_14066dc00::CachedForEach(void* apArg) {
    EntryNode_14066dc00* pEntry = 0;
    LockCtx_14066dc00 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_14066ded0(&uiLock, &ctx);
    if (pEntry) {
        DAT_1458d08a0->Release(pEntry);
    }
}
}   // namespace f4m_14066dc00

// @f4 0x14066de20
namespace f4m_14066de20 {
struct _14066de20_VolInt {
    volatile long v;
    _14066de20_VolInt() {}
    explicit _14066de20_VolInt(long x) : v(x) {}
};

static __forceinline long _14066de20_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _14066de20_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_14066df80(_14066de20_Lock* self, void* arg);
}


struct _14066de20_Lock {
    _14066de20_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _14066de20_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _14066de20_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_14066de20(void* arg);
};


void _14066de20_Lock::WithReadLock_14066de20(void* arg) {
    LockRead();
    FUN_14066df80(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_14066de20

// @f4 0x14066ded0
namespace f4m_14066ded0 {
struct _14066ded0_VolInt {
    volatile long v;
    _14066ded0_VolInt() {}
    explicit _14066ded0_VolInt(long x) : v(x) {}
};

static __forceinline long _14066ded0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _14066ded0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_14066e070(_14066ded0_Lock* self, void* arg);
}


struct _14066ded0_Lock {
    _14066ded0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _14066ded0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _14066ded0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_14066ded0(void* arg);
};


void _14066ded0_Lock::WithReadLock_14066ded0(void* arg) {
    LockRead();
    FUN_14066e070(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_14066ded0

// @f4 0x14066df80
namespace f4m_14066df80 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_140670e40(void* extra, StatefulObject* object);
uint32_t FUN_1406712b0(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4350;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4350 && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            FUN_140670e40(context->extra, current);
            result = FUN_1406712b0(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_14066df80
