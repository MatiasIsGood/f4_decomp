// src/f4staging/f4blk_142510000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSPathingLocation.h"

// @f4 0x14251bea0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14251bea0 {
#define BSTARRAY_SPECIAL_MEMBERS
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  // Slot zero takes a deletion flag and runs without a second null check.
  virtual void *ScalarDeletingDestructor(unsigned flags) = 0;
  virtual unsigned QNavmeshID() const = 0;
};
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
  }
};
typedef BSTSmartPointer<BSNavmesh> MeshPointer;
struct BSTObjectArenaScrapAlloc {
  void *heap;
};
template <class T, class A, unsigned N> class BSTObjectArena : private A {
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **append;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned count;

public:
  struct const_iterator {
    const T *pos;
    const Page *page;
    const_iterator(const T *p, const Page *b) : pos(p), page(b) {}
    const_iterator(const const_iterator &it)
        : pos(it.pos), page(it.page) {}
    const_iterator &operator++() {
      if (++pos >= page->entries + N) {
        page = page->next;
        if (page)
          pos = page->entries;
      }
      return *this;
    }
    const T &operator*() const { return *pos; }
    bool operator!=(const const_iterator &it) const { return pos != it.pos; }
  };
  const_iterator begin() const {
    return beginPos == endPos ? end()
                              : const_iterator(head ? beginPos : 0, head);
  }
  const_iterator end() const {
    const T *p = endPos;
    if (tail && p >= tail->entries + N && tail->next)
      p = tail->next->entries;
    return const_iterator(p, 0);
  }
};

typedef BSTObjectArena<MeshPointer, BSTObjectArenaScrapAlloc, 32> MeshArena;
class BSNavmeshInfo;
class BSPathingLOSGridCell;
class BSPathingLOSGrid {
public:
  virtual ~BSPathingLOSGrid();
  void Setup(const MeshPointer &);
  struct GridCells : BSTArrayHeapAllocator, BSTArrayBase {
  } LOSGridCells;
  BSNavmeshInfo *pNavMeshInfo;
  BSPathingLOSGrid(const MeshPointer &mesh) : pNavMeshInfo(0) {
    Setup(mesh);
  }
  // Allocation can return null, in which case construction is skipped.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
struct GridTable {
  struct Entry {
    unsigned key;
    BSPathingLOSGrid *value;
    Entry *next;
  };
  struct NoOpPreviousValueFunctor {};
  static unsigned Hash(const unsigned &aKey) {
    unsigned hash;
    FUN_141b107a0(hash, aKey, 0);
    return hash;
  }
  bool GetAt(const unsigned &key, BSPathingLOSGrid *&grid) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      grid = found->value;
    return valid;
  }
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

extern bool FUN_14251d7d0(
    GridTable *self, GridTable::Entry *apTable, unsigned int auiHashValue,
    const unsigned &aKey, BSPathingLOSGrid *const &aValue,
    GridTable::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_14251efe0(GridTable *self);

struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  GridTable table;
};

extern void FUN_141b109b0(BSReadWriteLock *);
extern void FUN_141b10c00(BSReadWriteLock *);
class BSPathingLOSGridMap {
  virtual ~BSPathingLOSGridMap();
  BSTHashMap<unsigned, BSPathingLOSGrid *, BSTDefaultScatterTable>
      NavMeshToLOSGridMap;
  float fPercentSeen;
  BSPathingLocation Center;
  float fRadius;
  float fSightRadius;
  BSReadWriteLock Lock;
  unsigned iRefCount;

protected:
  bool Setup(const MeshArena &aNavMeshes);
};
// src: PC_PDB_2019 0x14251bea0
bool BSPathingLOSGridMap::Setup(const MeshArena &aNavMeshes) {
  BSReadWriteLock *lock = &Lock;
  FUN_141b109b0(lock);
  for (const MeshPointer &entry : aNavMeshes) {
    MeshPointer spmesh(entry);
    BSPathingLOSGrid *pgrid;
    BSNavmesh *mesh = spmesh.pPtr;
    GridTable &table = NavMeshToLOSGridMap.table;
    if (table.GetAt(mesh->QNavmeshID(), pgrid)) {
      pgrid->Setup(spmesh);
    } else {
      pgrid = new BSPathingLOSGrid(spmesh);
      unsigned key = mesh->QNavmeshID();
      const unsigned hash = GridTable::Hash(key);
      GridTable::NoOpPreviousValueFunctor handler;
      while (!FUN_14251d7d0(&table, table.entries, hash, key, pgrid, handler))
        FUN_14251efe0(&table);
    }
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&mesh->uiRefCount)))
      spmesh.pPtr->ScalarDeletingDestructor(1);
  }
  FUN_141b10c00(lock);
  return true;
}
}   // namespace f4m_14251bea0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
