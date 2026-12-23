// src/f4staging/f4blk_142490000_4_f4_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>
#include <float.h>

// @f4 0x1424944e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424944e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 edec9b8. Partial navmesh through triangles.
enum EDGE_EXTRA_INFO_TYPE
{
    EIT_INVALID = -1,
    EIT_PORTAL = 0,
    EIT_LEDGE_UP = 1,
    EIT_LEDGE_DOWN = 2,
    EIT_ENABLE_DISABLE_PORTAL = 3
};


template<class T> static __forceinline T& item(const BSTArray<T,BSTArrayHeapAllocator>& a, unsigned index)
{
    return static_cast<T*>(a.data)[index];
}

struct BSNavmeshVertex {
  NiPoint3 Location;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};

struct BSNavmesh : BSIntrusiveRefCounted {
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> Triangles;

    const BSNavmeshTriangle* getTriangle(unsigned short id) const { return &item(Triangles,id); }
    __forceinline void getCenter(unsigned short id, NiPoint3& out) const {
        const BSNavmeshTriangle& tri = item(Triangles,id);
        out = item(Vertices,tri.Vertices[0]).Location;
        const NiPoint3& b = item(Vertices,tri.Vertices[1]).Location;
        out.x += b.x; out.y += b.y; out.z += b.z;
        const NiPoint3& c = item(Vertices,tri.Vertices[2]).Location;
        out.x += c.x; out.y += c.y; out.z += c.z;
        out.x *= 0.333333f; out.y *= 0.333333f; out.z *= 0.333333f;
    }
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const struct BSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch);
    bool GetEdgeVertices(unsigned short ausTri, int aiEdge, NiPoint3* apV1, NiPoint3* apV2);
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

struct BSNavmeshMath {
    static bool LineSegmentToLine2DIntersection(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c, const NiPoint3& d, float& arT);
};


class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};
struct IPathFollowerAction { virtual ~IPathFollowerAction(); };
class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    MovementMessageJump(float afJumpHeight, bool abClampJumpDistance);
    float fJumpHeight;
    bool ClampJumpDistance;
};
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer;
template<> class BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> {
public:
    const BSTSmartPointer& FUN_140f2d860(MovementMessage*);
    BSTSmartPointer& reset(decltype(nullptr)) {
        if (pPtr != nullptr) {
            MovementMessage* old = pPtr;
            pPtr = nullptr;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->uiRefCount))) delete old;
        }
        return *this;
    }
    MovementMessage* pPtr;
};
struct TrianglePathSplitLocationAndAction {
    BSFastNavmeshTriLocation Location;
    BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> spAction;
};
struct TrianglePathSplitData {
    TrianglePathSplitLocationAndAction Start;
    TrianglePathSplitLocationAndAction End;
};

class BSPathing {
public:
    bool FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle& arEdge, float afA, float afB, BSFastNavmeshTriLocation& arOut);
};
extern "C" BSPathing* DAT_1458ceb18;

void* AllocateDefaultAlignedBytes(unsigned __int64 aSize);

static_assert(sizeof(BSFastNavmeshTriLocation)==32 && sizeof(BSFastNavmeshEdgeHandle)==24,"handles");
static_assert(sizeof(MovementMessageJump)==32 && sizeof(TrianglePathSplitData)==80,"split");
struct ITrianglePathSplitter {
    virtual ~ITrianglePathSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& arSourceNode, const BSFastNavmeshEdgeHandle& arLink, const BSFastNavmeshTriLocation& arDestNode, TrianglePathSplitData& arOutSplitData) = 0;
};

struct TrianglePathWaterAndLedgeSplitter : ITrianglePathSplitter {
    const class BSPathingRequest& rRequest;
    float fActorRadius;
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& arSourceNode, const BSFastNavmeshEdgeHandle& arLink, const BSFastNavmeshTriLocation& arDestNode, TrianglePathSplitData& arOutSplitData);
};

