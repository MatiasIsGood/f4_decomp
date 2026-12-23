// src/f4staging/f4blk_142560000_4_f5_mbstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include <math.h>
#include <new>
#include <string.h>

// @f4 0x1425648e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BS_USE_DIRECTX_MATH")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1425648e0 {
#define NDEBUG
#define BS_USE_DIRECTX_MATH
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSScrapArray<T>, an otherwise empty derived wrapper.
// The allocator, count base, functor and generic array remain the provided types.
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

// src: PC_PDB_2019 BSIntrusiveRefCounted, absent from the current supplied headers.
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSNavmeshVertex, a containing structure, not a Point3 base.
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PC_PDB_2019 actual primary base and virtual destructor.
// Existing-object prefix only; never constructed, copied, destroyed or claimed520B.
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
};

// src: PC_PDB_2019 BSFastNavmeshVertHandle.
struct BSFastNavmeshVertHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usVertex;
};

// The native reads this global. Its mathematical ZERO identity is inferred.

// src: PC_PDB_2019 AngleSinCos, absent from the supplied headers.
struct AngleSinCos
{
    float fCos;
    float fSin;
    void DivideBy2();
};

extern const float DAT_143036304;
extern const float DAT_146595114;

// src: PC_PDB_2019 0x1424d52a0
void AngleSinCos::DivideBy2()
{
    const float cosine = fCos + 1.0f;
    const float sine = fSin;
    const float normSquared = cosine * cosine + sine * sine;
    int encoded;
    memcpy(&encoded, &normSquared, sizeof(encoded));
    encoded = 0x5f3759df - (encoded >> 1);
    float estimate;
    memcpy(&estimate, &encoded, sizeof(estimate));
    const float inverseLength = estimate *
        (1.5f - ((0.5f * normSquared) * estimate) * estimate);
    if (inverseLength >= DAT_143036304 * DAT_143036304) {
        fCos = cosine * inverseLength;
        fSin = sine * inverseLength;
    } else {
        fCos = 0.0f;
        fSin = 1.0f;
    }
}

namespace VelocityObstacle
{
namespace Utilities
{
// src: PC_PDB_2019 EdgeData; constructor spelling follows the measured inline path.
struct EdgeData
{
    EdgeData() : Edge(NiPoint3::ZERO), fLength(0.0f), finvLength(FLT_MAX),
                 bZeroLength(true) {}
    EdgeData(const NiPoint3& start, const NiPoint3& end)
    {
        NiPoint3 kDir = end - start;
        Edge = kDir;
        fLength = kDir.XYLength();
        bZeroLength = fLength <= 0.1f;
        finvLength = bZeroLength ? FLT_MAX : 1.0f / fLength;
    }
    void Set(const NiPoint3& start, const NiPoint3& end)
    {
        NiPoint3 kDir = end - start;
        Edge = kDir;
        fLength = kDir.XYLength();
        bZeroLength = fLength <= 0.1f;
        finvLength = bZeroLength ? FLT_MAX : 1.0f / fLength;
    }

