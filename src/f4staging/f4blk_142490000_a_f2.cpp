// src/f4staging/f4blk_142490000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14249a060
namespace f4m_14249a060 {
struct Vec3_14249a060 {
    float x, y, z;
};

struct Functor_14249a060 {
    void* vptr;
    Vec3_14249a060 point;
    void* node;
    uint16_t index;
    uint16_t pad22;
    uint32_t pad24;
    uint32_t extra;
    uint32_t pad2c;
    Vec3_14249a060 closest;
    uint32_t pad3c;
    float distance;

    int FUN_14249a060(void* obj, uint16_t idx, uint32_t extraValue);
};

bool FUN_1424aedf0(void* obj, uint16_t idx, uint32_t extra, Vec3_14249a060* a, Vec3_14249a060* b);
void FUN_1424c5470(Vec3_14249a060* point, Vec3_14249a060* a, Vec3_14249a060* b, Vec3_14249a060* out);
void* FUN_1424acdf0(void* obj);

int Functor_14249a060::FUN_14249a060(void* obj, uint16_t idx, uint32_t extraValue)
{
    Vec3_14249a060 a;
    Vec3_14249a060 b;
    Vec3_14249a060 c;
    if (FUN_1424aedf0(obj, idx, extraValue, &a, &b)) {
        FUN_1424c5470(&point, &a, &b, &c);
        float dx = c.x - point.x;
        float dy = c.y - point.y;
        float dz = c.z - point.z;
        float d = dy * dy + dx * dx + dz * dz;
        if (d < distance) {
            distance = d;
            node = FUN_1424acdf0(obj);
            index = idx;
            extra = extraValue;
            closest = c;
        }
    }
    return 1;
}
}   // namespace f4m_14249a060

// @f4 0x14249a280
namespace f4m_14249a280 {
class ScrapHeap;   // src: PDB 1.10.155
class BSNavmesh;   // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArray<float,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct FloatScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct EdgeLocationScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// FindFirstGreaterEqualSorted<float,BSScrapArrayAllocator>  // src: PDB 1.10.155
uint32_t FUN_142498400(FloatScrapArray* apArray, const float* apValue);

// BSTArray<float,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
void FUN_1407751b0(FloatScrapArray* apArray, uint32_t auiIndex, const float* apValue);

// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
void FUN_142495810(EdgeLocationScrapArray* apArray, BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3* apPoint);

// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
void FUN_142498990(EdgeLocationScrapArray* apArray, uint32_t auiIndex, BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3* apPoint);

// BSNavmesh::GetEdgeVertices  // src: PDB 1.10.155
bool FUN_1424aedf0(BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge, NiPoint3* apEdgeVert0, NiPoint3* apEdgeVert1);

// BSNavmeshMath::ProjectPointOntoSegment  // src: PDB 1.10.155
void FUN_1424c5470(const NiPoint3* apCenter, const NiPoint3* apEdgeVert0, const NiPoint3* apEdgeVert1, NiPoint3* apProjectedPoint);

// `anonymous namespace'::SortIntersectingEdgesFunctor  // src: PDB 1.10.155
struct SortIntersectingEdgesFunctor
{
    void* vtable;
    FloatScrapArray squareDistances;
    EdgeLocationScrapArray* outEdges;
    NiPoint3* center;
    float radiusSqr;
    float heightBelow;
    float heightAbove;
};

// `anonymous namespace'::SortIntersectingEdgesFunctor::operator()  // src: PDB 1.10.155
__int64 FUN_14249a280(SortIntersectingEdgesFunctor* apThis, BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge)
{
    NiPoint3 edgeVert0;
    NiPoint3 edgeVert1;
    if (!FUN_1424aedf0(apMesh, ausTriangle, aiEdge, &edgeVert0, &edgeVert1))
        return 1;

    NiPoint3 projectedPoint;
    FUN_1424c5470(apThis->center, &edgeVert0, &edgeVert1, &projectedPoint);

    const NiPoint3* center = apThis->center;
    float deltaX = projectedPoint.x - center->x;
    float deltaY = projectedPoint.y - center->y;
    float deltaZ = projectedPoint.z - center->z;
    float dySquared = deltaY * deltaY;
    const float fxyDistSqrValue = dySquared + deltaX * deltaX;
    float fxyDistSqr = fxyDistSqrValue;
    if (fxyDistSqrValue > apThis->radiusSqr)
        return 1;
    if (deltaZ <= -apThis->heightBelow || deltaZ >= apThis->heightAbove)
        return 1;

    FloatScrapArray* distances = &apThis->squareDistances;
    uint32_t index = FUN_142498400(distances, &fxyDistSqr);
    if (index != 0xFFFFFFFFu)
    {
        FUN_1407751b0(distances, index, &fxyDistSqr);
        NiPoint3 point;
        point.x = projectedPoint.x;
        point.y = projectedPoint.y;
        point.z = projectedPoint.z;
        FUN_142498990(apThis->outEdges, index, apMesh, ausTriangle, aiEdge, &point);
    }
    else
    {
        NiPoint3 scratch;
        ScrapAllocatorFunctor* functor = (ScrapAllocatorFunctor*)&scratch;
        functor->vftable = DAT_142c49db8;
        functor->pAllocator = &distances->allocator;
        uint32_t newIndex = distances->base.AddUninitialized((BSTArrayBase::IAllocatorFunctor&)*functor, distances->allocator.capacity, 4u);
        if (newIndex != 0xFFFFFFFFu)
        {
            float* dest = (float*)distances->allocator.data + newIndex;
            if (dest != nullptr)
                *dest = fxyDistSqrValue;
        }
        scratch.x = projectedPoint.x;
        scratch.y = projectedPoint.y;
        scratch.z = projectedPoint.z;
        FUN_142495810(apThis->outEdges, apMesh, ausTriangle, aiEdge, &scratch);
    }
    return 1;
}
}   // namespace f4m_14249a280
