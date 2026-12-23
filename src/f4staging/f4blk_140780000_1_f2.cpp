// src/f4staging/f4blk_140780000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140781560
namespace f4m_140781560 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared2D(const NiPoint3 &other) const {
    float dx = x - other.x, dy = y - other.y;
    return dx * dx + dy * dy;
  }
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float height;
  unsigned flags;
  unsigned char traversalFlags;
  bool isWater() const { return (traversalFlags & 2) != 0; }
};
class BSNavmeshInfo;
class BSNavmesh {
public:
  char base[16];
  NiPoint3 *Vertices;
  char vertexArray[16];
  BSNavmeshTriangle *Triangles;
  BSNavmeshInfo *FUN_1424acdf0() const throw();
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &other)
      : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &tri,
                           const NiPoint3 &pt)
      : BSFastNavmeshTriHandle(tri), position(pt) {}
};
struct BSFastNavmeshEdgeHandle;
template <class Data, class Link> class AStarNode {
public:
  float cost, heuristic;
  Data nodeData;
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;

class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  void *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *) throw();
  BSPathingLocation(const BSFastNavmeshTriLocation &) throw();
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
};
class BSPathingAvoidNodeArray {
public:
  float GetCostForPoint(const NiPoint3 &) const throw();
};
class PathingRequestClosePoint {
public:
  char base[16];
  BSPathingLocation start;
  char startData[0x18];
  BSPathingLocation destination;
  char destData[0x10];
  BSPathingAvoidNodeArray *spAvoidNodes;
  char traversalData[0x20];
  float radius;
  char actorData[0x18];
  unsigned char traversalFlags;
  char requestData[0x148 - 0xdd];
  NiPoint3 origin;
  char settings[0x172 - 0x154];
  unsigned char flags;
  char options[5];
  float fMinDistance, fMaxDistance;
  bool waterOnly, landOnly, randomPoint, foundGoal;
  bool ignoresMinimum() const { return (flags & 2) > 0; }
  bool ValidateGoal(const BSPathingLocation &,
                    const BSPathingLocation &) throw();
  void setGoal(const BSPathingLocation &goal) {
    unsigned char data = destination.uiClientData;
    destination = goal;
    destination.uiClientData = data;
  }
};
class BSPathing {
public:
  bool CheckSphere(BSPathingLocation &, float, unsigned char) const throw();
};
extern BSPathing *DAT_1458ceb18;
class BSNavmeshMath {
public:
  static void RandomPointOnTriangle(const NiPoint3 &, const NiPoint3 &,
                                    const NiPoint3 &, NiPoint3 &) throw();
};
class NavMeshSearchClosePoint {
public:
  virtual bool IsGoalNode(const Node *);
  char searchState[0x160];
  PathingRequestClosePoint *spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  float fMinDistance;
};
// src: PC_PDB_2019 0x140781560
bool NavMeshSearchClosePoint::IsGoalNode(const Node *apNode) {
  bool success = false;
  PathingRequestClosePoint &request = *spCurrentRequest;
  if (request.randomPoint) {
    const BSNavmeshTriangle &tri =
        apNode->nodeData.mesh->Triangles[apNode->nodeData.triangle];
    if ((!request.waterOnly && !request.landOnly) ||
        request.waterOnly == tri.isWater()) {
      float dz = apNode->nodeData.position.z - request.start.Location.z;
      if ((dz >= 0.0f && dz <= 180.0f) || (dz < 0.0f && -dz <= 64.0f)) {
        float maxDist = request.fMaxDistance;
        float minDist = request.fMinDistance < maxDist * .5f
                            ? request.fMinDistance
                            : maxDist * .5f;
        maxDist *= maxDist;
        minDist *= minDist;
        const NiPoint3 &a = apNode->nodeData.mesh->Vertices[tri.Vertices[0]];
        const NiPoint3 &b = apNode->nodeData.mesh->Vertices[tri.Vertices[1]];
        const NiPoint3 &c = apNode->nodeData.mesh->Vertices[tri.Vertices[2]];
        unsigned tries = 0;
        if (request.ignoresMinimum())
          tries = 20;
        else {
          if (request.origin.distanceSquared2D(apNode->nodeData.position) >=
              minDist)
            tries += 10;
          if (request.origin.distanceSquared2D(a) >= minDist)
            tries += 10;
          if (request.origin.distanceSquared2D(b) >= minDist)
            tries += 10;
          if (request.origin.distanceSquared2D(c) >= minDist)
            tries += 10;
        }
        for (unsigned i = 0; i < tries; ++i) {
          NiPoint3 goalPt;
          BSNavmeshMath::RandomPointOnTriangle(a, b, c, goalPt);
          if (!(request.start.Location.distanceSquared2D(goalPt) <= maxDist))
            continue;
          bool valid = true;
          if (!request.ignoresMinimum())
            valid = request.origin.distanceSquared2D(goalPt) >= minDist;
          if (valid) {
            BSPathingLocation TempLoc(goalPt,
                                      apNode->nodeData.mesh->FUN_1424acdf0());
            if (DAT_1458ceb18->CheckSphere(TempLoc, spCurrentRequest->radius,
                                           spCurrentRequest->traversalFlags) &&
                spCurrentRequest->ValidateGoal(spCurrentRequest->start,
                                               TempLoc) &&
                (!spCurrentRequest->spAvoidNodes ||
                 spCurrentRequest->spAvoidNodes->GetCostForPoint(goalPt) <=
                     0.0f)) {
              BSFastNavmeshTriLocation goalTriLoc(apNode->nodeData, goalPt);
              BSPathingLocation goal(goalTriLoc);
              spCurrentRequest->setGoal(goal);
              spCurrentRequest->foundGoal = true;
              success = true;
              break;
            }
          }
        }
      }
    }
  } else {
    if (request.waterOnly) {
      if (!apNode->nodeData.mesh->Triangles[apNode->nodeData.triangle]
               .isWater())
        return false;
    } else if (request.landOnly &&
               apNode->nodeData.mesh->Triangles[apNode->nodeData.triangle]
                   .isWater())
      return false;
    bool validGoal = false;
    if (sqrtf(request.start.Location.distanceSquared2D(
            apNode->nodeData.position)) >= fMinDistance) {
      BSPathingLocation TempLoc(apNode->nodeData.position,
                                apNode->nodeData.mesh->FUN_1424acdf0());
      if (DAT_1458ceb18->CheckSphere(TempLoc, spCurrentRequest->radius,
                                     spCurrentRequest->traversalFlags)) {
        float cost = 0.0f;
        if (spCurrentRequest->spAvoidNodes)
          cost = spCurrentRequest->spAvoidNodes->GetCostForPoint(
              apNode->nodeData.position);
        validGoal = cost <= 0.0f;
      }
    }
    success = validGoal;
  }
  return success;
}
}   // namespace f4m_140781560
