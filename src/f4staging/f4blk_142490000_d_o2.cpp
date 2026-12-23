// src/f4staging/f4blk_142490000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x14249d2e0
namespace f4m_14249d2e0 {
// BSTSmallArray<BSVirtualPathingNode,2>: only the element count (at +0x78 inside the array) is used here
struct VirtualNodeArray_14249d2e0
{
    uint32_t size() const { return uiSize; }

    char pad00[0x78];
    uint32_t uiSize;        // 0x78
    char pad7c[4];
};

class BSPathingSolution
{
public:
    float ComputeTotalPathLength() const;
    float ComputeVirtualPathLength(unsigned int auiStart, unsigned int auiEnd) const;
    float ComputeVirtualDistanceBetweenParameters(float afStart, float afEnd) const;
    float ComputeDetailedPathLength() const;

    void* pad00;                                        // BSIntrusiveRefCounted
    VirtualNodeArray_14249d2e0 VirtualPathingNodes;     // 0x08
    int iFirstLoadedVirtualNodeIndex;                   // 0x88
    int iLastLoadedVirtualNodeIndex;                    // 0x8c
};

// src: PC_PDB_2019 0x14249d2e0
float BSPathingSolution::ComputeTotalPathLength() const
{
    uint32_t uiCount = VirtualPathingNodes.size();
    if (uiCount != 0)
    {
        int iFirst = iFirstLoadedVirtualNodeIndex;
        if (iFirst >= 0 && iFirst < (int)uiCount)
        {
            int iLast = iLastLoadedVirtualNodeIndex;
            if (iLast >= 0 && iLast < (int)uiCount)
            {
                float fStart = ComputeVirtualDistanceBetweenParameters(0.0f, (float)iFirst);
                float fDetailed = ComputeDetailedPathLength();
                return ComputeVirtualDistanceBetweenParameters((float)iLastLoadedVirtualNodeIndex, (float)(VirtualPathingNodes.size() - 1))
                    + (fDetailed + fStart);
            }
        }
        return ComputeVirtualPathLength(0, uiCount - 1);
    }
    return 0.0f;
}
}   // namespace f4m_14249d2e0

// @f4 0x14249d410
namespace f4m_14249d410 {
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct HermiteSegment {
  PathPoint cubic, quadratic, linear, origin, displacement;
  float inversePlanarLengthSquared;
  void FUN_1400d23e0();
  void FUN_1400dce30(const PathPoint &, const PathPoint &, const PathPoint &,
                     const PathPoint &, bool);
  float FUN_1424d6570(float start, float end, unsigned steps) const;
};
struct PathKnot {
  PathPoint position;
  unsigned char knotData[44];
  PathPoint tangent;
  float parameter;
};
struct Path {
  unsigned char pathData[0x90];
  BSTArrayHeapAllocator storage;
  BSTArrayBase knots;
  PathKnot *points() const { return static_cast<PathKnot *>(storage.data); }
  const PathKnot *at(unsigned index) const { return &points()[index]; }
  void setup(HermiteSegment &curve, unsigned index) const {
    const PathKnot &a = *at(index);
    const PathKnot &b = *at(index + 1);
    curve.FUN_1400dce30(a.position, a.tangent, b.position, b.tangent, false);
  }
  float FUN_14249d410(float start, float end) const;
};

float Path::FUN_14249d410(float start, float end) const {
  float result;
  if (knots.size && end - start > 0.0001f) {
    unsigned first = static_cast<unsigned>(start);
    unsigned last = static_cast<unsigned>(end - 0.0001f);
    HermiteSegment curve;
    if (first == last) {
      curve.FUN_1400d23e0();
      setup(curve, first);
      result = curve.FUN_1424d6570(start - first, end - first, 2);
    } else {
      curve.FUN_1400d23e0();
      setup(curve, first);
      result = curve.FUN_1424d6570(start - first, 1.0f, 2);
      setup(curve, last);
      result += curve.FUN_1424d6570(0.0f, end - last, 2);
      for (unsigned i = first + 1; i < last; ++i) {
        setup(curve, i);
        result += curve.FUN_1424d6570(0.0f, 1.0f, 2);
      }
    }
  } else {
    result = 0.0f;
  }
  return result;
}
}   // namespace f4m_14249d410

// @f4 0x14249dbf0
namespace f4m_14249dbf0 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0; // Zero vector.

class BSPathingSpline {
public:
    BSPathingSpline()
        : c3(DAT_145c08da0), c2(DAT_145c08da0), c1(DAT_145c08da0), c0(DAT_145c08da0),
          SplineDelta(DAT_145c08da0), fOneOverDeltaSqrXYLength(FLT_MAX)
    {
    }

    void SetKeys(const NiPoint3& start, const NiPoint3& startTangent, const NiPoint3& end,
                 const NiPoint3& endTangent, bool normalize);
    float ApproxLength(float start, float end, unsigned int steps);

private:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

class BSPathingLocation {
public:
    NiPoint3 Location;

private:
    unsigned char navigationData[0x24];
};

class MovementMessage;

class BSPathingNode {
public:
    BSPathingLocation PathingLocation;
    MovementMessage* Action;
    NiPoint3 Tangent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

struct BSIntrusiveRefCounted {
    volatile uint32_t uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    float ComputeDistanceToParameter(float afParameter) const;
    float ComputeDetailedPathLength() const;

private:
    // Storage for BSTSmallArray<BSVirtualPathingNode, 2>.
    uint64_t VirtualPathingNodes[16];
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249dbf0
float BSPathingSolution::ComputeDistanceToParameter(float afParameter) const
{
    if (!CurrentPathingNodes.size) {
        return 0.0f;
    }
    if (afParameter >= static_cast<float>(CurrentPathingNodes.size - 1)) {
        return ComputeDetailedPathLength();
    }

    BSPathingSpline spline;
    float distance = 0.0f;
    const int segment = static_cast<int>(afParameter);
    for (int i = 0; i < segment; ++i) {
        const BSPathingNode& start = CurrentPathingNodes[i];
        const BSPathingNode& end = CurrentPathingNodes[i + 1];
        spline.SetKeys(start.PathingLocation.Location, start.Tangent,
                       end.PathingLocation.Location, end.Tangent, false);
        distance += spline.ApproxLength(0.0f, 1.0f, 2);
    }

    const BSPathingNode& start = CurrentPathingNodes[segment];
    const BSPathingNode& end = CurrentPathingNodes[segment + 1];
    spline.SetKeys(start.PathingLocation.Location, start.Tangent,
                   end.PathingLocation.Location, end.Tangent, false);
    return spline.ApproxLength(0.0f, afParameter - static_cast<float>(segment), 2) + distance;
}
}   // namespace f4m_14249dbf0

// @f4 0x14249df60
namespace f4m_14249df60 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned int ma0;
};

struct StackObj80
{
    void* m0;
};

bool FUN_14249dde0(Object*, float, void*);
bool FUN_1424a1270(Object*, void*, float, float, unsigned char, void*, void*, float);

bool FUN_14249df60(Object* apArg1, float apArg2, float apArg3, unsigned char apArg4, void* apArg5, void* apArg6, float apArg7)
{
    unsigned char tmp[12];
    StackObj80 tmp2;
    bool result = apArg1->ma0 > 0;
    if (result)
    {
        FUN_14249dde0(apArg1, apArg2, tmp);
        tmp2.m0 = tmp;
        result = FUN_1424a1270(apArg1, &tmp2, apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    }
    return result;
}
}   // namespace f4m_14249df60
