// src/f4staging/f4blk_142520000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14252a4f0
namespace f4m_14252a4f0 {
struct NiPoint2 {
    float x;
    float y;
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
};

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator+(const NiPoint2& arOff) const { return NiPoint3(x + arOff.x, y + arOff.y, z); }
};

struct BSFastNavmeshEdgeHandle {
    void* pNavmesh;
    unsigned short usTriangle;
    unsigned short usPad0A;
    unsigned int uiPad0C;
    int iEdge;
    unsigned int uiPad14;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(void* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc) {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        iEdge = aiEdge;
        Location.x = arLoc.x;
        Location.y = arLoc.y;
        Location.z = arLoc.z;
    }
};

struct AngleSinCos {
    float fSin;
    float fCos;
};

static inline NiPoint2 operator*(float afScale, const AngleSinCos& arAngle) {
    return NiPoint2(afScale * arAngle.fSin, afScale * arAngle.fCos);
}

enum ANGLE_DIRECTION {
    ANGLE_DIRECTION_CW = 0,
    ANGLE_DIRECTION_CCW = 1
};

struct AngleSinCosArc {
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

struct Sphere {
    NiPoint3 Center;
    float fRadius;

    Sphere() {}
    Sphere(const NiPoint3& arCenter, float afRadius) : Center(arCenter.x, arCenter.y, arCenter.z), fRadius(afRadius) {}
};

struct BSPathingFilter {
    virtual ~BSPathingFilter();
    volatile long uiRefCount;
};

struct BSTSmartPointerFilter {
    BSPathingFilter* pObject;

    BSTSmartPointerFilter(const BSTSmartPointerFilter& arOther) : pObject(arOther.pObject) {
        if (pObject) {
            _InterlockedIncrement(&pObject->uiRefCount);
        }
    }

    ~BSTSmartPointerFilter() {
        BSPathingFilter* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

struct BSPathSmootherRayCastParams {
    void* pUnk00;
    BSTSmartPointerFilter spFilter;
    bool bUnk10;
    bool bUnk11;
    unsigned short usPad12;
    unsigned int uiPad14;
};

class IPathSmootherRayCast;

struct FindMatchingEdgeFunctorUseHandles {};

struct EdgeFilterFunctor {
    BSTSmartPointerFilter spFilter;
    bool bUnk08;
    bool bUnk09;

    EdgeFilterFunctor(const BSTSmartPointerFilter& arFilter, bool abUnk08, bool abUnk09)
        : spFilter(arFilter), bUnk08(abUnk08), bUnk09(abUnk09) {}
};

class BSNavmeshRaycast {
public:
    const BSFastNavmeshEdgeLocation* pStart;
    const NiPoint3* pEnd;

    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd)
        : pStart(&arStart), pEnd(&arEnd) {}

    template <typename TMatch, typename TFilter>
    bool Cast(TMatch& arMatch, TFilter& arFilter, BSFastNavmeshEdgeLocation& arResult);
};

extern const float DAT_142c48d60;

class PathSmootherActorWidthCast {
public:
    struct ArcCastFunctor {
        const PathSmootherActorWidthCast* pOwner;
        explicit ArcCastFunctor(const PathSmootherActorWidthCast* apOwner) : pOwner(apOwner) {}
    };

    BSPathSmootherRayCastParams SmoothingParams;
    IPathSmootherRayCast& rCostComputingRaycast;
    float fRadius;

    bool DoubleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& arEntryLocation,
                                      const Sphere& arSphere,
                                      const AngleSinCosArc& arArc) const;

