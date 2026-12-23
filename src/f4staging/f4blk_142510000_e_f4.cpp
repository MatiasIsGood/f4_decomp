// src/f4staging/f4blk_142510000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14251e000
namespace f4m_14251e000 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class BSPathingLOSGridCell
{
public:
    virtual ~BSPathingLOSGridCell();
};

class CellArray_14251e000 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~CellArray_14251e000() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSNavmeshInfo;

// src: PC_PDB_2019 0x14251e000
class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();

    CellArray_14251e000 LOSGridCells;   // 0x08
    BSNavmeshInfo* pNavMeshInfo;        // 0x20
};

BSPathingLOSGrid::~BSPathingLOSGrid()
{
    for (uint32_t i = 0; i < LOSGridCells.size; i++)
    {
        BSPathingLOSGridCell* cell = ((BSPathingLOSGridCell**)LOSGridCells.data)[i];
        if (cell)
            delete cell;
    }
}
}   // namespace f4m_14251e000

// @f4 0x14251ebe0
namespace f4m_14251ebe0 {
void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct BSPathingLOSGridArray {
    BSPathingLOSGridArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPathingLOSGrid {
public:
    BSPathingLOSGrid()
    {
        unknown20 = 0;
    }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
    }

    virtual void Slot0();
    virtual void Initialize(void* owner);

    BSPathingLOSGridArray array;
    void* unknown20;
};

// Creates a line-of-sight grid from the pool, stores it in the output slot and initialises it with the owner.
bool FUN_14251ebe0(void* owner, BSPathingLOSGrid** output)
{
    BSPathingLOSGrid* grid = new BSPathingLOSGrid;
    *output = grid;
    grid->Initialize(owner);
    return true;
}
}   // namespace f4m_14251ebe0

// @f4 0x14251ee20
namespace f4m_14251ee20 {
class BSPathingLOSGrid;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadByte();
  virtual void ReadShort();
  virtual void ReadInt();
  virtual void ReadUnsigned(unsigned &);
};

struct Allocation : BSTArrayHeapAllocator {
  Allocation() { FUN_141b10fd0(this); }
};
struct Count : BSTArrayBase {
  Count() { FUN_141b10d00(this); }
};
struct GridArray : Allocation, Count {};

class BSPathingLOSGrid {
public:
  BSPathingLOSGrid() : pData(0) {}
  virtual ~BSPathingLOSGrid();
  virtual bool Read(BSPathingStreamRead &arStream);
  static void *operator new(size_t bytes) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
  }
  GridArray Cells;
  void *pData;
};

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
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
extern void FUN_14251eb40(const unsigned &, BSPathingLOSGrid *const &);
extern bool FUN_14251d7d0(GridTable *self, GridTable::Entry *apTable, unsigned int auiHashValue, const unsigned &aKey,
                          BSPathingLOSGrid *const &aValue, GridTable::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_14251efe0(GridTable *self);

struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  GridTable table;
};
class BSPathingStream {
public:
  template <class T> class Trait;
};
typedef BSTHashMap<unsigned, BSPathingLOSGrid *, BSTDefaultScatterTable> GridMap;
template <> class BSPathingStream::Trait<GridMap> {
public:
  static bool Read(BSPathingStreamRead &arStream, GridMap &arRetVal);
};

// src: PC_PDB_2019 0x14251ee20
bool BSPathingStream::Trait<GridMap>::Read(BSPathingStreamRead &arStream, GridMap &arRetVal) {
  GridTable &map = arRetVal.table;
  typedef GridTable::Entry Entry;
  Entry *entry = map.entries;
  if (entry) {
    for (unsigned remaining = map.capacity; remaining--; ++entry) {
      if (entry->next) {
        FUN_14251eb40(entry->key, entry->value);
        entry->next = 0;
      }
    }
  } else {
    map.capacity = 0;
  }
  map.freeIndex = map.freeCount = map.capacity;
  unsigned isize;
  arStream.ReadUnsigned(isize);
  for (unsigned i = 0; i < isize; ++i) {
    unsigned key;
    arStream.ReadUnsigned(key);
    BSPathingLOSGrid *val = new BSPathingLOSGrid;
    val->Read(arStream);
    const unsigned hash = GridTable::Hash(key);
    GridTable::NoOpPreviousValueFunctor functor;
    while (!FUN_14251d7d0(&map, map.entries, hash, key, val, functor))
      FUN_14251efe0(&map);
  }
  return true;
}
}   // namespace f4m_14251ee20
