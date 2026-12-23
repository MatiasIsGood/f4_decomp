// src/f4staging/f4blk_142490000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14249d0b0
namespace f4m_14249d0b0 {
struct PathPoint {
    float x, y, z;

    float distanceTo(const PathPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct PathNode {
    PathPoint position;
    unsigned char nodeData[60];
};

struct PathNodes : BSTArrayHeapAllocator, BSTArrayBase {
    const PathNode& operator[](unsigned index) const {
        return static_cast<const PathNode*>(data)[index];
    }
};

struct NavigationPath {
    unsigned char pathState[0x90];
    PathNodes nodes;
};

float FUN_14249d0b0(const NavigationPath* path) {
    float length = 0.0f;
    for (unsigned i = 1; i < path->nodes.size; ++i) {
        length += path->nodes[i].position.distanceTo(path->nodes[i - 1].position);
    }
    return length;
}
}   // namespace f4m_14249d0b0

// @f4 0x14249d690
namespace f4m_14249d690 {
struct PathPoint {
    float x, y, z;

    float distanceTo(const PathPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct PathNode {
    PathPoint position;
    unsigned char nodeData[60];
};

struct PathNodes : BSTArrayHeapAllocator, BSTArrayBase {
    const PathNode& operator[](unsigned index) const {
        return static_cast<const PathNode*>(data)[index];
    }
};

struct NavigationPath {
    unsigned char pathState[0x90];
    PathNodes nodes;
};

extern float FUN_14249d0b0(const NavigationPath* path);

float FUN_14249d690(const NavigationPath* path, unsigned endIndex) {
    if (!path->nodes.size)
        return 0.0f;
    if (endIndex >= path->nodes.size - 1)
        return FUN_14249d0b0(path);
    float length = 0.0f;
    for (unsigned i = 0; i < endIndex; ++i) {
        length += path->nodes[i].position.distanceTo(path->nodes[i + 1].position);
    }
    return length;
}
}   // namespace f4m_14249d690

// @f4 0x14249d8e0
namespace f4m_14249d8e0 {
struct CurveVector
{
    float x, y, z;

    CurveVector(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    CurveVector operator-(const CurveVector &other) const
    {
        return CurveVector(x - other.x, y - other.y, z - other.z);
    }
    float lengthSquared() const
    {
        return x * x + y * y + z * z;
    }
};

struct CurveKnot
{
    CurveVector position;
    unsigned char knotData[44];
    CurveVector tangent;
    float parameter;
};
struct KnotStorage
{
    CurveKnot *knots;
    unsigned capacity;
};
struct CurvePath
{
    unsigned char pathData[0x90];
    KnotStorage storage;
    unsigned count;
};

// src: reasoned from the waypoint range and accumulated segment lengths
float MeasurePathLength(const CurvePath &path, unsigned first, unsigned last)
{
    float distance = 0.0f;
    if (path.count) {
        unsigned end = last < path.count - 1 ? last : path.count - 1;
        for (unsigned i = first; i < end; ++i) {
            CurveVector delta = path.storage.knots[i].position - path.storage.knots[i + 1].position;
            distance += sqrtf(delta.lengthSquared());
        }
    }
    return distance;
}
}   // namespace f4m_14249d8e0

// @f4 0x14249dde0
namespace f4m_14249dde0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 { public: void Set(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; } };
extern NiPoint3 DAT_145c08da0;
extern float DAT_142c48d68;
class BSPathingSpline {
    NiPoint3 start,end,tangentA,tangentB,offset; float scale;
public:
    BSPathingSpline():start(DAT_145c08da0),end(DAT_145c08da0),tangentA(DAT_145c08da0),tangentB(DAT_145c08da0),offset(DAT_145c08da0),scale(DAT_142c48d68) {}
    void SetKeys(const NiPoint3&,const NiPoint3&,const NiPoint3&,const NiPoint3&,bool);
    void Interpolate(float,NiPoint3&);
};
struct BSPathingNode { NiPoint3 position; char pathData[44]; NiPoint3 tangent; unsigned flags; };
class BSPathingSolution {
    char virtualNodes[144]; BSTArrayHeapAllocator currentNodes; BSTArrayBase nodeCount;
    const BSPathingNode& node(unsigned i) const { return static_cast<const BSPathingNode*>(currentNodes.data)[i]; }
public: bool ComputeLocationFromParameter(float,NiPoint3A&) const;
};
// src: PC_PDB_2019 0x14249dde0
bool BSPathingSolution::ComputeLocationFromParameter(float parameter,NiPoint3A& out) const {
    unsigned last = nodeCount.size - 1;
    int index = static_cast<int>(parameter);
    float fraction = parameter - index;
    bool valid = index >= 0;
    if (valid) {
        if (index < static_cast<int>(last)) {
            BSPathingSpline spline;
            const BSPathingNode& a = node(index);
            const BSPathingNode& b = node(index+1);
            spline.SetKeys(a.position,a.tangent,b.position,b.tangent,false);
            spline.Interpolate(fraction,out);
        } else {
            out.Set(node(last).position);
            valid = index == static_cast<int>(last) && fraction == 0.0f;
        }
    } else out.Set(node(last).position);
    return valid;
}
}   // namespace f4m_14249dde0
