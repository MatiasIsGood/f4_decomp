// src/f4staging/f4blk_142480000_f_f5_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14248f990
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14248f990 {
#define NIPOINT3_SPECIAL_MEMBERS

class BSNavmesh;
class BSPathing;

struct Sphere
{
    NiPoint3 center;
    float radius;
};
enum ANGLE_DIRECTION : int
{
    CCW = 0,
    CW = 1
};

extern float DAT_143036304;
extern float DAT_146593d64;

struct AngleSinCos
{
    float fCos, fSin;
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos& o) : fCos(o.fCos), fSin(o.fSin) {}
    AngleSinCos& operator=(const AngleSinCos& o)
    {
        fCos = o.fCos;
        fSin = o.fSin;
        return *this;
    }
    __forceinline bool Equals(const AngleSinCos& o) const
    {
        return !(fabsf(fCos - o.fCos) > DAT_143036304) && !(fabsf(fSin - o.fSin) > DAT_143036304);
    }
    __forceinline explicit AngleSinCos(float angle) : fCos(cosf(angle)), fSin(sinf(angle)) {}
    __forceinline void operator+=(AngleSinCos delta)
    {
        const float oldCos = fCos, oldSin = fSin;
        fCos = oldCos * delta.fCos - oldSin * delta.fSin;
        fSin = oldSin * delta.fCos + oldCos * delta.fSin;
    }
    __forceinline void operator-=(AngleSinCos delta)
    {
        const float oldCos = fCos, oldSin = fSin;
        fCos = oldCos * delta.fCos + oldSin * delta.fSin;
        fSin = oldSin * delta.fCos - oldCos * delta.fSin;
    }
    __forceinline void Rotate(ANGLE_DIRECTION dir)
    {
        if (dir == CCW)
            *this += AngleSinCos(DAT_146593d64);
        else
            *this -= AngleSinCos(DAT_146593d64);
    }
};
struct AngleSinCosArc
{
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
    AngleSinCosArc(const AngleSinCosArc& o) : Start(o.Start), End(o.End), Dir(o.Dir) {}
};
namespace BSNavMeshInternal
{
struct FSIEResult
{
    int found;
    int edge;
    AngleSinCos angle;
};
}
using BSNavMeshInternal::FSIEResult;
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* navmesh;
    unsigned short tri;
    char padding[6];
    int edge;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : navmesh(o.navmesh), tri(o.tri), edge(o.edge)
    {
    }
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o)
    {
        navmesh = o.navmesh;
        tri = o.tri;
        edge = o.edge;
        return *this;
    }
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 point;
};
struct BSFastNavmeshTriLocation
{
    BSNavmesh* navmesh;
    unsigned short tri;
    char padding[6];
    NiPoint3 point;
};

