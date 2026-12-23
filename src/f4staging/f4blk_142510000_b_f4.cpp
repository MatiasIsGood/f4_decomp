// src/f4staging/f4blk_142510000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14251b6d0
namespace f4m_14251b6d0 {
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long references;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : ptr(r.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~BSTSmartPointer() {
    T *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->references))
      delete mesh;
  }
};
class BSPathingLOSMap;
class BSNavmeshInfo;
class BSReadWriteLock {
  unsigned writer, state;
};
class BSTObjectArenaScrapAlloc {
public:
  void *heap;
  void FUN_141b13830();
  BSTObjectArenaScrapAlloc() { FUN_141b13830(); }
};
extern void *FUN_141b138a0(const BSTObjectArenaScrapAlloc *, unsigned);
typedef BSTSmartPointer<BSNavmesh> MeshPointer;
struct MeshArena : BSTObjectArenaScrapAlloc {
  struct Page {
    MeshPointer meshes[32];
    Page *next;
  };
  Page *head, **appendLink, *tail, *freePages;
  MeshPointer *back, *front;
  unsigned count;
  MeshArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0),
        count(0) {}
  void Add(const MeshPointer &mesh) {
    if (!tail || back == tail->meshes + 32) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(FUN_141b138a0(this, sizeof(Page)));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
        tail = page;
      } else
        tail = 0;
      back = reinterpret_cast<MeshPointer *>(tail);
      front = front ? front : back;
    }
    ++count;
    MeshPointer *slot = back++;
    if (slot)
      new (slot) MeshPointer(mesh);
  }
  void FUN_14001fe60();
};
class BSPathingLOSGrid {
public:
  char cells[0x20];
  BSNavmeshInfo *pNavMeshInfo;
};
struct GridTable {
  struct Entry {
    unsigned key;
    BSPathingLOSGrid *grid;
    Entry *next;
  };
  void *policy;
  unsigned hashPolicy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *End() const { return entries ? entries + capacity : 0; }
  static bool Empty(Entry *p, Entry *end) { return p < end && !p->next; }
  struct Iterator {
    Entry *p, *end;
    Iterator(const GridTable &table) : p(0), end(0) {
      if (table.entries) {
        end = table.entries + table.capacity;
        p = table.entries;
        while (Empty(p, end))
          ++p;
      }
    }
    Iterator() : p(0), end(0) {}
  };
};
class BSPathingLOSGridMap {
public:
  void *methods;
  GridTable NavMeshToLOSGridMap;
  float fPercentSeen;
  char centerAndRadii[0x3c];
  BSReadWriteLock Lock;
  bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &);
};
extern void FUN_141b10930(BSReadWriteLock *);
extern void FUN_141b10bf0(BSReadWriteLock *);
extern bool FUN_14250edb0(const BSNavmeshInfo *, MeshPointer &);
extern bool FUN_14251f850(BSPathingLOSMap *, const MeshArena &);
extern bool FUN_14251c400(BSPathingLOSGrid *,
                          BSTSmartPointer<BSPathingLOSMap> &);
// src: PC_PDB_2019 0x14251b6d0
bool BSPathingLOSGridMap::SetLOSMapFromSeenTriangles(
    BSTSmartPointer<BSPathingLOSMap> &aspLOSMap) {
  FUN_141b10930(&Lock);
  MeshArena loadedNavMeshes;
  GridTable::Iterator it;
  {
    GridTable::Iterator first(NavMeshToLOSGridMap);
    it.p = first.p;
    it.end = first.end;
    GridTable::Entry *bound = it.end;
    GridTable::Entry *&pos = it.p;
    while (it.p != NavMeshToLOSGridMap.End()) {
      BSPathingLOSGrid *grid = 0;
      if (it.p)
        grid = it.p->grid;
      MeshPointer spmesh;
      if (grid->pNavMeshInfo && FUN_14250edb0(grid->pNavMeshInfo, spmesh))
        loadedNavMeshes.Add(spmesh);
      do {
        ++pos;
      } while (it.p < bound && !it.p->next);
    }
  }
  FUN_14251f850(aspLOSMap.ptr, loadedNavMeshes);
  GridTable::Iterator first(NavMeshToLOSGridMap);
  it.p = first.p;
  it.end = first.end;
  GridTable::Entry *bound = it.end;
  GridTable::Entry *&pos = it.p;
  while (it.p != NavMeshToLOSGridMap.End()) {
    BSPathingLOSGrid *grid = 0;
    if (it.p)
      grid = it.p->grid;
    MeshPointer spmesh;
    if (grid->pNavMeshInfo && FUN_14250edb0(grid->pNavMeshInfo, spmesh))
      FUN_14251c400(grid, aspLOSMap);
    do {
      ++pos;
    } while (it.p < bound && !it.p->next);
  }
  FUN_141b10bf0(&Lock);
  loadedNavMeshes.FUN_14001fe60();
  return true;
}
}   // namespace f4m_14251b6d0

