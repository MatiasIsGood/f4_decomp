// src/f4staging/f4blk_142480000_a_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x14248a5b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14248a5b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  BSNavmeshBounds() throw();  /* Q14: nonthrowing bounds and array operations */
  ~BSNavmeshBounds() throw(); /* Q14: nonthrowing bounds and array operations */
  bool IsPointInBounds(const NiPoint3 &) const
      throw(); /* Q14: nonthrowing bounds and array operations */
};
class BSNavmeshInfo {
public:
  bool GetBounds(BSNavmeshBounds &) const throw(); /* Q14: nonthrowing bounds and array operations */
};
typedef const BSNavmeshInfo *Mesh;
class MeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class ScrapMeshArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit ScrapMeshArray(unsigned reserve) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, reserve, sizeof(Mesh));
  }
  ~ScrapMeshArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  Mesh &operator[](unsigned i) { return static_cast<Mesh *>(data)[i]; }
  void Append(Mesh mesh) throw() {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      index = AddUninitialized(allocator, capacity, sizeof(Mesh));
    }
    if (index != UINT32_MAX)
      new (&(*this)[index]) Mesh(mesh);
  }
  void RemoveAt(unsigned i) throw() {
    unsigned following = size - i - 1;
    unsigned count = following < 1 ? following : 1;
    MoveItems(data, i, size - count, count, sizeof(Mesh));
    --size;
  }
};
extern bool FUN_14248b9a0(const MeshArray *,
                          ScrapMeshArray &) throw(); /* Q14: nonthrowing bounds and array operations */
class BSPathingCell;

class BSPathingLocation {
  NiPoint3 Location;
  Mesh pNavMesh;
  const MeshArray *pNavMeshes;
  BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void SetReachable(unsigned value) { uiFlags = (uiFlags & ~1u) | value; }
  bool AreAllMeshesReachable() const throw(); /* Q14: nonthrowing bounds and array operations */
public:
  bool ResolveNavMeshInfoOnly();
};

// src: PC_PDB_2019 0x14248a5b0
bool BSPathingLocation::ResolveNavMeshInfoOnly() {
  bool result = false;
  if ((uiFlags & 2u) <= 0 && (pNavMesh || pNavMeshes)) {
    if (pNavMesh) {
      result = true;
    } else {
      ScrapMeshArray allMeshes(pNavMeshes->size);
      FUN_14248b9a0(pNavMeshes, allMeshes);
      for (unsigned i = 0; i < allMeshes.size; ++i) {
        Mesh mesh = allMeshes[i];
        BSNavmeshBounds bounds;
        if (mesh->GetBounds(bounds)) {
          if (bounds.IsPointInBounds(Location)) {
            if (allMeshes.data)
              allMeshes.size = 0;
            allMeshes.Append(mesh);
          } else {
            allMeshes.RemoveAt(i);
            --i;
          }
        }
      }
      if (allMeshes.size == 1) {
        pNavMesh = allMeshes[0];
        pNavMeshes = 0;
        SetReachable(true);
        result = true;
      } else {
        SetReachable(AreAllMeshesReachable());
        result = (uiFlags & 1) != 0;
      }
    }
  }
  return result;
}
}   // namespace f4m_14248a5b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