    NiPoint3 Edge;
    float fLength;
    float finvLength;
    bool bZeroLength;
};

// src: PC_PDB_2019 0x1425643b0
void AddVerticesForCorner(const EdgeData& firstEdgeData, const NiPoint3& currentVertLoc,
    const EdgeData& secondEdgeData, float offset, BSScrapArray<NiPoint3>& outVerts)
{
    AngleSinCos firstNormal;
    AngleSinCos secondNormal;
    if (!firstEdgeData.bZeroLength) {
        firstNormal.fCos = firstEdgeData.Edge.y * firstEdgeData.finvLength;
        firstNormal.fSin = -(firstEdgeData.Edge.x * firstEdgeData.finvLength);
        if (!secondEdgeData.bZeroLength) {
            secondNormal.fCos = -(secondEdgeData.Edge.y * secondEdgeData.finvLength);
            secondNormal.fSin = secondEdgeData.Edge.x * secondEdgeData.finvLength;
        } else {
            secondNormal.fCos = firstNormal.fSin;
            secondNormal.fSin = -firstNormal.fCos;
        }
    } else {
        if (secondEdgeData.bZeroLength)
            return;
        secondNormal.fCos = -(secondEdgeData.Edge.y * secondEdgeData.finvLength);
        secondNormal.fSin = secondEdgeData.Edge.x * secondEdgeData.finvLength;
        firstNormal.fCos = -secondNormal.fSin;
        firstNormal.fSin = secondNormal.fCos;
    }

    const float firstOffsetX = firstNormal.fCos * offset;
    const float firstOffsetY = firstNormal.fSin * offset;
    const float secondOffsetX = secondNormal.fCos * offset;
    const float secondOffsetY = secondNormal.fSin * offset;
    const float angle45 = DAT_146595114;
    const float cosine45 = cosf(angle45);
    const float sine45 = sinf(angle45);
    AngleSinCos lowerBoundary;
    lowerBoundary.fCos = cosine45 * firstNormal.fCos + sine45 * firstNormal.fSin;
    lowerBoundary.fSin = cosine45 * firstNormal.fSin - sine45 * firstNormal.fCos;
    const float pi = 3.14159274f;
    const float cosinePi = cosf(pi);
    const float sinePi = sinf(pi);
    AngleSinCos upperBoundary;
    upperBoundary.fCos = cosinePi * firstNormal.fCos - sinePi * firstNormal.fSin;
    upperBoundary.fSin = cosinePi * firstNormal.fSin + sinePi * firstNormal.fCos;

    AngleSinCos relativeNext;
    relativeNext.fCos = lowerBoundary.fCos * secondNormal.fCos
                     + lowerBoundary.fSin * secondNormal.fSin;
    relativeNext.fSin = lowerBoundary.fCos * secondNormal.fSin
                     - lowerBoundary.fSin * secondNormal.fCos;
    AngleSinCos relativeLimit;
    relativeLimit.fCos = lowerBoundary.fCos * upperBoundary.fCos
                      + lowerBoundary.fSin * upperBoundary.fSin;
    relativeLimit.fSin = lowerBoundary.fCos * upperBoundary.fSin
                      - lowerBoundary.fSin * upperBoundary.fCos;
    int nextQuadrant = relativeNext.fSin < 0.0f ? 3 : 0;
    if (relativeNext.fCos < 0.0f)
        nextQuadrant ^= 1;
    int limitQuadrant = relativeLimit.fSin < 0.0f ? 3 : 0;
    if (relativeLimit.fCos < 0.0f)
        limitQuadrant ^= 1;
    bool within = nextQuadrant < limitQuadrant;
    if (nextQuadrant == limitQuadrant) {
        if (nextQuadrant == 0 || nextQuadrant == 3)
            within = relativeNext.fSin <= relativeLimit.fSin;
        else
            within = relativeNext.fSin >= relativeLimit.fSin;
    }

    if (!within) {
        AngleSinCos deltaAngle;
        deltaAngle.fCos = secondNormal.fCos * firstNormal.fCos
                        + secondNormal.fSin * firstNormal.fSin;
        deltaAngle.fSin = secondNormal.fCos * firstNormal.fSin
                        - secondNormal.fSin * firstNormal.fCos;
        deltaAngle.DivideBy2();
        const float middleX = deltaAngle.fCos * secondNormal.fCos
                            - deltaAngle.fSin * secondNormal.fSin;
        const float middleY = deltaAngle.fSin * secondNormal.fCos
                            + deltaAngle.fCos * secondNormal.fSin;
        {
            const NiPoint3 value(currentVertLoc.x + firstOffsetX,
                currentVertLoc.y + firstOffsetY, currentVertLoc.z);
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&outVerts);
            const unsigned int index = outVerts.AddUninitialized(
                allocator, outVerts.capacity, sizeof(NiPoint3));
            new (static_cast<NiPoint3*>(outVerts.data) + index) NiPoint3(value);
        }
        {
            const NiPoint3 value(currentVertLoc.x + middleX * offset,
                currentVertLoc.y + middleY * offset, currentVertLoc.z);
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&outVerts);
            const unsigned int index = outVerts.AddUninitialized(
                allocator, outVerts.capacity, sizeof(NiPoint3));
            new (static_cast<NiPoint3*>(outVerts.data) + index) NiPoint3(value);
        }
        {
            const NiPoint3 value(currentVertLoc.x + secondOffsetX,
                currentVertLoc.y + secondOffsetY, currentVertLoc.z);
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&outVerts);
            const unsigned int index = outVerts.AddUninitialized(
                allocator, outVerts.capacity, sizeof(NiPoint3));
            new (static_cast<NiPoint3*>(outVerts.data) + index) NiPoint3(value);
        }
    } else {
        const float denominator = secondNormal.fCos * firstNormal.fSin
                                - secondNormal.fSin * firstNormal.fCos;
        NiPoint3 displacement(firstOffsetX, firstOffsetY, 0.0f);
        if (fabsf(denominator) > 0.1f) {
            const float factor = offset / denominator;
            displacement = NiPoint3(firstNormal.fSin - secondNormal.fSin,
                secondNormal.fCos - firstNormal.fCos, 0.0f) * factor;
        }
        const NiPoint3 value = displacement + currentVertLoc;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&outVerts);
        const unsigned int index = outVerts.AddUninitialized(
            allocator, outVerts.capacity, sizeof(NiPoint3));
        if (index != static_cast<unsigned int>(-1))
            new (static_cast<NiPoint3*>(outVerts.data) + index) NiPoint3(value);
    }
}

