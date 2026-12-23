// src/f4staging/f4blk_142480000_e_f5_mbsintrusiverefcounted-bsscraparray-bstarray-nipoint2-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include <math.h>
#include <new>

// @f4 0x14248e920
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14248e920 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;

// The thread's memory context, set for a scope.
struct MemoryContextScope {
  unsigned uiPrevious;
  explicit MemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

extern const float DAT_142c4b1b0; // Vertical distance scale beyond the 256-unit allowance.
extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

typedef NiPoint3 BSNavmeshVertex;

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned int uiTriangleFlags;
  unsigned char cFlags;
  bool GetTriangleFlag(unsigned int auiBit) const { return ((uiTriangleFlags >> auiBit) & 1) != 0; }

  char GetNeighborCount() const {
    char ccount = 0;
    for (unsigned short i = 0; i < 3; ++i) {
      if (Triangles[i] != 0xffff)
        ++ccount;
    }
    return ccount;
  }
};

struct BSNavmeshEdgeVertices {
  const BSNavmeshVertex *pVertex1;
  const BSNavmeshVertex *pVertex2;
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *pCurrent;
  explicit BSTArrayIterator(T *apCurrent) : pCurrent(apCurrent) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class NavmeshArray : public BSTArray<T, Allocator> {
public:
  NavmeshArray() {}
  explicit NavmeshArray(uint32_t auiReserveSize) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~NavmeshArray() {
    if (this->QBuffer()) {
      this->Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<T> iterator;
  iterator begin() const {
    T *pFirst;
    if (!size)
      pFirst = 0;
    else
      pFirst = static_cast<T *>(data);
    return iterator(pFirst);
  }
  iterator end() const {
    T *pLast;
    if (!size)
      pLast = 0;
    else
      pLast = static_cast<T *>(data) + size;
    return iterator(pLast);
  }
  uint32_t QSize() const { return size; }
  T &operator[](uint32_t auiIndex) const { return static_cast<T *>(data)[auiIndex]; }
  uint32_t Add(const T &arItem) {
    uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    new (static_cast<T *>(data) + uiIndex) T(arItem);
    return uiIndex;
  }
};
template <class T> class BSScrapArray : public NavmeshArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(uint32_t auiReserveSize) : NavmeshArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *pObject = pPtr;
    if (pObject) {
      if (pObject->DecRef() == 0)
        delete pObject;
    }
  }
  operator T *() const { return pPtr; }
  T *operator->() const { return pPtr; }
  T *pPtr;
};

enum EDGE_EXTRA_INFO_TYPE { kBlockedEdge = 1 };
class BSNavmesh;

struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshEdgeHandle(BSNavmesh *apNavMesh, unsigned short ausTriangle, int aiEdge) {
    Triangle.pNavMesh = apNavMesh;
    Triangle.usTriangle = ausTriangle;
    iEdge = aiEdge;
  }
  BSFastNavmeshTriHandle Triangle;
  int iEdge;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  virtual unsigned int GetNavMeshID() const;
  NavmeshArray<BSNavmeshVertex> Vertices;
  NavmeshArray<BSNavmeshTriangle> Triangles;

