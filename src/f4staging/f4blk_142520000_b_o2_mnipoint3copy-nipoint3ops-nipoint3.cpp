// src/f4staging/f4blk_142520000_b_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14252bff0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14252bff0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct AngleSinCos {
    float cosVal;
    float sinVal;
    AngleSinCos() {}
    AngleSinCos(float c, float s) : cosVal(c), sinVal(s) {}
    AngleSinCos(const AngleSinCos& o) : cosVal(o.cosVal), sinVal(o.sinVal) {}
    AngleSinCos& operator=(const AngleSinCos& o) { cosVal = o.cosVal; sinVal = o.sinVal; return *this; }
    AngleSinCos Rotate(float cosine, float sine) const {
        return AngleSinCos(cosVal * cosine - sinVal * sine, cosVal * sine + sinVal * cosine);
    }
};

struct Sphere {
    NiPoint3 center;
    float radius;
};

struct AngleSinCosArc {
    AngleSinCos start;
    AngleSinCos end;
    int dir;
    inline bool WithinRange(const AngleSinCos& arAngle) const {
        float c1 = start.cosVal, s1 = start.sinVal;
        float c2 = end.cosVal, s2 = end.sinVal;
        float a1 = c1 * arAngle.sinVal - s1 * arAngle.cosVal;
        float a2 = arAngle.cosVal * s2 - arAngle.sinVal * c2;
        float b1 = c1 * s2 - s1 * c2;
        float d1 = c1 * arAngle.cosVal + s1 * arAngle.sinVal;
        float d2 = c2 * arAngle.cosVal + s2 * arAngle.sinVal;
        if (dir == 0) {
            if (b1 >= 0.0f) return (a1 >= 0.0f && a2 >= 0.0f && d1 > -2.0f);
            return (a1 >= 0.0f || a2 >= 0.0f || d2 > 2.0f);
        } else {
            if (b1 <= 0.0f) return (a1 <= 0.0f && a2 <= 0.0f && d1 > -2.0f);
            return (a1 <= 0.0f || a2 <= 0.0f || d2 > 2.0f);
        }
    }
};

struct BSFastNavmeshTriangle {
    void* navmesh;
    unsigned short tri;
    BSFastNavmeshTriangle() {}
    BSFastNavmeshTriangle(const BSFastNavmeshTriangle& o) : navmesh(o.navmesh), tri(o.tri) {}
    BSFastNavmeshTriangle& operator=(const BSFastNavmeshTriangle& o) { navmesh = o.navmesh; tri = o.tri; return *this; }
};

struct BSFastNavmeshEdge {
    BSFastNavmeshTriangle tri;
    int edge;
};

struct BSFastNavmeshEdgeLocation {
    BSFastNavmeshEdge edge;
    NiPoint3 pos;
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& o) {
        edge.tri.navmesh = o.edge.tri.navmesh;
        edge.tri.tri = o.edge.tri.tri;
        edge.edge = o.edge.edge;
        pos = o.pos;
        return *this;
    }
};

extern float DAT_14659495c;
extern float DAT_14302e784;
static unsigned DAT_146594960 = 0;

static inline NiPoint3 PointOnCircle(const NiPoint3& center, float radius, const AngleSinCos& direction) {
    NiPoint3 pt;
    pt.x = direction.cosVal * radius + center.x;
    pt.y = direction.sinVal * radius + center.y;
    pt.z = center.z;
    return pt;
}

// src: PC_PDB_2019 0x14252bff0
typedef bool (__cdecl *TraceFn)(const BSFastNavmeshEdgeLocation&, const NiPoint3&, BSFastNavmeshEdgeLocation&);
bool CheckArcAgainstNavMesh(TraceFn arRayCheckFunctor, const BSFastNavmeshEdgeLocation& arEntryLocation,
                   const Sphere& arSphere, const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arReturnLocation) {
    float angle = DAT_14659495c;
    if (arArc.dir)
        angle = -angle;
    float cosine = cosf(angle);
    float sine = sinf(angle);
    const float& startCos = arArc.start.cosVal;
    AngleSinCos currentGoalAngle(cosine * startCos - sine * arArc.start.sinVal, sine * startCos + cosine * arArc.start.sinVal);
    NiPoint3 center = arSphere.center;
    float radius = arSphere.radius;
    NiPoint3 currentGoalLoc = PointOnCircle(center, radius, currentGoalAngle);
    BSFastNavmeshEdgeLocation currentStartLocation;
    currentStartLocation = arEntryLocation;
    currentStartLocation.edge.edge = -1;
    BSFastNavmeshEdgeLocation lastGoalLoc;
    unsigned steps = 0;
    float toleranceSquared = DAT_14302e784 * DAT_14302e784;
    while (arArc.WithinRange(currentGoalAngle) && steps < DAT_146594960) {
        currentStartLocation.edge.edge = -1;
        if (!arRayCheckFunctor(currentStartLocation, currentGoalLoc, lastGoalLoc)) {
            arReturnLocation = lastGoalLoc;
            steps = DAT_146594960;
        } else {
            NiPoint3 err = currentGoalLoc - lastGoalLoc.pos;
            if (err.SqrXYLength() > toleranceSquared) {
                center.x += err.x;
                center.y += err.y;
                center.z += err.z;
            }
            currentStartLocation = lastGoalLoc;
            currentGoalLoc.z = center.z;
            float nc = currentGoalAngle.cosVal * cosine - currentGoalAngle.sinVal * sine;
            float ns = currentGoalAngle.cosVal * sine + currentGoalAngle.sinVal * cosine;
            currentGoalAngle.cosVal = nc;
            currentGoalAngle.sinVal = ns;
            currentGoalLoc.x = nc * radius + center.x;
            currentGoalLoc.y = ns * radius + center.y;
            ++steps;
        }
    }
    bool result;
    if (steps == DAT_146594960) {
        result = false;
        arReturnLocation = lastGoalLoc;
    } else {
        NiPoint3 currentEndLocation = PointOnCircle(center, radius, arArc.end);
        currentStartLocation.edge.edge = -1;
        result = arRayCheckFunctor(currentStartLocation, currentEndLocation, lastGoalLoc);
        arReturnLocation = lastGoalLoc;
    }
    return result;
}
}   // namespace f4m_14252bff0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