// Ordinary local read helper; no unproved original getter signature is asserted.
static inline const NiPoint3& readVertex(const BSFastNavmeshVertHandle& handle)
{
    const BSNavmeshVertex* vertices =
        static_cast<const BSNavmeshVertex*>(handle.pNavMesh->Vertices.data);
    return vertices[handle.usVertex].Location;
}

// src: PC_PDB_2019 0x1425648e0.
void OffsetEdgeList(const BSScrapArray<BSFastNavmeshVertHandle>& arInVerts,
                    float afOffset, BSScrapArray<NiPoint3>& arOutOffsetVerts)
{
    const unsigned int count = arInVerts.size;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arOutOffsetVerts);
        arOutOffsetVerts.SetAllocSize(allocator, arOutOffsetVerts.capacity,
                                      count * 2, sizeof(NiPoint3));
    }

    NiPoint3 currentVertLoc = readVertex(
        static_cast<const BSFastNavmeshVertHandle*>(arInVerts.data)[0]);
    NiPoint3 nextVertLoc = readVertex(
        static_cast<const BSFastNavmeshVertHandle*>(arInVerts.data)[1]);
    EdgeData firstEdgeData;
    EdgeData secondEdgeData(currentVertLoc, nextVertLoc);
    AddVerticesForCorner(firstEdgeData, currentVertLoc, secondEdgeData,
                         afOffset, arOutOffsetVerts);

    for (unsigned int i = 2; i < count; ++i)
    {
        // Q14: actual incoming-edge value is the complete negated preceding edge.
        firstEdgeData = secondEdgeData;
        firstEdgeData.Edge *= -1.0f;
        currentVertLoc = nextVertLoc;
        nextVertLoc = readVertex(
            static_cast<const BSFastNavmeshVertHandle*>(arInVerts.data)[i]);
        secondEdgeData.Set(currentVertLoc, nextVertLoc);
        AddVerticesForCorner(firstEdgeData, currentVertLoc, secondEdgeData,
                             afOffset, arOutOffsetVerts);
    }

    firstEdgeData = secondEdgeData;
    firstEdgeData.Edge *= -1.0f;
    currentVertLoc = nextVertLoc;
    secondEdgeData = EdgeData();
    AddVerticesForCorner(firstEdgeData, currentVertLoc, secondEdgeData,
                         afOffset, arOutOffsetVerts);
}
}
}

static_assert(sizeof(BSScrapArray<NiPoint3>) == 32 &&
              sizeof(BSScrapArray<BSFastNavmeshVertHandle>) == 32,
              "PDB scrap-array wrappers");
static_assert(sizeof(BSIntrusiveRefCounted) == 4 && sizeof(BSNavmeshVertex) == 12 &&
              sizeof(BSFastNavmeshVertHandle) == 16 &&
              sizeof(VelocityObstacle::Utilities::EdgeData) == 24,
              "PDB handle and edge layouts");
}   // namespace f4m_1425648e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BS_USE_DIRECTX_MATH")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
