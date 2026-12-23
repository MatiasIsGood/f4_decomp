// src/f4staging/f4blk_142550000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x14255c9c0
namespace f4m_14255c9c0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize) throw();
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize) throw();

struct ScopedMemoryContext_14255c9c0 {
    ScopedMemoryContext_14255c9c0(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }
    ~ScopedMemoryContext_14255c9c0()
    {
        DAT_146a8c9c0 = uiPrevious;
    }
    uint32_t uiPrevious;
};

template <uint32_t ITEM_SIZE>
struct Object_14255c9c0 {
    void Resize(uint32_t auiSize)
    {
        if (auiSize == 0) {
            if (allocator.data) {
                base.size = 0;
            }
        } else if (auiSize != base.size && auiSize > allocator.capacity) {
            bool success = allocator.capacity == 0
                ? FUN_141b10ff0(&allocator, auiSize, ITEM_SIZE)
                : FUN_141b11070(&allocator, auiSize, base.size, 0, 0, ITEM_SIZE);
            if (!success) {
                return;
            }
        }
        base.size = auiSize;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSNavmesh {
public:
    bool RemoveTrianglesFromGrid(unsigned short ausFirst, unsigned short ausLast) throw();  // src: PC_PDB_2019 0x1424b18a0
    void RemovePrecutsForTriangleRange(unsigned short ausFirst, unsigned short ausLast) throw();  // src: PC_PDB_2019 0x1424b7d70
    void ClearPortalSwapsForTriangleRange(unsigned short ausFirst, unsigned short ausLast) throw();  // src: PC_PDB_2019 0x1424b8b60
    void RemoveCoverFromTriangle(unsigned short ausTriangle) throw();  // src: PC_PDB_2019 0x1424ae960

    unsigned char _00[0x10];
    Object_14255c9c0<0xc> Vertices;
    Object_14255c9c0<0x18> Triangles;
    unsigned char _40[0x88 - 0x40];
    Object_14255c9c0<8> CoverArray;
};

// src: RTTI
class BSNavmeshObstacleUndoData {
public:
    unsigned char _00[0x10];
    int eState;
    unsigned char _14[0x20 - 0x14];
    int iFirstAddedVertexIndex;
    int iAddedVertexCount;
    int iFirstAddedTriangleIndex;
    int iAddedTriangleCount;
    int iFirstAddedCoverEdgeIndex;
};

// src: PC_PDB_2019 BSNavmeshObstacleCutter
class BSNavmeshObstacleCutter {
public:
    bool ResetNavmesh(BSNavmesh& arNavmesh, BSNavmeshObstacleUndoData& arUndoData, bool abUpdateState);

    void* spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
};

// src: PC_PDB_2019 0x14255c9c0
bool BSNavmeshObstacleCutter::ResetNavmesh(BSNavmesh& arNavmesh, BSNavmeshObstacleUndoData& arUndoData,
    bool abUpdateState)
{
    ScopedMemoryContext_14255c9c0 context(0x48);
    pUndoData = &arUndoData;
    if (pUndoData->iAddedTriangleCount != 0) {
        unsigned short gridFirst = static_cast<unsigned short>(pUndoData->iFirstAddedTriangleIndex);
        unsigned short gridCount = static_cast<unsigned short>(pUndoData->iAddedTriangleCount);
        arNavmesh.RemoveTrianglesFromGrid(gridFirst, gridCount - 1 + gridFirst);
    }
    unsigned short first = static_cast<unsigned short>(arUndoData.iFirstAddedTriangleIndex);
    unsigned short count = static_cast<unsigned short>(arUndoData.iAddedTriangleCount);
    count = count + first;
    unsigned short last = count - 1;
    arNavmesh.RemovePrecutsForTriangleRange(first, last);
    arNavmesh.ClearPortalSwapsForTriangleRange(first, last);
    int end = count;
    for (unsigned short i = first; i < end; ++i) {
        arNavmesh.RemoveCoverFromTriangle(i);
    }
    arNavmesh.CoverArray.Resize(pUndoData->iFirstAddedCoverEdgeIndex);
    arNavmesh.Vertices.Resize(pUndoData->iFirstAddedVertexIndex);
    arNavmesh.Triangles.Resize(pUndoData->iFirstAddedTriangleIndex);
    if (abUpdateState) {
        pUndoData->eState = 3;
    }
    return true;
}
}   // namespace f4m_14255c9c0

// @f4 0x14255ced0
namespace f4m_14255ced0 {
extern const __m128 DAT_142c48f30;
extern const float DAT_142c4b198;
extern const float DAT_142c48d60;

struct Object_14255ced0 {
    float x;                    
    float y;                    
    float z;                    

    float Dot(const Object_14255ced0& other) const {
        return y * other.y + x * other.x + z * other.z;
    }

    Object_14255ced0 operator-(const Object_14255ced0& other) const {
        Object_14255ced0 delta;
        delta.x = x - other.x;
        delta.y = y - other.y;
        delta.z = z - other.z;
        return delta;
    }
};

struct Plane_14255ced0 {
    Object_14255ced0 normal;    
    float distance;             
};

struct Segment_14255ced0 {
    Object_14255ced0 start;     
    Object_14255ced0 end;       
};

bool FUN_14255ced0(const Plane_14255ced0* plane, const Segment_14255ced0* segment, Object_14255ced0& result)
{
    Object_14255ced0 delta = segment->end - segment->start;
    float distA = plane->normal.Dot(segment->start);
    float distB = plane->normal.Dot(segment->end);

    if ((!(distA >= plane->distance) && distB > plane->distance) ||
        (!(distB >= plane->distance) && distA > plane->distance))
    {
        float denominator = plane->normal.x * delta.x
                          + plane->normal.y * delta.y
                          + plane->normal.z * delta.z;
        float absDenominator = _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(denominator), DAT_142c48f30));

        if (absDenominator > DAT_142c4b198)
        {
            float t = (plane->distance - distA) / denominator;

            if (t >= 0.0f && !(t > DAT_142c48d60))
            {
                result.x = t * delta.x + segment->start.x;
                result.y = t * delta.y + segment->start.y;
                result.z = t * delta.z + segment->start.z;
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_14255ced0
