// src/f4staging/f4blk_1424d0000_8_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x1424d8740
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424d8740 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTArrayIterator<T> is the array's iterator type)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& arRHS) const { return pEntry != arRHS.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

// src: PC_PDB_2019 (layout: BSTArray<T, Allocator> is the allocator followed by BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(data));
    }
    BSTArrayIterator<T> end()
    {
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(data) + size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// src: reasoned (navmesh triangle: three vertex indices, flags at +0x10)
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    uint32_t extraInfo;
    uint32_t flags;
    uint32_t coverFlags;
};

// src: reasoned (a navmesh vertex is its position)
struct BSNavmeshVertex {
    NiPoint3 location;
};

// src: reasoned (only the fields this function reads: the vertex and triangle arrays)
class NavMesh {
public:
    uint8_t unk00[0x38];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> triangles;
};

class BSNavmeshMath {
public:
    static float CalculateTriangleNormalAndArea(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c, NiPoint3& normal);
};

class DynamicNavmesh {
public:
    struct NavmeshPartition {
        NiPoint3 Normal;
        NiPoint3 MinPos;
        NiPoint3 MaxPos;
    };
    void PartitionNavmeshByNormal(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                  float aMinPartitionCos, BSScrapArray<NavmeshPartition>& arOUTPartitions);
};

// Gamebryo's NiMath helpers, inlined by the game.
// @f4-second-body 0x1403132a0
inline float NiMin(float a, float b) { return a < b ? a : b; }
// @f4-second-body 0x140313290
inline float NiMax(float a, float b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1424d8740
void DynamicNavmesh::PartitionNavmeshByNormal(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                              float aMinPartitionCos, BSScrapArray<NavmeshPartition>& arOUTPartitions)
{
    NiPoint3 normal;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 1.0f;
    if (arOUTPartitions.data) {
        arOUTPartitions.Deallocate();
        arOUTPartitions.size = 0;
    }
    int triangleCount = static_cast<uint16_t>(arspNavmesh.pPtr->triangles.size);
    for (uint16_t i = 0; i < triangleCount; ++i) {
        const BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(arspNavmesh.pPtr->triangles.data)[i];
        bool excluded = (triangle.flags & 0x20) != 0;  // src: reasoned (flag bit 5 skips the triangle)
        if (excluded)
            continue;
        const NiPoint3& a = static_cast<BSNavmeshVertex*>(arspNavmesh.pPtr->vertices.data)[triangle.vertices[0]].location;
        const NiPoint3& b = static_cast<BSNavmeshVertex*>(arspNavmesh.pPtr->vertices.data)[triangle.vertices[1]].location;
        const NiPoint3& c = static_cast<BSNavmeshVertex*>(arspNavmesh.pPtr->vertices.data)[triangle.vertices[2]].location;
        BSNavmeshMath::CalculateTriangleNormalAndArea(a, b, c, normal);

        bool found = false;
        for (NavmeshPartition& partition : arOUTPartitions) {
            if (normal.x * partition.Normal.x + normal.y * partition.Normal.y + normal.z * partition.Normal.z >= aMinPartitionCos) {
                partition.MinPos.x = NiMin(partition.MinPos.x, NiMin(a.x, NiMin(b.x, c.x)));
                partition.MinPos.y = NiMin(partition.MinPos.y, NiMin(a.y, NiMin(b.y, c.y)));
                partition.MinPos.z = NiMin(partition.MinPos.z, NiMin(a.z, NiMin(b.z, c.z)));
                partition.MaxPos.x = NiMax(partition.MaxPos.x, NiMax(a.x, NiMax(b.x, c.x)));
                partition.MaxPos.y = NiMax(partition.MaxPos.y, NiMax(a.y, NiMax(b.y, c.y)));
                partition.MaxPos.z = NiMax(partition.MaxPos.z, NiMax(a.z, NiMax(b.z, c.z)));
                found = true;
                break;
            }
        }
        if (!found) {
            uint32_t index = arOUTPartitions.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOUTPartitions),
                                                              arOUTPartitions.capacity, sizeof(NavmeshPartition));
            NavmeshPartition& partition = static_cast<NavmeshPartition*>(arOUTPartitions.data)[index];
            partition.Normal = normal;
            partition.MinPos.x = NiMin(a.x, NiMin(b.x, c.x));
            partition.MinPos.y = NiMin(a.y, NiMin(b.y, c.y));
            partition.MinPos.z = NiMin(a.z, NiMin(b.z, c.z));
            partition.MaxPos.x = NiMax(a.x, NiMax(b.x, c.x));
            partition.MaxPos.y = NiMax(a.y, NiMax(b.y, c.y));
            partition.MaxPos.z = NiMax(a.z, NiMax(b.z, c.z));
        }
    }
}
}   // namespace f4m_1424d8740
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
