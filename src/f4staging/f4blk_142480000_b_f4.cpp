// src/f4staging/f4blk_142480000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14248b5b0
namespace f4m_14248b5b0 {
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned);
extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];
struct ScrapGrowth {
  const void **table;
  BSScrapArrayAllocator *allocator;
  ScrapGrowth(BSScrapArrayAllocator *owner)
      : table(DAT_142c49db8), allocator(owner) {}
  ~ScrapGrowth() { table = DAT_142c496c8; }
};
struct BSNavmeshInfo {
  char locationAndDoors[24];
  unsigned *pAdjacentMeshesA;
  unsigned *dynamicMeshes;
  unsigned dynamicCapacity;
  unsigned dynamicReserved;
  unsigned dynamicCount;
  unsigned arrayReserved;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  unsigned short adjacentCount() const {
    return (unsigned short)(usAdjacentMeshCount + dynamicCount);
  }
  unsigned adjacentID(unsigned short i) const {
    unsigned id = 0;
    if (i < usAdjacentMeshCount) {
      if (pAdjacentMeshesA)
        id = pAdjacentMeshesA[i];
    } else {
      i -= usAdjacentMeshCount;
      if (i < dynamicCount)
        id = dynamicMeshes[i];
    }
    return id;
  }
};

typedef const BSNavmeshInfo *Mesh;
struct MeshList : BSTArrayHeapAllocator, BSTArrayBase {};
class ReachableList : public BSScrapArrayAllocator {
public:
  BSTArrayBase list;
  explicit ReachableList(unsigned count) {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(&list);
    ScrapGrowth growth(this);
    FUN_141b10d50(&list, &growth, count, sizeof(Mesh));
  }
  ~ReachableList() {
    if (data) {
      Deallocate();
      list.size = 0;
    }
    FUN_141b10fc0(&list);
  }
  void add(Mesh const &mesh) {
    unsigned index;
    {
      ScrapGrowth growth(this);
      index = list.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(growth), capacity,
          sizeof(Mesh));
    }
    if (index != ~0u) {
      Mesh *dest = static_cast<Mesh *>(data) + index;
      if (dest)
        *dest = mesh;
    }
  }
};
class BSNavmeshInfoMap {
public:
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id);
  virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *DAT_145a05f90;
inline bool containsMesh(const ReachableList &list, Mesh mesh) {
  unsigned found = ~0u;
  for (unsigned i = 0; i < list.list.size && found == ~0u; ++i)
    if (static_cast<Mesh const *>(list.data)[i] == mesh)
      found = i;
  return found != ~0u;
}
inline bool containsMesh(const MeshList &meshes, Mesh mesh) {
  unsigned found = ~0u;
  for (unsigned i = 0; i < meshes.size && found == ~0u; ++i)
    if (static_cast<Mesh const *>(meshes.data)[i] == mesh)
      found = i;
  return found != ~0u;
}
class BSPathingLocation {
  char Location[16];
  Mesh pNavMesh;
  const MeshList *pNavMeshes;
  bool AreAllMeshesReachable() const;
};

// src: PC_PDB_2019 0x14248b5b0
bool BSPathingLocation::AreAllMeshesReachable() const {
  bool result = pNavMesh != 0;
  if (!result && pNavMeshes && pNavMeshes->size) {
    const unsigned short count =
        static_cast<Mesh *>(pNavMeshes->data)[0]->adjacentCount();
    ReachableList reachableMeshes(pNavMeshes->size);
    reachableMeshes.add(static_cast<Mesh *>(pNavMeshes->data)[0]);
    for (unsigned short j = 0; j < count; ++j) {
      BSNavmeshInfoMap *map = DAT_145a05f90;
      Mesh mesh = map->GetNavMeshInfo(
          static_cast<Mesh *>(pNavMeshes->data)[0]->adjacentID(j));
      if (containsMesh(*pNavMeshes, mesh))
        reachableMeshes.add(mesh);
    }
    if (reachableMeshes.list.size != pNavMeshes->size) {
      bool changed;
      do {
        changed = false;
        for (unsigned i = 1; i < reachableMeshes.list.size; ++i) {
          Mesh node = static_cast<Mesh *>(reachableMeshes.data)[i];
          const BSNavmeshInfo &info = *node;
          const unsigned short edges =
              (unsigned short)(info.usAdjacentMeshCount + info.dynamicCount);
          for (unsigned short j = 0; j < edges; ++j) {
            BSNavmeshInfoMap *map = DAT_145a05f90;
            Mesh mesh = map->GetNavMeshInfo(node->adjacentID(j));
            if (containsMesh(*pNavMeshes, mesh) &&
                !containsMesh(reachableMeshes, mesh)) {
              reachableMeshes.add(mesh);
              changed = true;
            }
          }
        }
      } while (changed);
    }
    result = reachableMeshes.list.size == pNavMeshes->size;
  }
  return result;
}
}   // namespace f4m_14248b5b0
