// src/f4staging/f4blk_142490000_3_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <new>

// @f4 0x142493400
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142493400 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    explicit BSScrapArray(uint32_t auiReserveSize) {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserveSize, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t QSize() const { return size; }
    T *begin() { return static_cast<T *>(this->QBuffer()); }
    T &operator[](uint32_t auiIndex) { return begin()[auiIndex]; }
    uint32_t AddUninitialized() {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                              this->QAllocSize(), sizeof(T));
    }
    uint32_t Add(T aItem) {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (begin() + uiIndex) T(aItem);
        return uiIndex;
    }
    template <class P0, class P1> uint32_t Add(P0 aP0, P1 aP1) {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (begin() + uiIndex) T(aP0, aP1);
        return uiIndex;
    }
};

typedef NiPoint3 BSNavmeshVertex;

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int uiTriangleFlags;
    unsigned char cFlags;
};

class BSNavmesh {
  public:
    virtual ~BSNavmesh();
    bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3 *apRetVert1, NiPoint3 *apRetVert2);
    NiPoint3 GetNormal(unsigned short apTriangle) const;
    const BSNavmeshVertex &GetVertex(unsigned short index) const {
        return static_cast<const BSNavmeshVertex *>(Vertices.QBuffer())[index];
    }
    const BSNavmeshTriangle &GetTriangle(unsigned short index) const {
        return static_cast<const BSNavmeshTriangle *>(Triangles.QBuffer())[index];
    }
    NiPoint3 GetTriangleCenter(unsigned short ausTriangle) const {
        const BSNavmeshTriangle &rTriangle = GetTriangle(ausTriangle);
        NiPoint3 center = GetVertex(rTriangle.Vertices[0]);
        center += GetVertex(rTriangle.Vertices[1]);
        center += GetVertex(rTriangle.Vertices[2]);
        center *= 0.333333f;
        return center;
    }

    unsigned int uiRefCount;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &arOther)
        : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}
    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &arOther) {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
    BSNavmesh *pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    bool GetEdgeVertices(NiPoint3 *start, NiPoint3 *end) const {
        return pNavMesh->GetEdgeVertices(usTriangle, iEdge, start, end);
    }
    NiPoint3 GetNormal() const { return pNavMesh->GetNormal(usTriangle); }
    NiPoint3 GetTriangleCenter() const { return pNavMesh->GetTriangleCenter(usTriangle); }
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSFastNavmeshEdgeHandle aHandle, NiPoint3 aLocation)
        : BSFastNavmeshEdgeHandle(aHandle), Location(aLocation) {}
    NiPoint3 Location;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &arHandle, const NiPoint3 &arLocation)
        : BSFastNavmeshTriHandle(arHandle), Location(arLocation) {}
    NiPoint3 Location;
};

namespace {
struct TripleCheckRayData {
    BSFastNavmeshEdgeLocation Start;
    NiPoint3 EdgeDirection;
    NiPoint3 EdgeNormal;
    float fActorRadius;
    void Set(NiPoint3 aDir, NiPoint3 aNormal, float afRadius) {
        EdgeDirection = aDir;
        EdgeNormal = aNormal;
        fActorRadius = afRadius;
    }
};
bool TripleCheckRayFromEdge(const TripleCheckRayData &arInData, BSFastNavmeshEdgeLocation &arOutLocation);
} // namespace

// The initial insertion calls the array member with the array address first.
extern uint32_t FUN_1424958c0(BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator> *,
                              BSFastNavmeshEdgeHandle, NiPoint3);

class BSPathing {
  public:
    bool FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle &arEdge,
                                               float afPreferredEdgeParameter, float afActorRadius,
                                               BSFastNavmeshTriLocation &arOutLocation);
};

// Fraction of the distance from an edge sample toward the triangle center.
extern const float DAT_142c4b194;

// src: PC_PDB_2019 0x142493400
bool BSPathing::FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle &arEdge,
                                                      float afPreferredEdgeParameter, float afActorRadius,
                                                      BSFastNavmeshTriLocation &arOutLocation) {
    NiPoint3 vert2Loc;
    NiPoint3 vert1Loc;
    bool bResult = arEdge.GetEdgeVertices(&vert1Loc, &vert2Loc);
    if (bResult) {
        NiPoint3 edge = vert2Loc - vert1Loc;
        NiPoint3 edgeDirection = edge;
        float fEdgeLength = edgeDirection.UnitizeGetLength();
        bResult = fEdgeLength > 0.1f;
        if (bResult) {
            const NiPoint3 &triNormal = arEdge.GetNormal();
            NiPoint3 triCenter = arEdge.GetTriangleCenter();
            NiPoint3 edgeNormal = triNormal.Cross(edgeDirection);
            NiPoint3 preferredPoint = edge;
            preferredPoint *= afPreferredEdgeParameter;
            preferredPoint += vert1Loc;

            BSScrapArray<NiPoint3> LeftPoints(32);
            float fStep = afActorRadius / fEdgeLength;
            for (float fParameter = afPreferredEdgeParameter - fStep; fParameter >= 0.0f; fParameter -= fStep) {
                NiPoint3 point = edge;
                point *= fParameter;
                point += vert1Loc;
                LeftPoints.Add(point);
            }

            TripleCheckRayData rayData;
            BSScrapArray<NiPoint3> RightPoints(32);
            for (float fParameter = fStep + afPreferredEdgeParameter; fParameter <= 1.0f; fParameter += fStep) {
                NiPoint3 point = edge;
                point *= fParameter;
                point += vert1Loc;
                RightPoints.Add(point);
            }

            BSScrapArray<BSFastNavmeshEdgeLocation> CheckPoints(32);
            FUN_1424958c0(&CheckPoints, arEdge, (triCenter - preferredPoint) * DAT_142c4b194 + preferredPoint);
            unsigned int uiLeftCount = LeftPoints.QSize();
            unsigned int uiRightCount = RightPoints.QSize();
            unsigned int uiBothCount = uiLeftCount < uiRightCount ? uiLeftCount : uiRightCount;
            unsigned int i = 0;
            for (; i < uiBothCount; ++i) {
                CheckPoints.Add(arEdge, (triCenter - LeftPoints[i]) * DAT_142c4b194 + LeftPoints[i]);
                CheckPoints.Add(arEdge, (triCenter - RightPoints[i]) * DAT_142c4b194 + RightPoints[i]);
            }
            for (; i < uiLeftCount; ++i)
                CheckPoints.Add(arEdge, (triCenter - LeftPoints[i]) * DAT_142c4b194 + LeftPoints[i]);
            for (; i < uiRightCount; ++i)
                CheckPoints.Add(arEdge, (triCenter - RightPoints[i]) * DAT_142c4b194 + RightPoints[i]);

            rayData.Set(edgeDirection, edgeNormal, afActorRadius);
            bResult = false;
            for (unsigned int uiCheck = 0; uiCheck < CheckPoints.QSize() && !bResult; ++uiCheck) {
                rayData.Start = CheckPoints[uiCheck];
                BSFastNavmeshEdgeLocation outLocation;
                bResult = TripleCheckRayFromEdge(rayData, outLocation);
                if (bResult)
                    arOutLocation = BSFastNavmeshTriLocation(outLocation, outLocation.Location);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_142493400
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