class BSNavmesh
{
  public:
    void FindSphereIntersectingEdge(FSIEResult&, unsigned short, const AngleSinCos&, ANGLE_DIRECTION,
                                    Sphere&);
    bool ComputeTriangleZForLocation(unsigned short, const NiPoint3&, float&) const;
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle&, BSFastNavmeshEdgeHandle&);
    void FindNextSphereIntersectingEdge(FSIEResult&, unsigned short, int, const AngleSinCos&, ANGLE_DIRECTION,
                                        Sphere&);
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext
{
    unsigned previous;
    explicit MemoryContext(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

static __forceinline int Quadrant(float cross, float dot)
{
    int q = 0;
    if (cross < 0.0f)
        q = 3;
    if (dot < 0.0f)
        q ^= 1;
    return q;
}

// true while angle c has not yet passed the arc end
static __forceinline bool InArc(const AngleSinCosArc& arc, const AngleSinCos& c)
{
    const AngleSinCos& a = arc.Dir == 0 ? arc.Start : arc.End;
    const AngleSinCos& b = arc.Dir == 0 ? arc.End : arc.Start;
    float dotAB = a.fCos * b.fCos + a.fSin * b.fSin;
    float crossAB = a.fCos * b.fSin - b.fCos * a.fSin;
    float dotAC = a.fCos * c.fCos + a.fSin * c.fSin;
    float crossAC = a.fCos * c.fSin - a.fSin * c.fCos;
    int qc = Quadrant(crossAC, dotAC);
    int qb = Quadrant(crossAB, dotAB);
    if (qc < qb)
        return true;
    if (qc != qb)
        return false;
    if (qc == 0 || qc == 3)
    {
        if (crossAC <= crossAB)
            return true;
    }
    if (qc == 1 || qc == 2)
    {
        if (!(crossAC < crossAB))
            return true;
    }
    return false;
}

class BSPathing
{
  public:
    struct CheckLineOfSightFilter;
    bool CheckArc(BSNavmesh*, unsigned short, int, Sphere&, const AngleSinCosArc&, BSFastNavmeshEdgeLocation*,
                  BSFastNavmeshTriLocation*, CheckLineOfSightFilter*);
};

// src: PC_PDB_2019 0x14248f990
bool BSPathing::CheckArc(BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdgeIndex, Sphere& aSphere,
                         const AngleSinCosArc& aArc, BSFastNavmeshEdgeLocation* apReturnIntersection,
                         BSFastNavmeshTriLocation* apReturnLocation, CheckLineOfSightFilter*)
{
    MemoryContext context(0x47);
    if (!apMesh || ausTriangle == 0xFFFF)
        return false;
    float radius;
    AngleSinCosArc arc = aArc;
    while (arc.Start.Equals(arc.End))
        arc.End.Rotate(arc.Dir);
    FSIEResult result;
    apMesh->FindSphereIntersectingEdge(result, ausTriangle, arc.Start, arc.Dir, aSphere);
    if (!result.found)
    {
        if (apReturnLocation)
        {
            const AngleSinCos& end = arc.End;
            apReturnLocation->navmesh = apMesh;
            apReturnLocation->tri = ausTriangle;
            radius = aSphere.radius;
            float sinEnd = arc.End.fSin;
            NiPoint3 arcEnd;
            float fzheight;
            arcEnd.x = end.fCos * radius;
            arcEnd.y = sinEnd * radius;
            arcEnd.x += aSphere.center.x;
            fzheight = arcEnd.z = aSphere.center.z;
            arcEnd.y += aSphere.center.y;
            apMesh->ComputeTriangleZForLocation(ausTriangle, arcEnd, fzheight);
            apReturnLocation->point.x = arcEnd.x;
            apReturnLocation->point.y = arcEnd.y;
            apReturnLocation->point.z = fzheight;
        }
        return true;
    }
    AngleSinCos firstAngle = result.angle;
    int firstEdge = result.edge;
    bool skip = false;
    if (firstAngle.Equals(arc.Start) && aiEdgeIndex == firstEdge)
        skip = true;
    while (firstAngle.Equals(arc.End))
        arc.End.Rotate(arc.Dir);
    BSFastNavmeshEdgeHandle currentEdge;
    currentEdge.navmesh = apMesh;
    currentEdge.tri = ausTriangle;
    currentEdge.edge = firstEdge;
    AngleSinCos currentAngle = firstAngle;
    bool moved = false;
    for (;;)
    {
        if (!skip && !InArc(arc, currentAngle))
            break;
        skip = false;
        BSFastNavmeshEdgeHandle otherEdge;
        if (!BSNavmesh::GetMatchingEdge(currentEdge, otherEdge))
        {
            if (apReturnIntersection)
            {
                const AngleSinCos& end = currentAngle;
                float sinEnd = end.fSin;
                apReturnIntersection->navmesh = currentEdge.navmesh;
                apReturnIntersection->tri = currentEdge.tri;
                apReturnIntersection->edge = currentEdge.edge;
                radius = aSphere.radius;
                NiPoint3 arcEnd;
                float fzheight;
                arcEnd.x = end.fCos * radius;
                arcEnd.y = sinEnd * radius;
                arcEnd.x += aSphere.center.x;
                fzheight = arcEnd.z = aSphere.center.z;
                arcEnd.y += aSphere.center.y;
                currentEdge.navmesh->ComputeTriangleZForLocation(currentEdge.tri, arcEnd, fzheight);
                apReturnIntersection->point.x = arcEnd.x;
                apReturnIntersection->point.y = arcEnd.y;
                apReturnIntersection->point.z = fzheight;
            }
            return false;
        }
        if (otherEdge.navmesh != currentEdge.navmesh)
        {
            FSIEResult otherNavmeshResult;
            otherEdge.navmesh->FindSphereIntersectingEdge(otherNavmeshResult, otherEdge.tri, currentAngle,
                                                          arc.Dir, aSphere);
            currentAngle = otherNavmeshResult.angle;
        }
        {
            FSIEResult nextResult;
            currentEdge = otherEdge;
            otherEdge.navmesh->FindNextSphereIntersectingEdge(nextResult, otherEdge.tri, otherEdge.edge,
                                                              currentAngle, arc.Dir, aSphere);
            currentEdge.edge = nextResult.edge;
            currentAngle = nextResult.angle;
        }
        if (!currentAngle.Equals(firstAngle))
            moved = true;
        else if (moved)
            break;
        while (currentAngle.Equals(arc.End))
            arc.End.Rotate(arc.Dir);
    }
    if (apReturnLocation)
    {
        const AngleSinCos& end = arc.End;
        apReturnLocation->navmesh = currentEdge.navmesh;
        apReturnLocation->tri = currentEdge.tri;
        radius = aSphere.radius;
        float sinEnd = arc.End.fSin;
        NiPoint3 arcEnd;
        float fzheight;
        arcEnd.x = end.fCos * radius;
        arcEnd.y = sinEnd * radius;
        arcEnd.x += aSphere.center.x;
        fzheight = arcEnd.z = aSphere.center.z;
        arcEnd.y += aSphere.center.y;
        currentEdge.navmesh->ComputeTriangleZForLocation(currentEdge.tri, arcEnd, fzheight);
        apReturnLocation->point.x = arcEnd.x;
        apReturnLocation->point.y = arcEnd.y;
        apReturnLocation->point.z = fzheight;
    }
    return true;
}
}   // namespace f4m_14248f990
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