// @f4 0x14251b9a0
namespace f4m_14251b9a0 {
class MemoryManager {
public:
    void* Allocate(uint64_t aSize, uint32_t aAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmeshInfo;

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID();

    BSNavmeshInfo* FUN_1424acdf0();

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;
};

template <class T>
struct NavmeshArray {
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class BSPathingLOSMap {
public:
    char pad00[0x38];
    NavmeshArray<BSNavmesh*> Navmeshes;
    uint32_t pad50;
    uint32_t uiSeen;
    uint32_t uiUnseen;
};

class BSPathingLOSGrid {
public:
    BSPathingLOSGrid(BSNavmeshInfo* apInfo);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    char pad[0x28];
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
};

template <class Key, class Value, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Hash hash_policy;
};

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;

    void FUN_14251efe0();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pTerminator;
    uint64_t unk18;
    entry_type* pTable;
};

template <class Traits>
struct BSTScatterTableKernel : BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int aHashValue, const key_type& aKey) const
    {
        const entry_type* result = 0;
        if (apTable) {
            const entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != this->pTerminator);
            }
        }
        return result;
    }
    entry_type* FUN_14251ea20(entry_type* apTable);
    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int aHashValue, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor)
    {
        if (!apTable)
            return false;
        entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
        if (!entry->pNext) {
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
            --this->uiFree;
            return true;
        }
        entry_type* p = entry;
        do {
            if (p->key == aKey) {
                p->value = aValue;
                return true;
            }
            p = p->pNext;
        } while (p != this->pTerminator);
        entry_type* fresh = FUN_14251ea20(apTable);
        if (!fresh)
            return false;
        unsigned int hash = Traits::hash_policy::CalculateHash(entry->key);
        entry_type* home = &apTable[hash & (this->uiSize - 1)];
        if (entry == home) {
            fresh->key = aKey;
            fresh->value = aValue;
            fresh->pNext = entry->pNext;
            entry->pNext = fresh;
        } else {
            while (home->pNext != entry)
                home = home->pNext;
            memcpy_s(fresh, sizeof(entry_type), entry, sizeof(entry_type));
            home->pNext = fresh;
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
        }
        return true;
    }
};

template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Kernel;

    bool GetAt(Key aKey, Value& arValue) const
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        const typename Kernel::entry_type* entry = Kernel::GetAt(this->pTable, hash, aKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->value;
        return found;
    }
    __forceinline void SetAt(Key aKey, const Value& aValue)
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->pTable, hash, aKey, aValue, functor))
            this->FUN_14251efe0();
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

class BSPathingLOSGridMap {
public:
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    uint64_t unk00;
    BSTHashMap<unsigned int, BSPathingLOSGrid*> NavMeshToLOSGridMap;
    float fPercentSeen;
    uint64_t Center[6];
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    uint32_t iRefCount;
};

// src: PC_PDB_2019 0x14251b9a0
bool BSPathingLOSGridMap::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap)
{
    Lock.LockForWrite();
    for (uint32_t i = 0; i < aspLOSMap->Navmeshes.uiSize; ++i) {
        BSNavmesh* pnavmesh = aspLOSMap->Navmeshes.pData[i];
        if (pnavmesh)
            pnavmesh->IncRef();
        BSPathingLOSGrid* pgrid;
        if (!NavMeshToLOSGridMap.GetAt(pnavmesh->GetID(), pgrid)) {
            pgrid = new BSPathingLOSGrid(pnavmesh->FUN_1424acdf0());
            NavMeshToLOSGridMap.SetAt(pnavmesh->GetID(), pgrid);
        }
        pgrid->SetSeenTrianglesFromLOSMap(aspLOSMap);
        pnavmesh->DecRef();
    }
    uint32_t total = aspLOSMap->uiUnseen + aspLOSMap->uiSeen;
    fPercentSeen = total ? (float)aspLOSMap->uiSeen / (float)total : 1.0f;
    Lock.UnlockWrite();
    return true;
}
}   // namespace f4m_14251b9a0
