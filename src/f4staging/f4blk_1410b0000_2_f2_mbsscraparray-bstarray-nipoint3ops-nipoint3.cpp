// src/f4staging/f4blk_1410b0000_2_f2_mbsscraparray-bstarray-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1410b2eb0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410b2eb0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs)
      : pNavmesh(rhs.pNavmesh), usTriangle(rhs.usTriangle) {}
  bool operator==(const BSFastNavmeshTriHandle &rhs) const {
    return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdge;
  BSFastNavmeshEdgeHandle() {}
  BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle &tri, int edge)
      : BSFastNavmeshTriHandle(tri), iEdge(edge) {}
};
struct BSNavmeshEdgeVertices {
  const NiPoint3 *pVertex1, *pVertex2;
};
enum EDGE_EXTRA_INFO_TYPE {};
struct BSNavmeshTriangle {
  char links[0x14];
  unsigned char ucTraversalFlags;
  char triangleState[3];
};
class BSNavmesh {
public:
  char meshState[0x28];
  BSNavmeshTriangle *Triangles;
  BSNavmeshEdgeVertices GetEdgeVertices(unsigned short, int);
  static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle &);
  static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                              BSFastNavmeshEdgeHandle &);
};
struct FindTriangleForLocationFilter {
  virtual bool Check() const;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  float fMaxDeltaZUp, fMaxDeltaZDown;
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class BSPathingLocation {
public:
  bool ResolveNavMeshInfo(FindTriangleForLocationFilter &);
  bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation &) const;
};
namespace CombatMathUtilities {
class LineSegment {
public:
  NiPoint3 Origin, Direction;
  float fLengthSquared;
  LineSegment(const NiPoint3 &first, const NiPoint3 &last) {
    Origin.x = first.x;
    Origin.y = first.y;
    Origin.z = first.z;
    const float z = last.z - first.z;
    const float y = last.y - first.y;
    const float x = last.x - first.x;
    Direction.x = x;
    Direction.y = y;
    Direction.z = z;
    fLengthSquared = Direction.x * Direction.x + Direction.y * Direction.y +
                     Direction.z * Direction.z;
  }
};
float CalculateXYDistanceSquared(const LineSegment &, const NiPoint3 &);
} // namespace CombatMathUtilities
extern bool TraversalFlagsAreCompatible(unsigned char, unsigned char);
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned count) {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                   sizeof(T));
  }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void PushBack(const T &value) {
    unsigned i;
    {
      unsigned available = capacity;
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      i = AddUninitialized(allocator, available, sizeof(T));
    }
    new (&(*this)[i]) T(value);
  }
  void EmplaceBack(const BSFastNavmeshTriHandle &tri, const int &edge) {
    unsigned i;
    {
      unsigned available = capacity;
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      i = AddUninitialized(allocator, available, sizeof(T));
    }
    if (i != ~0u)
      new (&(*this)[i]) T(tri, edge);
  }
  unsigned Find(const BSFastNavmeshTriHandle &value) const {
    unsigned result = ~0u;
    unsigned i = 0;
    if (i < size) {
      const T *p = static_cast<const T *>(data);
      do {
        if (result != ~0u)
          break;
        if (*p == value)
          result = i;
        ++p;
      } while (++i < size);
    }
    return result;
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
extern const float DAT_142c4b1c4;
class CombatUtilities {
public:
  static bool CheckNavmeshLocation(BSPathingLocation &, float,
                                   unsigned char) throw();
};

// src: PC_PDB_2019 0x1410b2eb0
bool CombatUtilities::CheckNavmeshLocation(
    BSPathingLocation &arLocation, float afRadius,
    unsigned char aucTraversalFlags) throw() {
  FindTriangleForLocationTraversableFilter filter(aucTraversalFlags, 0,
                                                  DAT_142c4b1c4);
  BSFastNavmeshTriLocation location;
  if (!arLocation.ResolveNavMeshInfo(filter) ||
      !arLocation.GetFastNavMeshTriLocation(location))
    return false;
  bool valid = true;
  float radiusSquared = afRadius * afRadius;
  BSScrapArray<BSFastNavmeshEdgeHandle> edgeArray(32);
  edgeArray.PushBack(BSFastNavmeshEdgeHandle(location, -1));
  for (unsigned i = 0; i < edgeArray.size; ++i) {
    const BSFastNavmeshEdgeHandle *entries =
        static_cast<BSFastNavmeshEdgeHandle *>(edgeArray.data);
    const BSFastNavmeshEdgeHandle &current = entries[i];
    for (int edge = 0; edge < 3 && valid; ++edge) {
      if (edge == current.iEdge)
        continue;
      BSNavmeshEdgeVertices edgeVertices =
          current.pNavmesh->GetEdgeVertices(current.usTriangle, edge);
      float distanceSquared;
      {
        CombatMathUtilities::LineSegment segment(*edgeVertices.pVertex1,
                                                 *edgeVertices.pVertex2);
        distanceSquared = CombatMathUtilities::CalculateXYDistanceSquared(
            segment, location.Location);
      }
      if (distanceSquared < radiusSquared) {
        BSFastNavmeshEdgeHandle tested(current, edge), neighbor;
        const EDGE_EXTRA_INFO_TYPE type = BSNavmesh::GetEdgeType(tested);
        if (type != 1 && type != 2 &&
            BSNavmesh::GetMatchingEdge(tested, neighbor)) {
          BSFastNavmeshTriHandle tri = neighbor;
          if (TraversalFlagsAreCompatible(
                  aucTraversalFlags,
                  tri.pNavmesh->Triangles[tri.usTriangle].ucTraversalFlags)) {
            if (edgeArray.Find(tri) == ~0u)
              edgeArray.EmplaceBack(tri, neighbor.iEdge);
          } else
            valid = false;
        } else
          valid = false;
      }
    }
  }
  return valid;
}
}   // namespace f4m_1410b2eb0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
