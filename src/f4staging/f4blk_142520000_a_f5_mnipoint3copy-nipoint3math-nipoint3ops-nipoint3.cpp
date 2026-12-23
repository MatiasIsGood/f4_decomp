// src/f4staging/f4blk_142520000_a_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14252a7b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14252a7b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
extern float DAT_1438a3330;

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh *pNavmesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &other) {
        pNavmesh = other.pNavmesh;
        usTriangle = other.usTriangle;
        iEdge = other.iEdge;
    }
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation &other)
        : BSFastNavmeshEdgeHandle(other), Location(other.Location) {}
};

struct BSPathingLockData : BSIntrusiveRefCounted {
    virtual ~BSPathingLockData();
};
struct BSPathSmootherRayCastParams {
    float fPreferredCostMultiplier;
    BSPathingLockData *filter;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
};
struct EdgeFilterFunctor {
    BSPathingLockData *filter;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
    EdgeFilterFunctor(BSPathingLockData *lockData, unsigned char flags, bool ignoreLocks) : filter(lockData) {
        if (filter)
            _InterlockedIncrement(reinterpret_cast<long *>(&filter->uiRefCount));
        ucTraversalFlags = flags;
        IgnoreLocks = ignoreLocks;
    }
    ~EdgeFilterFunctor() {
        BSPathingLockData *p = filter;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long *>(&p->uiRefCount)) == 0)
                delete p;
        }
    }
};
struct FindMatchingEdgeFunctorUseHandles {};
struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation &rStartLocation;
    const NiPoint3 &rGoalLocation;
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation &s, const NiPoint3 &e)
        : rStartLocation(s), rGoalLocation(e) {}
    template <class Match, class Filter> bool Cast(Match &, Filter &, BSFastNavmeshEdgeLocation &);
};
class IPathSmootherRayCast {
  public:
    virtual ~IPathSmootherRayCast();
    virtual bool Cast(const BSFastNavmeshEdgeLocation &arStartLocation, const NiPoint3 &arEndLocation,
                      BSFastNavmeshEdgeLocation &arReturnLocation, float &arfRetCost) = 0;
};

class PathSmootherActorWidthCast {
  public:
    BSPathSmootherRayCastParams SmoothingParams;
    IPathSmootherRayCast &rCostComputingRaycast;
    float fRadius;
    __forceinline bool CastOffset(const BSFastNavmeshEdgeLocation &start, const NiPoint3 &end,
                                  BSFastNavmeshEdgeLocation &out) const {
        BSNavmeshRaycast ray(start, end);
        FindMatchingEdgeFunctorUseHandles match;
        const BSPathSmootherRayCastParams &params = SmoothingParams;
        return ray.Cast(match, EdgeFilterFunctor(params.filter, params.ucTraversalFlags, params.IgnoreLocks),
                        out);
    }
    bool TripleCheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &arStartLocation,
                                          const NiPoint3 &arEndLocation,
                                          BSFastNavmeshEdgeLocation &arReturnLocation, bool abStartNode,
                                          bool abGoalNode, bool abIgnoreLeft, bool abIgnoreRight,
                                          bool abAllowExtraRaycasts, float &arfRetCost) const;
};

// src: PC_PDB_2019 0x14252a7b0
bool PathSmootherActorWidthCast::TripleCheckSegmentAgainstNavMesh(
    const BSFastNavmeshEdgeLocation &arStartLocation, const NiPoint3 &arEndLocation,
    BSFastNavmeshEdgeLocation &arReturnLocation, bool abStartNode, bool abGoalNode, bool abIgnoreLeft,
    bool abIgnoreRight, bool abAllowExtraRaycasts, float &arfRetCost) const {
    BSFastNavmeshEdgeLocation startLoc(arStartLocation);
    startLoc.iEdge = -1;
    bool ok = false;
    if (rCostComputingRaycast.Cast(startLoc, arEndLocation, arReturnLocation, arfRetCost)) {
        NiPoint3 dir = arEndLocation - startLoc.Location;
        const float length = dir.Length();
        float normalizedLength = dir.Length();
        if (normalizedLength > 1e-6f) {
            dir = dir / normalizedLength;
        } else {
            dir = NiPoint3(0.0f, 0.0f, 0.0f);
            normalizedLength = 0.0f;
        }
        float radius = fRadius;
        float step = radius * 0.95f;
        float reach = radius > normalizedLength ? length * 0.95f : step;
        NiPoint3 fwd = dir;
        fwd *= reach;
        NiPoint3 perp = NiPoint3::UNIT_Z.UnitCross(dir);

        unsigned count = 1;
        ok = true;
        float offset = 0.0f;
        if (abAllowExtraRaycasts) {
            float n = ceilf(step / DAT_1438a3330);
            step /= n;
            count = (unsigned)n;
        }

        BSFastNavmeshEdgeLocation leftLoc, dummyLeftEnd, rightLoc, dummyRightEnd;
        for (unsigned i = 0; i < count && ok; ++i) {
            offset += step;
            NiPoint3 leftStart = perp * offset;
            NiPoint3 rightStart = -perp;
            rightStart *= offset;
            if (abStartNode) {
                leftStart += fwd * 0.5f;
                rightStart += fwd * 0.5f;
            }
            NiPoint3 leftEnd = perp * offset;
            NiPoint3 rightEnd = -perp;
            rightEnd *= offset;
            if (abGoalNode) {
                NiPoint3 e = fwd * 0.5f;
                leftEnd -= e;
                rightEnd -= e;
            }
            ok = (abIgnoreLeft || (CastOffset(startLoc, leftStart + startLoc.Location, leftLoc) &&
                                   CastOffset(leftLoc, leftEnd + arEndLocation, dummyLeftEnd))) &&
                 (abIgnoreRight || (CastOffset(startLoc, rightStart + startLoc.Location, rightLoc) &&
                                    CastOffset(rightLoc, rightEnd + arEndLocation, dummyRightEnd)));
        }
    }
    return ok;
}
}   // namespace f4m_14252a7b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
