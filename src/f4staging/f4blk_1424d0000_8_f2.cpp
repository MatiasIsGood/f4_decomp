// src/f4staging/f4blk_1424d0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424d8b40
namespace f4m_1424d8b40 {
template <class T> inline T NiMin(T a, T b) { return a < b ? a : b; }
template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }

struct NavMeshVertex
{
    NiPoint3 Location;
};

class NavMesh
{
public:
    NavMeshVertex* VerticesBegin() { return uiNumVertices == 0 ? 0 : pVertices; }
    NavMeshVertex* VerticesEnd() { return uiNumVertices == 0 ? 0 : pVertices + uiNumVertices; }

    char pad00[0x38];
    NavMeshVertex* pVertices;           // 0x38 (BSTArray<NavMeshVertex> data)
    char pad40[0x48 - 0x40];
    uint32_t uiNumVertices;             // 0x48 (BSTArray<NavMeshVertex> size)
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RC>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class DynamicNavmesh
{
private:
    bool UpdateNavmeshZBoundsForXYRange(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                        NiPoint3& arINOUTMinBounds, NiPoint3& arINOUTMaxBounds);
};

// src: PC_PDB_2019 0x1424d8b40
bool DynamicNavmesh::UpdateNavmeshZBoundsForXYRange(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                                    NiPoint3& arINOUTMinBounds, NiPoint3& arINOUTMaxBounds)
{
    bool bFound = false;
    NavMesh* pNavmesh = arspNavmesh.pPtr;
    arINOUTMinBounds.z = 3.402823466e+38f;
    arINOUTMaxBounds.z = -3.402823466e+38f;
    NavMeshVertex* pIter = pNavmesh->VerticesBegin();
    NavMeshVertex* pEnd = pNavmesh->VerticesEnd();
    for (; pIter != pEnd; ++pIter)
    {
        if (!(pIter->Location.x >= arINOUTMinBounds.x) || pIter->Location.x > arINOUTMaxBounds.x
            || !(pIter->Location.y >= arINOUTMinBounds.y) || pIter->Location.y > arINOUTMaxBounds.y)
            continue;
        arINOUTMinBounds.z = NiMin(arINOUTMinBounds.z, pIter->Location.z);
        arINOUTMaxBounds.z = NiMax(arINOUTMinBounds.z, pIter->Location.z);
        bFound = true;
    }
    return bFound;
}
}   // namespace f4m_1424d8b40
