// src/f4staging/f4blk_140780000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x14078e040
namespace f4m_14078e040 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float Length() const { return sqrtf(Dot(*this)); }
  float DistanceSquared2D(const NiPoint3 &p) const {
    float dx = x - p.x, dy = y - p.y;
    return dx * dx + dy * dy;
  }
  float Unitize() {
    float length = Length();
    if (length > 1.0e-6f) {
      float factor = 1.0f / length;
      x *= factor;
      y *= factor;
      z *= factor;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
};
struct BSNavmeshVertex {
  NiPoint3 location;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(this->data)[i];
  }
};
class BSNavmesh {
public:
  char meshData[0x10];
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  void GetCircumCenter2D(unsigned short, NiPoint3 &) const;
  void GetTriangleVertices(unsigned short, const BSNavmeshVertex *&,
                           const BSNavmeshVertex *&,
                           const BSNavmeshVertex *&) const;
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
};
struct BSFastNavmeshEdgeHandle;
template <class Data, class Link> class AStarNode {
public:
  float cost, heuristic;
  Data nodeData;
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;
class PathingRequestSafeStraightLine {
public:
  char requestData[0x58];
  NiPoint3 goalPosition;
  char pathingData[0xc0 - 0x64];
  float fRadius;
};
template <class T> class BSScrapArray;
class BSNavmeshInfo;
class NavMeshSearchSLPoint {
public:
  virtual bool IsGoalNode(const Node *apNode);
  bool CheckPointOnGoalCircle(const NiPoint3 &, const NiPoint3 &, BSNavmesh *,
                              NiPoint3 &);
  char searchData[0x1b8 - 8];
  NiPoint3 GoalLocation, RightUnitVector, TestStartPoint;
  const PathingRequestSafeStraightLine &rCurrentRequest;
  const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  float fMinValidRadius, fMaxValidRadius;
};
// src: PC_PDB_2019 0x14078e040
bool NavMeshSearchSLPoint::IsGoalNode(const Node *apNode) {
  BSNavmesh *mesh = apNode->nodeData.mesh;
  unsigned short triangle = apNode->nodeData.triangle;
  const NiPoint3 target = rCurrentRequest.goalPosition;
  NiPoint3 targetLoc = target;
  NiPoint3 circumCenter;
  mesh->GetCircumCenter2D(triangle, circumCenter);
  float distanceSquared = target.DistanceSquared2D(circumCenter);
  const NiPoint3 &v =
      mesh->Vertices[mesh->Triangles[triangle].Vertices[0]].location;
  NiPoint3 delta = v;
  delta.x -= circumCenter.x;
  delta.y -= circumCenter.y;
  delta.z -= circumCenter.z;
  float radius = delta.Length();
  float outer = radius + fMaxValidRadius;
  if (distanceSquared <= outer * outer) {
    float inner = fMinValidRadius - radius;
    if (!(inner > 0.0f && distanceSquared < inner * inner)) {
      NiPoint3 validPoint;
      if (CheckPointOnGoalCircle(apNode->nodeData.position, targetLoc, mesh,
                                 validPoint)) {
        GoalLocation = validPoint;
        return true;
      }
      if (radius > rCurrentRequest.fRadius) {
        const BSNavmeshVertex *pverts[3];
        mesh->GetTriangleVertices(triangle, pverts[0], pverts[1], pverts[2]);
        float maxProjection = RightUnitVector.Dot(pverts[0]->location - target);
        float minProjection = maxProjection;
        for (int i = 1; i < 3; ++i) {
          float projection = RightUnitVector.Dot(pverts[i]->location - target);
          if (projection > maxProjection)
            maxProjection = projection;
          else if (projection < minProjection)
            minProjection = projection;
        }
        if (minProjection < 0.0f && maxProjection > 0.0f) {
          NiPoint3 start = TestStartPoint + RightUnitVector * minProjection;
          NiPoint3 end = TestStartPoint + RightUnitVector * maxProjection;
          NiPoint3 direction = end - start;
          float length = direction.Unitize();
          float numSteps = ceilf(length / rCurrentRequest.fRadius);
          float step = length / numSteps;
          float offset = step * 0.5f;
          NiPoint3 testPoint;
          for (int i = 0; i < (int)numSteps; ++i, offset += step) {
            testPoint = start + direction * offset;
            if (CheckPointOnGoalCircle(testPoint, targetLoc, mesh,
                                       validPoint)) {
              GoalLocation = validPoint;
              return true;
            }
          }
        }
      }
    }
  }
  return false;
}
}   // namespace f4m_14078e040