    bool CastToPoint(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd, BSFastNavmeshEdgeLocation& arOut) const {
        BSNavmeshRaycast raycast(arStart, arEnd);
        FindMatchingEdgeFunctorUseHandles matchFunctor;
        EdgeFilterFunctor filterFunctor(SmoothingParams.spFilter, SmoothingParams.bUnk10, SmoothingParams.bUnk11);
        return raycast.Cast(matchFunctor, filterFunctor, arOut);
    }
};

extern bool FUN_14252c410(const PathSmootherActorWidthCast::ArcCastFunctor& arFunctor,
                          const BSFastNavmeshEdgeLocation& arStartLoc,
                          const Sphere& arSphere,
                          const AngleSinCosArc& arArc,
                          BSFastNavmeshEdgeLocation& arEndLoc);

// src: PC_PDB_2019 0x14252a4f0
bool PathSmootherActorWidthCast::DoubleCheckArcAgainstNavMesh(
    const BSFastNavmeshEdgeLocation& arEntryLocation,
    const Sphere& arSphere,
    const AngleSinCosArc& arArc) const
{
    BSFastNavmeshEdgeLocation startLoc(arEntryLocation.pNavmesh, arEntryLocation.usTriangle, -1, arEntryLocation.Location);
    const float fActorRadius = fRadius;

    float fLeftRadius = (arArc.Dir == ANGLE_DIRECTION_CW)
        ? (arSphere.fRadius - fActorRadius)
        : (fActorRadius + arSphere.fRadius);
    NiPoint2 leftOff = fLeftRadius * arArc.Start;
    Sphere leftSphere(arSphere.Center, fLeftRadius);

    bool bResult = false;
    BSFastNavmeshEdgeLocation leftLoc;
    if (CastToPoint(startLoc, arSphere.Center + leftOff, leftLoc)) {
        bool bLeftOk = true;
        if (fLeftRadius >= DAT_142c48d60) {
            BSFastNavmeshEdgeLocation dummyLeftEnd;
            bLeftOk = FUN_14252c410(ArcCastFunctor(this), leftLoc, leftSphere, arArc, dummyLeftEnd);
        }
        if (bLeftOk) {
            float fRightRadius = (arArc.Dir == ANGLE_DIRECTION_CW)
                ? (fActorRadius + arSphere.fRadius)
                : (arSphere.fRadius - fActorRadius);
            NiPoint2 rightOff = fRightRadius * arArc.Start;
            Sphere rightSphere(arSphere.Center, fRightRadius);

            BSFastNavmeshEdgeLocation rightLoc;
            if (CastToPoint(startLoc, arSphere.Center + rightOff, rightLoc)) {
                bool bRightOk = true;
                if (fRightRadius >= DAT_142c48d60) {
                    BSFastNavmeshEdgeLocation dummyRightEnd;
                    bRightOk = FUN_14252c410(ArcCastFunctor(this), rightLoc, rightSphere, arArc, dummyRightEnd);
                }
                if (bRightOk) {
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14252a4f0

// @f4 0x14252afb0
namespace f4m_14252afb0 {
class NiPoint3;
struct BSFastNavmeshEdgeLocation;

struct BSIntrusiveRefCounted {
    long refCount;
};

// RTTI places the intrusive base at +8; slot zero is the deleting destructor.
class BSPathingLockData : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingLockData();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;

template <class T>
class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

private:
    T* ptr;
};

typedef BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> LockDataPtr;

struct BSPathSmootherRayCastParams {
    float distance;
    LockDataPtr lockData;
    uint8_t traversalFlags;
    bool allowClosedDoors;
};

class EdgeFilterFunctor {
public:
    EdgeFilterFunctor(const LockDataPtr& data, uint8_t flags, bool allowDoors) :
        lockData(data), traversalFlags(flags), allowClosedDoors(allowDoors) {}

private:
    LockDataPtr lockData;
    uint8_t traversalFlags;
    bool allowClosedDoors;
};

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& from, const NiPoint3& to) : start(from), end(to) {}

    template <class MatchEdge, class Filter>
    bool Cast(MatchEdge&, Filter&, BSFastNavmeshEdgeLocation&);

private:
    const BSFastNavmeshEdgeLocation& start;
    const NiPoint3& end;
};

class PathSmootherActorWidthCast {
    BSPathSmootherRayCastParams params;

public:
    class ArcCastFunctor {
    public:
        bool operator()(const BSFastNavmeshEdgeLocation&, const NiPoint3&, BSFastNavmeshEdgeLocation&) const;

    private:
        const PathSmootherActorWidthCast& owner;
    };
};

// src: PC_PDB_2019 0x14252afb0
bool PathSmootherActorWidthCast::ArcCastFunctor::operator()(const BSFastNavmeshEdgeLocation& start,
    const NiPoint3& end, BSFastNavmeshEdgeLocation& result) const
{
    BSNavmeshRaycast ray(start, end);
    FindMatchingEdgeFunctorUseHandles match;
    EdgeFilterFunctor filter(owner.params.lockData, owner.params.traversalFlags, owner.params.allowClosedDoors);
    return ray.Cast(match, filter, result);
}
}   // namespace f4m_14252afb0
