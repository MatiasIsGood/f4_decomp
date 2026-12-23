// src/f4staging/f4blk_1424a0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1424a0550
namespace f4m_1424a0550 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
};
extern const NiPoint3 DAT_145c08da0;

class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;

  BSPathingLocation() {}
  BSPathingLocation(const BSPathingLocation &);
  ~BSPathingLocation();
};

extern BSPathingLocation *FUN_142489110(BSPathingLocation *, const NiPoint3 &,
                                        const BSPathingLocation &);

class BSPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
  float pad;
};

class BSPathingSpline {
public:
  NiPoint3 cubic, quadratic, linear, origin, displacement;
  float inversePlanarLengthSquared;
  BSPathingSpline()
      : cubic(DAT_145c08da0), quadratic(DAT_145c08da0), linear(DAT_145c08da0),
        origin(DAT_145c08da0), displacement(DAT_145c08da0),
        inversePlanarLengthSquared(FLT_MAX) {}
  void SetKeys(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
               const NiPoint3 &, bool);
  void FindTangentOnSpline(float, NiPoint3 &) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void Remove(unsigned aiIndex, unsigned aiHowMany);
  template <class P0, class P1> unsigned Add(P0, P1);
};

class BSPathingSolution {
public:
  char header[8];
  char VirtualPathingNodes[0x88];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void TrimPath(float afParameter);
};

// src: PC_PDB_2019 0x1424a0550
void BSPathingSolution::TrimPath(float afParameter) {
  float whole = static_cast<float>(static_cast<int>(afParameter));
  float lower = whole - 1.0f;
  unsigned index = static_cast<int>(afParameter - whole < 0.0f ? lower : whole);
  if (index + 1 >= CurrentPathingNodes.size)
    return;
  BSPathingNode *nodes = static_cast<BSPathingNode *>(CurrentPathingNodes.data);
  BSPathingNode &a = nodes[index];
  BSPathingNode &b = nodes[index + 1];
  BSPathingSpline spline;
  spline.SetKeys(a.Location.Location, a.Tangent, b.Location.Location, b.Tangent, false);
  float t = afParameter - static_cast<float>(index);
  NiPoint3 p = ((spline.cubic * t + spline.quadratic) * t + spline.linear) * t;
  if (spline.inversePlanarLengthSquared != FLT_MAX)
    p.z = (p.x * spline.displacement.x + p.y * spline.displacement.y) * spline.displacement.z * spline.inversePlanarLengthSquared;
  p.x += spline.origin.x;
  p.y += spline.origin.y;
  p.z += spline.origin.z;
  NiPoint3 location = p;
  NiPoint3 tangent;
  spline.FindTangentOnSpline(t, tangent);
  CurrentPathingNodes.Remove(index + 1, CurrentPathingNodes.size - index - 1);
  BSPathingNode *after = static_cast<BSPathingNode *>(CurrentPathingNodes.data);
  BSPathingLocation node;
  BSPathingLocation *made = FUN_142489110(&node, location, after[index].Location);
  CurrentPathingNodes.Add(*made, tangent);
}
}   // namespace f4m_1424a0550
