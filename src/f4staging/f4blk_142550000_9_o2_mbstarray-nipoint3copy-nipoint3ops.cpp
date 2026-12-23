// src/f4staging/f4blk_142550000_9_o2_mbstarray-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <math.h>

// @f4 0x142559e30
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_142559e30 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& handle)
        : pNavmesh(handle.pNavmesh), usTriangle(handle.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& handle) {
        pNavmesh = handle.pNavmesh;
        usTriangle = handle.usTriangle;
        return *this;
    }

    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

// src: PC_PDB_2019 (AngleSinCos: fCos, fSin). The copy constructor is a user one: the kept
// BSTArray<AngleSinCosArc>::Add<AngleSinCos,AngleSinCos,ANGLE_DIRECTION> (0x1424d16b0) takes its by-value AngleSinCos
// arguments by address (not trivially copyable) and copies them member by member.
struct AngleSinCos {
    AngleSinCos() {}
    AngleSinCos(float cos, float sin) : fCos(cos), fSin(sin) {}
    AngleSinCos(const AngleSinCos& o) : fCos(o.fCos), fSin(o.fSin) {}
    AngleSinCos operator+(const AngleSinCos& rhs) const {
        return AngleSinCos(fCos * rhs.fCos - fSin * rhs.fSin, fSin * rhs.fCos + fCos * rhs.fSin);
    }
    AngleSinCos& operator+=(const AngleSinCos& rhs) {
        float cos = fCos;
        float sin = fSin;
        fCos = cos * rhs.fCos - sin * rhs.fSin;
        fSin = sin * rhs.fCos + cos * rhs.fSin;
        return *this;
    }

    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION {
    ANGLE_DIRECTION_LEFT = 0,
    ANGLE_DIRECTION_RIGHT = 1
};

struct Sphere {
    NiPoint3 Center;
    float fRadius;
};

struct BSPathSmootherPOV {
    uint32_t eType;
    Sphere SphereData;
};

class BSNavmeshInfo;
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray;

class BSPathingLocation {
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

class MovementMessage;

class BSPathingNode {
public:
    ~BSPathingNode();

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spAction;
    NiPoint3 Tangent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

    T& back() {
        T* entries = static_cast<T*>(this->data);
        return entries[size - 1];
    }
    void pop_back() {
        back().~T();
        --size;
    }
};

namespace {

struct GroundNodeAndTangentModifyFunctor {
    bool operator()(BSPathingNode&) const { return true; }
};

template <class Modify>
struct NodeAndTangentFunctor {
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& rNodes;
    Modify& rModify;

    bool operator()(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
                    const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const
    {
        BSFastNavmeshEdgeLocation newNodeLocation(arLocation);
        NiPoint3 tangent;
        tangent.z = NiPoint3::ZERO.z;
        if (aeDir == ANGLE_DIRECTION_LEFT) {
            tangent.x = -arAngle.fSin;
            tangent.y = arAngle.fCos;
        } else {
            tangent.x = arAngle.fSin;
            tangent.y = -arAngle.fCos;
        }
        tangent *= arPOV.SphereData.fRadius * 3.0f;
        rNodes.Add(BSPathingLocation(newNodeLocation), tangent);
        bool accepted = rModify(rNodes.back());
        if (!accepted)
            rNodes.pop_back();
        return accepted;
    }
};

}

// src: PC_PDB_2019 (AngleSinCosArc: Start, End, Dir); the (AngleSinCos, AngleSinCos, ANGLE_DIRECTION) constructor is the
// one the map's BSTArray<AngleSinCosArc>::Add/ConstructItems<AngleSinCos,AngleSinCos,ANGLE_DIRECTION> use
struct AngleSinCosArc {

    AngleSinCosArc(AngleSinCos aStart, AngleSinCos aEnd, ANGLE_DIRECTION aeDir) : Start(aStart), End(aEnd), Dir(aeDir) {}
    float GetAngleLength() const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

namespace BSPathSmootherRayCast {
bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& arStartLocation, const Sphere& arSphere,
                                  const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arEndLocation);
}

namespace {

template <class Functor>
bool IterateOverArc(Functor& arFunctor, const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc,
                    const BSFastNavmeshEdgeLocation& arEntryLocation,
                    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle);

// src: PC_PDB_2019 0x142559e30
template <>
bool IterateOverArc<NodeAndTangentFunctor<GroundNodeAndTangentModifyFunctor> >(
    NodeAndTangentFunctor<GroundNodeAndTangentModifyFunctor>& arFunctor, const BSPathSmootherPOV& arPOV,
    const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation,
    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle)
{
    bool bResult = true;
    arFunctor(arArc.Start, arArc.Dir, arPOV, arEntryLocation);

    float fArcLength = arArc.GetAngleLength();
    if (fArcLength > afStepAngle) {
        uint32_t uiSteps = (uint32_t)(fArcLength / afStepAngle);
        float fStep;
        if (arArc.Dir == ANGLE_DIRECTION_LEFT)
            fStep = fArcLength / (uiSteps + 1);
        else
            fStep = -(fArcLength / (uiSteps + 1));
        // Q14: the step is filled member by member and the arc start copied into a local first (the PDB lists only the
        // stack locals); built with the (cos, sin) constructor, or with arArc.Start used directly, VS2012 defines the
        // rotation products in another order (8 and 26 rows)
        AngleSinCos stepAngle;
        stepAngle.fCos = cosf(fStep);
        stepAngle.fSin = sinf(fStep);

        BSFastNavmeshEdgeLocation currentLocation(arEntryLocation);
        AngleSinCos startAngle(arArc.Start);
        AngleSinCosArc currentArc(startAngle, startAngle + stepAngle, arArc.Dir);

        for (uint32_t i = 0; i < uiSteps && bResult; ++i) {
            BSFastNavmeshEdgeLocation newNodeLocation;
            bResult = BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(currentLocation, arPOV.SphereData,
                                                                         currentArc, newNodeLocation);
            if (bResult) {
                arFunctor(currentArc.End, arArc.Dir, arPOV, newNodeLocation);
                currentArc.Start += stepAngle;
                currentLocation = newNodeLocation;
            }
            currentArc.End += stepAngle;
        }
    }

    if (bResult)
        arFunctor(arArc.End, arArc.Dir, arPOV, arExitLocation);
    return bResult;
}

}
}   // namespace f4m_142559e30
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
