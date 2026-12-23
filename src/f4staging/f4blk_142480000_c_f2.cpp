// src/f4staging/f4blk_142480000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x14248c560
namespace f4m_14248c560 {
struct NavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t unk10;
    uint32_t flags;
};

struct Navmesh {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NavmeshTriangle* triangles;
};

// src: RTTI
struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter();
    virtual bool FUN_14248c560(const NiPoint3& location, const Navmesh* navmesh, uint16_t triangle, const NiPoint3& point);
};

// src: RTTI
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float maxDeltaUp;
    float maxDeltaDown;

    bool FUN_14248c560(const NiPoint3& location, const Navmesh* navmesh, uint16_t triangle, const NiPoint3& point);
};

// Accepts the triangle when the height difference to the point is within the allowed range.
bool FindTriangleForLocationFilterCheckDeltaZ::FUN_14248c560(const NiPoint3& location, const Navmesh* navmesh, uint16_t triangle, const NiPoint3& point)
{
    float deltaZ = location.z - point.z;
    float height = navmesh->triangles[triangle].height;
    float limit = maxDeltaUp > height ? maxDeltaUp : height;
    return (deltaZ >= 0.0f && deltaZ <= limit) || (deltaZ < 0.0f && -deltaZ <= maxDeltaDown);
}
}   // namespace f4m_14248c560

// @f4 0x14248c5f0
namespace f4m_14248c5f0 {
// src: PDB 1.10.155
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 0x14248c5f0
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    BSTArray<void*, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x14248c5f0
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter();
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri) = 0;
};

// src: PC_PDB_2019 0x14248c5f0
struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);

    float fMaxDistAbove;
    float fMaxDistBelow;
};

// src: PC_PDB_2019 0x14248c5f0
struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ
{
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);

    unsigned char ucTraversalFlags;
};

// Matches TraversalFlagsAreCompatible (0x140789170) inlined into IsValidTri.
static inline bool AreTraversalFlagsCompatible(unsigned char aucTraversalFlags, unsigned char aucTriFlags)
{
    // Q14: triangle flags declared before traversal flags to match register allocation.
    const bool bTriSwim = (aucTriFlags & 0x04) != 0;
    const bool bTriNoLarge = (aucTriFlags & 0x01) != 0;
    const bool bNotLarge = (aucTraversalFlags & 0x10) == 0;
    const bool bWater = (aucTraversalFlags & 0x08) != 0;
    const bool bSwim = (aucTraversalFlags & 0x02) != 0;
    if (!((aucTriFlags & 0x10) && !bWater) && !(bTriNoLarge && !bNotLarge) && !(bTriSwim && !bSwim && !bWater))
        return true;
    return false;
}

// src: PC_PDB_2019 0x14248c5f0
bool FindTriangleForLocationTraversableFilter::IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri)
{
    bool bResult = false;
    const BSNavmeshTriangle* pTri = &static_cast<const BSNavmeshTriangle*>(arNavMesh.Triangles.data)[aiTri];
    if (pTri)
    {
        if (AreTraversalFlagsCompatible(ucTraversalFlags, pTri->ucTraversalFlags))
        {
            float fDeltaZ = arLocation.z - arPointOnTri.z;
            float fHeight = pTri->fHeight;
            float fMaxAbove = (fMaxDistAbove > fHeight) ? fMaxDistAbove : fHeight;
            bResult = (fDeltaZ >= 0.0f && fDeltaZ <= fMaxAbove) || (fDeltaZ < 0.0f && -fDeltaZ <= fMaxDistBelow);
        }
    }
    return bResult;
}
}   // namespace f4m_14248c5f0

// @f4 0x14248c730
namespace f4m_14248c730 {
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t flags;
};

class BSNavmesh {
public:
    int64_t vtable;
    int64_t refCount;
    int64_t verticesData;
    int64_t verticesAlloc;
    int64_t verticesSize;
    BSNavmeshTriangle* pTriangles;
};

struct FindTriangleForLocationTraversableFilter {
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);
    int64_t unk08;
    int64_t unk10;
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationTraversableFilter {
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);
    float fWaterHeight;
    bool bCanFloat;
};

extern float DAT_142c4b1c4;

// src: PC_PDB_2019 0x14248c730
bool FindTriangleForLocationWaterFilter::IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri)
{
    const BSNavmeshTriangle* pTri = &arNavMesh.pTriangles[aiTri];
    if (!bCanFloat && pTri && (pTri->flags & 4)) {
        float fDeltaZ = arLocation.z - arPointOnTri.z;
        if ((fDeltaZ >= 0.0f && arLocation.z <= fWaterHeight) ||
            (fDeltaZ < 0.0f && -fDeltaZ <= DAT_142c4b1c4)) {
            return true;
        }
        return false;
    }
    return FindTriangleForLocationTraversableFilter::IsValidTri(arLocation, arNavMesh, aiTri, arPointOnTri);
}
}   // namespace f4m_14248c730