// src: PC_PDB_2019 0x1424944e0
bool TrianglePathWaterAndLedgeSplitter::ShouldSplit(const BSFastNavmeshTriLocation& arSourceNode, const BSFastNavmeshEdgeHandle& arLink, const BSFastNavmeshTriLocation& arDestNode, TrianglePathSplitData& arOutSplitData)
{
    NiPoint3 vert2;
    NiPoint3 vert1;
    float fpreferredParamFromEdge;
    NiPoint3 prevTriCenter;
    BSFastNavmeshEdgeHandle matchingEdge;
    NiPoint3 nextTriCenter;
    NiPoint3 matchingVert2;
    NiPoint3 matchingVert1;
    BSFastNavmeshTriLocation endLocation;
    float fpreferredParamToMatchingEdge;
    BSFastNavmeshTriLocation startLocation;
    const BSNavmeshTriangle* pSrcTri = arSourceNode.pNavMesh->getTriangle(arSourceNode.usTriangle);
    const BSNavmeshTriangle* pDstTri = arDestNode.pNavMesh->getTriangle(arDestNode.usTriangle);
    BSFastNavmeshEdgeHandle kProbe;
    kProbe.pNavMesh = arSourceNode.pNavMesh;
    kProbe.usTriangle = arSourceNode.usTriangle;
    kProbe.iEdgeIndex = arLink.iEdgeIndex;
    EDGE_EXTRA_INFO_TYPE iType = BSNavmesh::GetEdgeType(kProbe);
    bool bOk;
    if (pSrcTri && pDstTri && (iType == EIT_LEDGE_DOWN || ((pDstTri->ucTraversalFlags ^ pSrcTri->ucTraversalFlags) & 4))) {
        bOk = arLink.pNavMesh->GetEdgeVertices(arLink.usTriangle, arLink.iEdgeIndex, &vert1, &vert2);
        if (bOk) {
            arSourceNode.pNavMesh->getCenter(arSourceNode.usTriangle,prevTriCenter);
            arDestNode.pNavMesh->getCenter(arDestNode.usTriangle,nextTriCenter);
            fpreferredParamFromEdge = FLT_MAX;
            if (!BSNavmeshMath::LineSegmentToLine2DIntersection(vert1, vert2, prevTriCenter, nextTriCenter, fpreferredParamFromEdge))
                fpreferredParamFromEdge = 0.5f;
            bOk = BSNavmesh::GetMatchingEdge(arLink, matchingEdge);
            if (bOk) {
                bOk = matchingEdge.pNavMesh->GetEdgeVertices(matchingEdge.usTriangle, matchingEdge.iEdgeIndex, &matchingVert1, &matchingVert2);
                if (bOk) {
                    fpreferredParamToMatchingEdge = FLT_MAX;
                    if (!BSNavmeshMath::LineSegmentToLine2DIntersection(matchingVert1, matchingVert2, prevTriCenter, nextTriCenter, fpreferredParamToMatchingEdge))
                        fpreferredParamToMatchingEdge = 0.5f;
                    bool bJump = iType == EIT_LEDGE_DOWN;
                    if (DAT_1458ceb18->FindBestActorLocationFromTriangleEdge(arLink, fpreferredParamFromEdge, bJump ? 1.0f : fActorRadius, startLocation) &&
                        DAT_1458ceb18->FindBestActorLocationFromTriangleEdge(matchingEdge, fpreferredParamToMatchingEdge, fActorRadius, endLocation)) {
                        arOutSplitData.Start.Location.pNavMesh = startLocation.pNavMesh;
                        arOutSplitData.Start.Location.usTriangle = startLocation.usTriangle;
                        arOutSplitData.Start.Location.Location = startLocation.Location;
                        bOk = true;
                        if (bJump) {
                            void* pMem = AllocateDefaultAlignedBytes(sizeof(MovementMessageJump));
                            MovementMessage* pMsg = pMem ? new (pMem) MovementMessageJump(16.0f, bOk) : 0;
                            arOutSplitData.Start.spAction.FUN_140f2d860(pMsg);
                        } else {
                            arOutSplitData.Start.spAction.reset(nullptr);
                        }
                        arOutSplitData.End.Location.pNavMesh = endLocation.pNavMesh;
                        arOutSplitData.End.Location.usTriangle = endLocation.usTriangle;
                        arOutSplitData.End.Location.Location = endLocation.Location;
                        arOutSplitData.End.spAction.reset(nullptr);
                    } else {
                        bOk = false;
                    }
                }
            }
        }
    } else {
        bOk = false;
    }
    return bOk;
}
}   // namespace f4m_1424944e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
