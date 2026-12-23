// src/f4staging/f4blk_140750000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140750ee0
namespace f4m_140750ee0 {
class TESObjectCELL {
public:
  char form[0x14];
  unsigned formID;
};
class TESWorldSpace {
public:
  char form[0x14];
  unsigned formID;
};
class PathingCell {
public:
  char state[0x14];
  unsigned cellKey;
};
class BSNavmeshInfo {
public:
  char navmeshData[0x50];
  PathingCell *spCell;
};
extern TESObjectCELL *FUN_140776490(const PathingCell *);
extern TESWorldSpace *FUN_140776450(const PathingCell *);
typedef unsigned __int64 CellKey;
extern void FUN_141b10830(unsigned &, CellKey, unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 73; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class InfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
extern void FUN_140754400(InfoArray *, unsigned, unsigned);
extern void *FUN_140752df0(InfoArray *, unsigned);
struct Entry {
  CellKey key;
  InfoArray *value;
  Entry *next;
};
struct CellKeyMap {
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(CellKey key) const {
    unsigned crc;
    FUN_141b10830(crc, key, 0);
    if (!entries)
      return 0;
    return entries + ((capacity - 1) & size_t(crc));
  }
};
class NavMeshInfoMap {
  char formAndNavmeshMaps[0xc8];
  CellKeyMap CKNavMeshInfoMap;
  void RemoveInfoFromCellKeyMap(BSNavmeshInfo *);
};
// src: PC_PDB_2019 0x140750ee0
void NavMeshInfoMap::RemoveInfoFromCellKeyMap(BSNavmeshInfo *apNavMeshInfo) {
  MemoryContext context;
  TESObjectCELL *interior = FUN_140776490(apNavMeshInfo->spCell);
  unsigned cell = interior ? interior->formID : apNavMeshInfo->spCell->cellKey;
  PathingCell *p = apNavMeshInfo->spCell;
  if (!p)
    return;
  unsigned world;
  if (FUN_140776490(p))
    world = 0;
  else {
    TESWorldSpace *space = FUN_140776450(p);
    if (!space)
      return;
    world = space->formID;
  }
  CellKey key = (CellKey(world) << 32) | cell;
  CellKeyMap &map = CKNavMeshInfoMap;
  Entry *e = [&]() -> Entry * {
    Entry *cursor = map.bucket(key);
    if (!cursor || !cursor->next)
      return 0;
    do {
      if (cursor->key == key)
        break;
      cursor = cursor->next;
      if (!cursor)
        break;
      if (cursor == map.sentinel)
        return 0;
    } while (cursor);
    return cursor;
  }();
  if (e) {
    InfoArray *arr = e->value;
    if (arr) {
      int index = -1;
      for (unsigned i = 0; i < arr->size && index == -1; ++i)
        if (static_cast<BSNavmeshInfo **>(arr->data)[i] == apNavMeshInfo)
          index = i;
      if (index != -1) {
        FUN_140754400(arr, index, 1);
        if (!arr->size) {
          unsigned crc;
          FUN_141b10830(crc, key, 0);
          if (map.entries) {
            Entry *e = map.entries + ((map.capacity - 1) & size_t(crc));
            if (e->next) {
              Entry *prev = 0;
              do {
                if (e->key == key) {
                  arr = e->value;
                  Entry *next = e->next;
                  if (next == map.sentinel) {
                    if (prev)
                      prev->next = map.sentinel;
                    e->next = 0;
                  } else {
                    e->next = 0;
                    memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                  }
                  ++map.freeCount;
                  break;
                }
                prev = e;
                e = e->next;
              } while (e != map.sentinel);
            }
          }
          if (arr)
            FUN_140752df0(arr, 1);
        }
      }
    }
  }
}
}   // namespace f4m_140750ee0
