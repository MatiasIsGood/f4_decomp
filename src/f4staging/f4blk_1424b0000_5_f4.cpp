// src/f4staging/f4blk_1424b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1424b55b0
namespace f4m_1424b55b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1424b55b0
{
    explicit ScopedMemoryContext_1424b55b0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1424b55b0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSNavmeshObstacleData;

class BSNavmeshObstacleUndoData
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    char pad08[0x18 - 0x8];
    BSNavmeshObstacleData* pObstacleData;   // 0x18
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSNavmesh
{
public:
    // src: PC_PDB_2019 0x1424b55b0
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& apObstacle, bool abUpdateState);
    bool RemoveObstacle(uint32_t auiIndex, bool abUpdateState);

    char pad00[0x100];
    BSNavmeshObstacleUndoData** obstacleData;   // 0x100
    uint32_t obstacleCap;                       // 0x108
    uint32_t pad10c;
    uint32_t obstacleSize;                      // 0x110
};

bool BSNavmesh::RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& apObstacle, bool abUpdateState)
{
    ScopedMemoryContext_1424b55b0 scope(0x48);
    for (uint32_t i = 0; i < obstacleSize; i++)
    {
        if (obstacleData[i]->pObstacleData == apObstacle.m_pObject)
        {
            if (i == 0xFFFFFFFF)
                return false;
            return RemoveObstacle(i, abUpdateState);
        }
    }
    return false;
}
}   // namespace f4m_1424b55b0

// @f4 0x1424b5650
namespace f4m_1424b5650 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
class NavMemoryScope {
  unsigned previous;

public:
  NavMemoryScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 72; }
  ~NavMemoryScope() { DAT_146a8c9c0 = previous; }
};
class BSNavmeshObstacleData {
public:
  void *vtable;
  long references;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    T *p = rhs.ptr;
    if (p)
      _InterlockedIncrement(&p->references);
    ptr = p;
  }
};
class BSNavmeshObstacleUndoData {
public:
  char objectState[16];
  int eState;
  NiPointer<BSNavmeshObstacleData> spObstacle;
};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  void *Allocate(unsigned) const;
};
class ChunkQueue_1424be0d0 : private BSTObjectArenaScrapAlloc {
public:
  typedef NiPointer<BSNavmeshObstacleData> Value;
  struct Page {
    Value entries[128];
    Page *next;
  };
  Page *head, **tailLink, *tail, *freePages;
  Value *endPos, *beginPos;
  unsigned size;
  ChunkQueue_1424be0d0()
      : head(0), tailLink(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~ChunkQueue_1424be0d0();
  Value *allocateSlot() {
    if (!tail || endPos == tail->entries + 128) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = (Page *)Allocate(sizeof(Page));
      if (page) {
        page->next = 0;
        *tailLink = page;
        tailLink = &page->next;
        tail = page;
      } else
        tail = 0;
      endPos = (Value *)tail;
      beginPos = beginPos ? beginPos : endPos;
    }
    ++size;
    return endPos++;
  }
  void push(const Value &v) {
    Value *slot = allocateSlot();
    new (slot) Value(v);
  }
};
class BSNavmesh;
class BSNavmeshObstacleCutter {
public:
  void *spObstacle, *pUndoData;
  char OverlappedTriangles[24];
  BSNavmeshObstacleCutter();
  ~BSNavmeshObstacleCutter();
  bool UndoNavmeshCut(BSNavmesh &, BSNavmeshObstacleUndoData &, bool);
  bool ResetNavmesh(BSNavmesh &, BSNavmeshObstacleUndoData &, bool);
  bool CutNavmesh(BSNavmesh &, const NiPointer<BSNavmeshObstacleData> &, bool,
                  bool);
};
class BSNavmesh {
  char geometry[256];
  struct {
    BSNavmeshObstacleUndoData **data;
    unsigned capacity;
    unsigned state;
    unsigned size;
  } Obstacles;

public:
  void RemoveObstacleUndoData(unsigned);
  bool RemoveObstacle(unsigned, bool);
};
// src: PC_PDB_2019 0x1424b5650
bool BSNavmesh::RemoveObstacle(unsigned aiUndoDataIndex, bool abUpdateState) {
  NavMemoryScope context;
  BSNavmeshObstacleUndoData *undo = Obstacles.data[aiUndoDataIndex];
  if (aiUndoDataIndex == Obstacles.size - 1) {
    BSNavmeshObstacleCutter cutter;
    switch (undo->eState) {
    case 1:
      cutter.UndoNavmeshCut(*this, *undo, abUpdateState);
    case 2:
      cutter.ResetNavmesh(*this, *undo, abUpdateState);
    case 3:
      RemoveObstacleUndoData(aiUndoDataIndex);
    }
    return true;
  }
  ChunkQueue_1424be0d0 obstaclesToReAdd;
  BSNavmeshObstacleCutter cutter;
  unsigned i = Obstacles.size - 1;
  for (; i != aiUndoDataIndex - 1; --i) {
    switch (Obstacles.data[i]->eState) {
    case 1:
      cutter.UndoNavmeshCut(*this, *Obstacles.data[i], abUpdateState);
      if (i > aiUndoDataIndex) {
        const NiPointer<BSNavmeshObstacleData> &obstacle =
            Obstacles.data[i]->spObstacle;
        obstaclesToReAdd.push(obstacle);
      }
    case 2:
      cutter.ResetNavmesh(*this, *Obstacles.data[i], abUpdateState);
    case 3:
      RemoveObstacleUndoData(i);
    }
  }
  for (; i != ~0u && Obstacles.data[i]->eState == 2; --i) {
    cutter.ResetNavmesh(*this, *Obstacles.data[i], abUpdateState);
    RemoveObstacleUndoData(i);
  }
  ChunkQueue_1424be0d0::Page *page = obstaclesToReAdd.head;
  ChunkQueue_1424be0d0::Value *p = obstaclesToReAdd.beginPos,
                              *end = page->entries + 128;
  unsigned remaining = obstaclesToReAdd.size;
  while (remaining--) {
    cutter.CutNavmesh(*this, *p, true, true);
    if (++p >= end && (page = page->next) != 0) {
      p = page->entries;
      end = p + 128;
    }
  }
  return true;
}
}   // namespace f4m_1424b5650
