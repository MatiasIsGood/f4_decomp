// src/f4staging/f4blk_142510000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142515140
namespace f4m_142515140 {
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
};
class BSPathingLockData;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10f40(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
struct HeapArrayFunctor {
  const void **table;
  BSTArrayHeapAllocator *allocator;
};
template <class T>
class PathArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  PathArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  void *operator new(size_t bytes) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  __forceinline void Resize(unsigned n) {

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (FUN_141b10f40(this, &functor, capacity, size + n, sizeof(T))) {
      T *dst = static_cast<T *>(data) + size;
      for (unsigned i = 0; i < n; ++i, ++dst)
        new (dst) T();
      size += n;
    }
  }
  __forceinline void Add(T value) {
    unsigned cap = capacity;
    HeapArrayFunctor f = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                      cap, sizeof(T));
    f.table = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BSScrapArrayAllocator {
public:
  void *heap;
  void *storage;
  unsigned capacity;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  T *Data() const { return static_cast<T *>(storage); }
  BSTArrayBase base;
  T const &operator[](unsigned i) const { return Data()[i]; }
};
class Door {
public:
  virtual ~Door();
  long refs;
};
extern void FUN_141b114b0(BSScrapArrayAllocator *);
struct BSScrapNavmeshInfoPath {
  BSScrapArray<const BSNavmeshInfo *> meshes;
  BSScrapArray<Door *> doors;
  BSScrapNavmeshInfoPath();
  __forceinline ~BSScrapNavmeshInfoPath() {
    if (doors.Data()) {
      Door **p = doors.Data();
      unsigned count = doors.base.size;
      if (count) {
        size_t remaining = count;
        do {
          Door *door = *p;
          if (door && !_InterlockedDecrement(&door->refs))
            delete door;
          ++p;
        } while (--remaining);
      }
      FUN_141b114b0(&doors);
      doors.base.size = 0;
    }
    FUN_141b10fc0(&doors.base);
    if (meshes.Data()) {
      FUN_141b114b0(&meshes);
      meshes.base.size = 0;
    }
    FUN_141b10fc0(&meshes.base);
  }
};
class BSNavmeshInfoSearch {
  unsigned __int64 searchState[71];

public:
  BSNavmeshInfoSearch();
  virtual ~BSNavmeshInfoSearch();
};
extern bool FUN_1424fc480(BSNavmeshInfoSearch *, BSPathingLockData *,
                          const NiPoint3 &, const BSNavmeshInfo *,
                          const NiPoint3 &, const BSNavmeshInfo *,
                          BSScrapNavmeshInfoPath &, int, bool);
extern bool FUN_1425163e0(void *, void *);
extern void FUN_142517870(const BSNavmeshInfo *const &, const unsigned &);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern bool FUN_142516930(void *, void *, unsigned,
                          const BSNavmeshInfo *const &, const unsigned &,
                          void *);
extern void FUN_142517da0(void *);
struct IndexAllocator {
  void *allocator;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocatorState;
  struct Entry {
    const BSNavmeshInfo *key;
    unsigned value;
    Entry *next;
  } *entries;

  __forceinline void Clear() {
    Kernel::Entry *entry = entries;
    if (entry) {
      unsigned count = capacity;
      while (count--) {
        if (entry->next) {
          FUN_142517870(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else
      capacity = 0;
    freeCount = capacity;
    lastFree = capacity;
  }
  __forceinline void SetAt(const BSNavmeshInfo *const &key,
                           const unsigned &value) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    unsigned slotHash = hash;
    struct NoOpPreviousValueFunctor {
    } previous;
    while (!FUN_142516930(this, entries, slotHash, key, value, &previous))
      FUN_142517da0(this);
  }
  unsigned Count() const { return capacity - freeCount; }
};
struct InfoIndex : IndexAllocator, Kernel {};
class BSPrecomputedNavmeshInfoPathMap {
public:
  typedef PathArray<const BSNavmeshInfo *> Path;
  PathArray<Path *> AllPaths;
  InfoIndex InfoToIndexMap;
  void PrecomputePaths(const BSScrapArray<const BSNavmeshInfo *> &);
};
// src: PC_PDB_2019 0x142515140
void BSPrecomputedNavmeshInfoPathMap::PrecomputePaths(
    const BSScrapArray<const BSNavmeshInfo *> &arInfos) {
  if (AllPaths.data)
    AllPaths.size = 0;
  AllPaths.Resize(arInfos.base.size * arInfos.base.size);
  InfoToIndexMap.Clear();
  for (unsigned iinfo = 0; iinfo < arInfos.base.size;) {
    unsigned index = iinfo;
    InfoToIndexMap.SetAt(arInfos[index], iinfo);
    iinfo = index + 1;
  }
  for (unsigned i = 0; i < arInfos.base.size; ++i) {
    const BSNavmeshInfo *start = arInfos[i];
    if (!start)
      continue;
    const NiPoint3 &startLocation = start->ApproxLocation;
    for (unsigned j = 0; j < arInfos.base.size; ++j) {
      const BSNavmeshInfo *goal = arInfos[j];
      if (!goal)
        continue;
      if (i == j) {
        Path *path = new Path();
        path->Add(start);
        AllPaths[i * InfoToIndexMap.Count() + j] = path;
      } else {
        BSNavmeshInfoSearch search;
        BSScrapNavmeshInfoPath tempPath;
        if (FUN_1424fc480(&search, 0, startLocation, start,
                          goal->ApproxLocation, goal, tempPath, 0, false)) {
          Path *path = new Path();
          FUN_1425163e0(&tempPath.meshes, path);
          AllPaths[i * InfoToIndexMap.Count() + j] = path;
        }
      }
    }
  }
}
}   // namespace f4m_142515140
