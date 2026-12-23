// src/f4staging/f4blk_1424b0000_2_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1424b2d30
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b2d30 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct BSNavmeshVertex {
  NiPoint3 location;
};

struct EdgeEndpoints {
  unsigned short start, end;
};

struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

  const BSNavmeshTriangle &getTriangle(unsigned short index) const {
    return static_cast<const BSNavmeshTriangle *>(Triangles.data)[index];
  }
  const NiPoint3 &getVertex(unsigned short index) const {
    return static_cast<const BSNavmeshVertex *>(Vertices.data)[index].location;
  }

  EdgeEndpoints endpoints(unsigned short triangle, int edge) const {
    EdgeEndpoints out = {getTriangle(triangle).Vertices[edge],
                         getTriangle(triangle).Vertices[(edge + 1) % 3]};
    return out;
  }
  NiPoint3 edgeMidpoint(unsigned short triangle, int edge) const {
    const EdgeEndpoints endpointsForEdge = endpoints(triangle, edge);
    const NiPoint3 &a = getVertex(endpointsForEdge.start);
    const NiPoint3 &b = getVertex(endpointsForEdge.end);
    NiPoint3 sum(a.x + b.x, a.y, a.z);
    sum.y += b.y;
    sum.z += b.z;
    return sum * 0.5f;
  }
  bool FindClosestOpenEdgeForLocation(const NiPoint3 &aLocation, float afRadius,
                                      unsigned short *apRetTriIndex,
                                      int *apRetEdgeIndex,
                                      bool abFlipForStartNode);
};

// src: PC_PDB_2019 0x1424b2d30
bool BSNavmesh::FindClosestOpenEdgeForLocation(const NiPoint3 &aLocation,
                                               float afRadius,
                                               unsigned short *apRetTriIndex,
                                               int *apRetEdgeIndex,
                                               bool abFlipForStartNode) {
  float radiusSquared = afRadius * afRadius;
  unsigned short triangle = 0;
  int selected = -1;
  float best = FLT_MAX;
  float minZ = aLocation.z - 64.0f;
  float maxZ = aLocation.z + 180.0f;
  if (abFlipForStartNode) {
    minZ = aLocation.z - 180.0f;
    maxZ = aLocation.z + 64.0f;
  }
  for (unsigned i = 0; i < Triangles.size; ++i) {
    unsigned short index = static_cast<unsigned short>(i);
    const BSNavmeshTriangle &t = getTriangle(index);
    for (int edge = 0; edge < 3; ++edge) {
      if (t.Triangles[edge] != 0xffff)
        continue;
      NiPoint3 midpoint = edgeMidpoint(index, edge);
      float dx = midpoint.x - aLocation.x;
      float dy = midpoint.y - aLocation.y;
      float xSquared = dx * dx;
      float planar = xSquared + dy * dy;
      const float dz = midpoint.z - aLocation.z;
      float distance = xSquared + dy * dy + dz * dz;
      if (planar < best && ((midpoint.z < maxZ && midpoint.z > minZ) ||
                            distance <= radiusSquared - dz * dz)) {
        triangle = index;
        selected = edge;
        best = distance;
      }
    }
  }
  if (selected == -1)
    return false;
  *apRetTriIndex = triangle;
  *apRetEdgeIndex = selected;
  return true;
}
}   // namespace f4m_1424b2d30
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
