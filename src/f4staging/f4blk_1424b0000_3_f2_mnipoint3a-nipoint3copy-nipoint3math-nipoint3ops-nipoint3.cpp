// src/f4staging/f4blk_1424b0000_3_f2_mnipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"

// @f4 0x1424b3ab0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b3ab0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class BSNavmeshMath {
public:
  static float DistanceFromLine(const NiPoint3A &arPointC,
                                const NiPoint3A &arLineStartC,
                                const NiPoint3A &arLineEndC);
};

struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter();
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMaxDistAbove, fMaxDistBelow;
};
class BSPathing {
public:
  virtual ~BSPathing();
  FindTriangleForLocationFilterCheckDeltaZ DefaultTriangleFilter;
};
extern BSPathing *DAT_1458ceb18;

struct BSNavmeshVertex {
  NiPoint3 Location;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned int TriangleFlags;
  unsigned char ucTraversalFlags;
  bool IsEdgeLink(int aiEdge) const {
    return (TriangleFlags & (1 << aiEdge)) != 0;
  }
};

class BSNavmesh;
// The call passes the mesh first and the height output fourth.
unsigned short FUN_1424b2700(const BSNavmesh *self, const NiPoint3 &arLocation,
                             FindTriangleForLocationFilter &arFilter,
                             float &arfOutZDiff);
class BSNavmeshGrid {
public:
  unsigned iGridSize;
  float fColumnSectionLen, fRowSectionLen;
  NiPoint3 GridBoundsMin, GridBoundsMax;
  BSTArray<unsigned short, BSTArrayHeapAllocator> *GridData;
  void GetTriangleData(
      const NiPoint3 &aLoc,
      const BSTArray<unsigned short, BSTArrayHeapAllocator> *&apArray) const;
};
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshClosedDoorInfo;
struct BSNavmeshCoverEdge;

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

  BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
  BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
  BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
  BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
  unsigned char
      CoverMap[48]; // The cover index map occupies the space before MeshGrid.
  BSNavmeshGrid MeshGrid;
  bool IsPointInsideTriangle(unsigned short asTriangleIndex,
                             const NiPoint3 &arLocation,
                             FindTriangleForLocationFilter &arFilter,
                             float &arfRetZDiff) const;

  NiPoint3 GetNormal(unsigned short apTriangle) const;
  NiPoint3 MoveAwayFromEdge(const NiPoint3 &aLocation, float afDistance);

  unsigned short FindTriangleForLocation(const NiPoint3 &arLocation) const {
    float fZDiff;
    return FUN_1424b2700(this, arLocation, DAT_1458ceb18->DefaultTriangleFilter,
                         fZDiff);
  }
  unsigned short GetVertexIndex(unsigned short ausTriangle,
                                unsigned int auiVertex) const {
    return static_cast<const BSNavmeshTriangle *>(Triangles.data)[ausTriangle]
        .Vertices[auiVertex];
  }
  __forceinline void PushFromEdge(NiPoint3 &arResult, const NiPoint3 &aLocation,
                                  float afDistance, unsigned short ausTriangle,
                                  int aiEdge) const {
    unsigned short usStart = GetVertexIndex(ausTriangle, aiEdge);
    unsigned short usEnd = GetVertexIndex(ausTriangle, (aiEdge + 1) % 3);
    const BSNavmeshVertex *vertices =
        static_cast<const BSNavmeshVertex *>(Vertices.data);
    const NiPoint3 &rStart = vertices[usStart].Location;
    // Keep the three line-distance arguments aligned for vector loads.
    __declspec(align(16)) NiPoint3A end(vertices[usEnd].Location);
    __declspec(align(16)) NiPoint3A start(rStart);
    __declspec(align(16)) NiPoint3A point(aLocation);
    float fEdgeDistance = BSNavmeshMath::DistanceFromLine(point, start, end);
    if (fEdgeDistance < afDistance) {
      NiPoint3 triangleNormal = GetNormal(ausTriangle);
      NiPoint3 direction = triangleNormal.UnitCross(vertices[usStart].Location -
                                                    vertices[usEnd].Location);

      arResult += direction * (afDistance - fEdgeDistance);
    }
  }
};

// The mesh is the first argument, followed by the location, filter and height
// output.
// @f4-second-body 0x1424b2700
unsigned short FUN_1424b2700(const BSNavmesh *self, const NiPoint3 &arLocation,
                             FindTriangleForLocationFilter &arFilter,
                             float &arfOutZDiff) {
  unsigned short best = 0xffff;
  float bestDistance = FLT_MAX;
  const BSTArray<unsigned short, BSTArrayHeapAllocator> *ptriArray = 0;
  self->MeshGrid.GetTriangleData(arLocation, ptriArray);
  if (ptriArray) {
    unsigned count = ptriArray->size;
    bool found = false;
    for (unsigned i = 0; i < count && !found; ++i) {
      unsigned short index =
          static_cast<const unsigned short *>(ptriArray->data)[i];
      const BSNavmeshTriangle &triangle =
          static_cast<const BSNavmeshTriangle *>(self->Triangles.data)[index];
      float fzdiff;
      if (!((unsigned char)(triangle.TriangleFlags >> 5) & 1) &&
          self->IsPointInsideTriangle(index, arLocation, arFilter, fzdiff)) {
        fzdiff = fabsf(fzdiff);
        if (fzdiff < bestDistance) {
          best = index;
          bestDistance = fzdiff;
          found = fzdiff < 1.0f;
        }
      }
    }
    if (best != 0xffff)
      arfOutZDiff = bestDistance;
  }
  return best;
}

// src: PC_PDB_2019 0x1424b3ab0
NiPoint3 BSNavmesh::MoveAwayFromEdge(const NiPoint3 &aLocation,
                                     float afDistance) {
  NiPoint3 result = aLocation;
  unsigned short usTriangle = FindTriangleForLocation(aLocation);
  if (usTriangle != 0xffff) {
    unsigned short triArray[3];
    unsigned short usTriCount = 0;
    const BSNavmeshTriangle &rTriangle =
        static_cast<const BSNavmeshTriangle *>(Triangles.data)[usTriangle];
    for (int i = 0; i < 3; ++i) {
      if (!rTriangle.IsEdgeLink(i) && rTriangle.Triangles[i] != 0xffff)
        triArray[usTriCount++] = rTriangle.Triangles[i];
      else
        PushFromEdge(result, aLocation, afDistance, usTriangle, i);
    }
    for (unsigned int uiTri = 0; uiTri < usTriCount; ++uiTri) {
      // Each neighbor occupies a full index slot before the normal lookup
      // narrows it.
      unsigned long long uiNeighbor = triArray[uiTri];
      const BSNavmeshTriangle &rNeighbor =
          static_cast<const BSNavmeshTriangle *>(
              Triangles.data)[(unsigned int)uiNeighbor];
      for (int i = 0; i < 3; ++i) {
        if (!rNeighbor.IsEdgeLink(i) && rNeighbor.Triangles[i] == 0xffff)
          PushFromEdge(result, aLocation, afDistance,
                       (unsigned short)uiNeighbor, i);
      }
    }
  }
  return result;
}
}   // namespace f4m_1424b3ab0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
