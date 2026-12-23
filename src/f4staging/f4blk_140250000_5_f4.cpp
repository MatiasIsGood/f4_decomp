// src/f4staging/f4blk_140250000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402553c0
namespace f4m_1402553c0 {
struct FlexTriangleMesh;
extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh *);
void FUN_141b10fc0(BSTArrayBase *);
void FUN_141b11250(BSTArrayHeapAllocator *);

namespace NVFlex {
struct PinnedArrayAllocator {
  void *data;
  unsigned capacity;
  void FUN_14026ae90();
  void Deallocate() { FUN_14026ae90(); }
};
static inline void finishAllocator(PinnedArrayAllocator *) {}
static inline void finishAllocator(BSTArrayHeapAllocator *allocator) {
  FUN_141b11250(allocator);
}
template <class T, class Allocator>
class GeometryArray : public Allocator, public BSTArrayBase {
public:
  ~GeometryArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    finishAllocator(this);
  }
};
struct ObjectMapStorage {
  char state[40];
  void FUN_14025a4a0();
  ~ObjectMapStorage() { FUN_14025a4a0(); }
};
struct MeshMapStorage {
  char state[40];
  void FUN_14025a3e0();
  ~MeshMapStorage() { FUN_14025a3e0(); }
};
struct CachedShapeEntry {
  FlexTriangleMesh *mesh;
  char cachedShape[16];
  CachedShapeEntry *next;
  bool occupied() const { return next != 0; }
};
struct MeshUsageStorage {
  unsigned metadata, capacity;
  unsigned freeCount, freeIndex;
  CachedShapeEntry *sentinel;
  void *allocator;
  CachedShapeEntry *entries;
  void FUN_14025a320();
  ~MeshUsageStorage() { FUN_14025a320(); }
};
template <class Storage> struct GeometryMap {
  void *tableState;
  Storage table;
};
struct MeshIterator {
  CachedShapeEntry *entry, *last;
  bool atEmpty() const { return entry < last && entry->next == 0; }
  MeshIterator(const MeshUsageStorage &table) : entry(0), last(0) {
    if (table.entries) {
      entry = table.entries;
      last = entry + table.capacity;
      while (atEmpty())
        ++entry;
    }
  }
  void advance() {
    do {
      ++entry;
    } while (entry < last && !entry->occupied());
  }
};
struct CollisionObjectInfo;
struct Triangle;
struct Quaternion;
struct FlexCollisionGeometry;
struct NiPoint3;
struct NiPoint4;
class CollisionGeometryCache {
public:
  GeometryArray<CollisionObjectInfo, BSTArrayHeapAllocator> objectInfoArray;
  GeometryMap<ObjectMapStorage> objectMap;
  GeometryMap<MeshMapStorage> meshMap;
  GeometryMap<MeshUsageStorage> meshUsage;
  GeometryArray<Triangle, PinnedArrayAllocator> triangleIndices;
  GeometryArray<NiPoint3, PinnedArrayAllocator> triangleVertices;
  GeometryArray<FlexCollisionGeometry, PinnedArrayAllocator> shapeGeometries;
  GeometryArray<int, PinnedArrayAllocator> shapeFlags, shapeOffsets;
  GeometryArray<NiPoint4, PinnedArrayAllocator> shapeAabbMins, shapeAabbMaxs,
      shapePositions;
  GeometryArray<Quaternion, PinnedArrayAllocator> shapeRotations;
  GeometryArray<NiPoint4, PinnedArrayAllocator> shapePrevPositions;
  GeometryArray<Quaternion, PinnedArrayAllocator> shapePrevRotations;
  int updateCounter;
  ~CollisionGeometryCache();
};
// src: PC_PDB_2019 0x1402553c0
CollisionGeometryCache::~CollisionGeometryCache() {
  MeshUsageStorage &table = meshUsage.table;
  MeshIterator it(table);
  CachedShapeEntry *end = table.entries ? table.entries + table.capacity : 0;
  for (; it.entry != end; it.advance())
    flexDestroyTriangleMesh(it.entry->mesh);
}
} // namespace NVFlex
}   // namespace f4m_1402553c0