  int FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge, const NiPoint2 &aStartPoint, const NiPoint2 &aEndPoint,
                          NiPoint2 *apReturnIntersection);
  bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh *&arpReturnNavMesh,
                       unsigned short &arOtherTriangleIndex, int &arOtherEdgeIndex);
  BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex);
  static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle &arEdge);

  const BSNavmeshTriangle *GetTriangle(unsigned short ausTriangle) const {
    if (ausTriangle < Triangles.QSize())
      return &Triangles[ausTriangle];
    return 0;
  }
  NiPoint3 GetTriangleCenter(unsigned short ausTriangle) const {
    const BSNavmeshTriangle &triangle = Triangles[ausTriangle];
    NiPoint3 center = Vertices[triangle.Vertices[0]];
    center += Vertices[triangle.Vertices[1]];
    center += Vertices[triangle.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};

struct BSNavmeshMath {
  static void ClosestPointOnSegmentToLine(const NiPoint2 &aSegmentStart, const NiPoint2 &aSegmentEnd,
                                          const NiPoint2 &aLineStart, const NiPoint2 &aLineEnd, NiPoint2 &arRetPoint);
};

class BSPathingLOSMap {
public:
  char NavMeshToOffsetMap[48];
  signed char *pTriangleScores;
  NavmeshArray<BSTSmartPointer<BSNavmesh> > NavMeshes;
  unsigned int iTotalTriangleCount;
  unsigned int iTotalTrianglesSeen;
  unsigned int iTotalTrianglesUnseen;
  signed char cMaxScore;
  signed char cMinScore;
  NiPoint3 Center;
  float fRadius;
  long uiRefCount;

  void ClearUnseenTriangles();
  bool GetOffsetForNavMesh(unsigned int aNavMeshID, unsigned int &aRetOffset);
};

// Both calls pass the location as the receiver. Its shared declaration contains only fields.
extern bool FUN_142489a90(BSPathingLocation *self);                                            // BSPathingLocation::ResolveNavMeshInfo
extern bool FUN_1424898f0(const BSPathingLocation *self, BSTSmartPointer<BSNavmesh> &arRetNavMesh,
                          unsigned short &arRetTriangle);                                      // BSPathingLocation::GetNavMeshAndTriangle

// A triangle the sight line crossed: its slot in the map's scores and its neighbor count.
struct CrossedTriangle {
  CrossedTriangle(unsigned int auiIndex, signed char acScore) : uiIndex(auiIndex), cScore(acScore) {}
  unsigned int uiIndex;
  signed char cScore;
};

class BSPathing {
public:
  bool ComputeLineOfSightMapForLocation(BSPathingLocation &aLocation, BSTSmartPointer<BSPathingLOSMap> &aspRetMap,
                                        bool abClearUnseen, float afSightRadius, float afHeading);
};

// src: PC_PDB_2019 0x14248e920
bool BSPathing::ComputeLineOfSightMapForLocation(BSPathingLocation &aLocation,
                                                 BSTSmartPointer<BSPathingLOSMap> &aspRetMap, bool abClearUnseen,
                                                 float afSightRadius, float afHeading) {
  MemoryContextScope context(74);
  if (aspRetMap->NavMeshes.QSize() == 0 || !FUN_142489a90(&aLocation))
    return false;

  unsigned short goalTriangle = 0xffff;
  BSTSmartPointer<BSNavmesh> spGoalMesh;
  if (!FUN_1424898f0(&aLocation, spGoalMesh, goalTriangle))
    return false;

  if (abClearUnseen)
    aspRetMap->ClearUnseenTriangles();

  NiPoint2 goal(aLocation.Location.x, aLocation.Location.y);
  NiPoint3 center = aspRetMap->Center;
  float fradius = aspRetMap->fRadius;
  float fradiusSqr = fradius * fradius;
  NiPoint3 heading = DAT_145c08da0;
  if (afHeading >= 0.0f) {
    heading.x = sinf(afHeading);
    heading.y = cosf(afHeading);
  }

  BSPathingLOSMap *pMap = aspRetMap;
  for (unsigned int imesh = 0; imesh < pMap->NavMeshes.QSize(); ++imesh, pMap = aspRetMap) {
    BSNavmesh *pMesh = pMap->NavMeshes[imesh];
    if (pMesh)
      _InterlockedIncrement(reinterpret_cast<long*>(&pMesh->uiRefCount));
    unsigned int itriangleOffset = 0;
    if (!aspRetMap->GetOffsetForNavMesh(pMesh->GetNavMeshID(), itriangleOffset)) {
      if (pMesh->DecRef() == 0)
        delete pMesh;
      continue;
    }

    unsigned int itriangle = 0;
    while (itriangle < pMesh->Triangles.QSize()) {
      do {
        if (aspRetMap->pTriangleScores[itriangle + itriangleOffset] == 127 &&
            !pMesh->Triangles[(unsigned short)itriangle].GetTriangleFlag(5) &&
            !(pMesh->Triangles[(unsigned short)itriangle].cFlags & 0x10))
          break;
        ++itriangle;
      } while (itriangle < pMesh->Triangles.QSize());
      if (itriangle >= pMesh->Triangles.QSize())
        break;

      const BSNavmeshTriangle &triangle = pMesh->Triangles[(unsigned short)itriangle];
      NiPoint3 triangleCenter = pMesh->GetTriangleCenter((unsigned short)itriangle);
      if (fradius != 0.0f) {
        float dx = triangleCenter.x - center.x;
        float dy = triangleCenter.y - center.y;
        float dz = triangleCenter.z - center.z;
        float excessHeight = fabsf(dz) - 256.0f;
        float weightedHeight = excessHeight > 0.0f ? excessHeight : 0.0f;
        weightedHeight *= DAT_142c4b1b0;
        if (dx * dx + dy * dy + weightedHeight * weightedHeight > fradiusSqr) {
          ++itriangle;
          continue;
        }
      }

      if (afSightRadius > 0.0f || afHeading >= 0.0f) {
        NiPoint3 toTriangle = triangleCenter - aLocation.Location;
        if ((afSightRadius > 0.0f &&
             toTriangle.Dot(toTriangle) > afSightRadius * afSightRadius) ||
            (afHeading >= 0.0f &&
             heading.x * toTriangle.x + heading.y * toTriangle.y + heading.z * toTriangle.z < 0.0f)) {
          unsigned int iindex = itriangle + itriangleOffset;
          if (aspRetMap->pTriangleScores[iindex] == 127)
            aspRetMap->pTriangleScores[iindex] = -triangle.GetNeighborCount();
          ++itriangle;
          continue;
        }
      }

      NiPoint2 start(triangleCenter.x, triangleCenter.y);
      NiPoint2 end(goal.x, goal.y);
      NiPoint2 intersection;
      unsigned short uscurrentTri = (unsigned short)itriangle;
      BSNavmesh *pcurrentMesh = pMesh;
      unsigned int icurrentOffset = itriangleOffset;
      bool breached = false;
      BSScrapArray<CrossedTriangle> crossedTriangles(64);

      crossedTriangles.Add(CrossedTriangle((unsigned short)itriangle + icurrentOffset,
                                           pMesh->Triangles[(unsigned short)itriangle].GetNeighborCount()));

      if ((unsigned short)itriangle == goalTriangle && spGoalMesh == pMesh) {
        breached = true;
      } else {
        int iedge = pMesh->FindInterectingEdge((unsigned short)itriangle, -1, start, end, &intersection);
        while (iedge != -1) {
          BSNavmesh *potherMesh;
          int iotherEdge;
          unsigned short usotherTri;
          if (!pcurrentMesh->GetMatchingEdge(uscurrentTri, iedge, potherMesh, usotherTri, iotherEdge))
            break;
          const BSNavmeshTriangle *potherTriangle = potherMesh->GetTriangle(usotherTri);
          if (BSNavmesh::GetEdgeType(BSFastNavmeshEdgeHandle(pcurrentMesh, uscurrentTri, iedge)) == kBlockedEdge)
            break;
          if (!potherTriangle || (potherTriangle->cFlags & 0x10) || (potherTriangle->cFlags & 8))
            break;
          if (potherMesh != pcurrentMesh) {
            if (!aspRetMap->GetOffsetForNavMesh(potherMesh->GetNavMeshID(), icurrentOffset))
              break;
            BSNavmeshEdgeVertices otherEdgeVerts = potherMesh->GetEdgeVertices(usotherTri, iotherEdge);
            NiPoint2 otherEdgeVert1(otherEdgeVerts.pVertex1->x, otherEdgeVerts.pVertex1->y);
            NiPoint2 otherEdgeVert2(otherEdgeVerts.pVertex2->x, otherEdgeVerts.pVertex2->y);
            BSNavmeshMath::ClosestPointOnSegmentToLine(otherEdgeVert1, otherEdgeVert2, intersection, end, intersection);
          }
          uscurrentTri = usotherTri;
          pcurrentMesh = potherMesh;
          unsigned int iindex = icurrentOffset + usotherTri;
          bool bcrossed = false;
          for (CrossedTriangle &crossed : crossedTriangles) {
            if (crossed.uiIndex == iindex) {
              bcrossed = true;
              break;
            }
          }
          if (bcrossed)
            break;
          crossedTriangles.Add(CrossedTriangle(iindex, potherMesh->Triangles[usotherTri].GetNeighborCount()));

          NiPoint2 newIntersection;
          iedge = potherMesh->FindInterectingEdge(usotherTri, iotherEdge, intersection, end, &newIntersection);
          intersection = newIntersection;
          if (uscurrentTri == goalTriangle && spGoalMesh == pcurrentMesh) {
            breached = true;
            break;
          }
        }
      }

      if (breached) {
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i)
          aspRetMap->pTriangleScores[crossedTriangles[i].uiIndex] = crossedTriangles[i].cScore;
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i) {
          if (aspRetMap->cMaxScore == 3)
            break;
          if (crossedTriangles[i].cScore > aspRetMap->cMaxScore)
            aspRetMap->cMaxScore = crossedTriangles[i].cScore;
        }
      } else {
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i) {
          if (aspRetMap->pTriangleScores[crossedTriangles[i].uiIndex] == 127)
            aspRetMap->pTriangleScores[crossedTriangles[i].uiIndex] = -crossedTriangles[i].cScore;
        }
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i) {
          if (aspRetMap->cMinScore == -3)
            break;
          if (-crossedTriangles[i].cScore < aspRetMap->cMinScore)
            aspRetMap->cMinScore = -crossedTriangles[i].cScore;
        }
      }
      ++itriangle;
    }
    if (pMesh->DecRef() == 0)
      delete pMesh;
  }
  return true;
}
}   // namespace f4m_14248e920
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
