// src/f4staging/f4blk_140240000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14024b620
namespace f4m_14024b620 {
class BGSSaveGameBuffer;
extern void FUN_140d09eb0(BGSSaveGameBuffer *, const void *, unsigned, unsigned,
                          unsigned);
extern void FUN_140d0a110(BGSSaveGameBuffer *, unsigned);
extern void FUN_140d09a20(BGSSaveGameBuffer *, unsigned, unsigned);
extern void FUN_140d09c70(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  void *methods;
  char *buffer;
  unsigned capacity, position;
  template <class T> void write(T const *source, unsigned bytes = sizeof(T)) {
    if (bytes != sizeof(T)) {
      FUN_140d09eb0(this, source, bytes, sizeof(T), 0);
      return;
    }
    T value = *source;
    unsigned end = position + sizeof(T);
    if (end > capacity)
      FUN_140d0a110(this, end);
    *reinterpret_cast<T *>(buffer + position) = value;
    position = end;
  }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
namespace PowerUtils {
struct GridSaveLoadData {
  unsigned from, to, connection;
};
} // namespace PowerUtils
class ChunkQueue_140239720 : private BSTObjectArenaScrapAllocBase {
public:
  typedef PowerUtils::GridSaveLoadData Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ChunkQueue_140239720()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~ChunkQueue_140239720();
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

struct EdgeCollector;
struct CollectorMethods {
  void *invokeMethods[4];
  void (*dispose)(EdgeCollector *, bool);
};
extern const CollectorMethods DAT_142c668c8;
struct EdgeCollector {
  const CollectorMethods *methods;
  ChunkQueue_140239720 *edges;
};
struct CollectEdges {
  EdgeCollector storage;
  void *allocator;
  EdgeCollector *active;
  explicit CollectEdges(ChunkQueue_140239720 &edges) {
    storage.methods = &DAT_142c668c8;
    storage.edges = &edges;
    active = &storage;
  }
  ~CollectEdges() {
    if (active)
      active->methods->dispose(active, active != &storage);
  }
};
struct GridAdjacencyMap {
  void *allocator;
  char table[40];
};
extern void FUN_140224e50(const void *, CollectEdges *const &);
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned &operator[](unsigned i) { return static_cast<unsigned *>(data)[i]; }
};
namespace PowerUtils {
class PowerGrid {
  GridAdjacencyMap AdjacencyMap;
  FormArray LoadGameDataA;
  unsigned LoadElement;
  FormArray CurrentlyPoweredA;
  float fCapacity, fLoad;

public:
  void SaveGame(BGSSaveFormBuffer *);
};

// src: PC_PDB_2019 0x14024b620
void PowerGrid::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  ChunkQueue_140239720 EdgeAndConnectionSaveA;
  {
    CollectEdges visitor(EdgeAndConnectionSaveA);
    FUN_140224e50(AdjacencyMap.table, &visitor);
  }
  unsigned uiedgeASize = EdgeAndConnectionSaveA.size;
  apSaveGameBuffer->write<unsigned>(&uiedgeASize);
  ChunkQueue_140239720::Iterator it = EdgeAndConnectionSaveA.begin();
  ChunkQueue_140239720::Iterator end = EdgeAndConnectionSaveA.end();
  for (; it.value != end.value; it.advance()) {
    FUN_140d09a20(apSaveGameBuffer, it.value->from, 0);
    FUN_140d09a20(apSaveGameBuffer, it.value->to, 0);
    FUN_140d09a20(apSaveGameBuffer, it.value->connection, 0);
  }
  apSaveGameBuffer->write<float>(&fCapacity);
  apSaveGameBuffer->write<float>(&fLoad);
  FormArray *powered = &CurrentlyPoweredA;
  unsigned count = powered ? CurrentlyPoweredA.size : 0;
  FUN_140d09c70(apSaveGameBuffer, count);
  for (unsigned i = 0; i < count; ++i)
    FUN_140d09a20(apSaveGameBuffer, CurrentlyPoweredA[i], 0);
}
} // namespace PowerUtils
}   // namespace f4m_14024b620
