// src/f4staging/f4blk_142520000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1425266f0
namespace f4m_1425266f0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& point) {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }

    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const {
        NiPoint3 difference;
        difference.x = x - point.x;
        difference.y = y - point.y;
        difference.z = z - point.z;
        return difference;
    }

    NiPoint3 operator*(float scale) const {
        NiPoint3 product;
        product.x = x * scale;
        product.y = y * scale;
        product.z = z * scale;
        return product;
    }

    float SqrLength() const { return x * x + y * y + z * z; }

    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class ScrapHeap;

extern void FUN_141b10d00(BSTArrayBase* array);
extern void FUN_141b10fc0(BSTArrayBase* array);

template <class T>
class BSScrapArray {
public:
    BSScrapArray() {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&array);
    }

    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            array.size = 0;
        }
        FUN_141b10fc0(&array);
    }

    unsigned int GetSize() const { return array.size; }
    const T& operator[](unsigned int index) const { return static_cast<T*>(allocator.data)[index]; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase array;
};

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& point, const BSNavmeshInfo* meshInfo, unsigned short triangleIndex);
    BSPathingLocation(const BSPathingLocation& location);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& location);

    bool GetNavMeshInfos(BSScrapArray<const BSNavmeshInfo*>& meshInfos) const;

    NiPoint3 position;
    const BSNavmeshInfo* navMeshInfo;
    void* navMeshInfos;
    BSPathingCell* cell;
    unsigned short triangleIndex;
    unsigned short flags;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSNavmesh*& mesh) const;
};

struct BSNavmeshVertex : NiPoint3 {};

struct BSNavmeshTriangle {
    unsigned short vertexIndices[3];
    unsigned short adjacentTriangleIndices[3];
    uint32_t flags;
    uint64_t extra;
};

struct BSNavmeshEdgeVertices {
    const BSNavmeshVertex* first;
    const BSNavmeshVertex* second;
};

class BSNavmesh {
public:
    bool FindClosestOpenEdgeForLocation(const NiPoint3& point, float radius, unsigned short* triangleIndex,
                                        int* edgeIndex, bool searchBelow);
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short triangleIndex, int edgeIndex);

    NiPoint3 GetTriangleCenter(unsigned short triangleIndex) const {
        const BSNavmeshTriangle& triangle = triangles[triangleIndex];
        NiPoint3 center = vertices[triangle.vertexIndices[0]];
        center += vertices[triangle.vertexIndices[1]];
        center += vertices[triangle.vertexIndices[2]];
        center *= 0.333333f;
        return center;
    }

private:
    char base[0x10];
    BSNavmeshVertex* vertices;
    char vertexArrayState[0x10];
    BSNavmeshTriangle* triangles;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint3& start, const NiPoint3& end, const NiPoint3& edgeStart,
                                   const NiPoint3& edgeEnd, NiPoint3* intersection);
};

class IPathBuilderTracker {
public:
    void MessageWithPathingLocation(const BSPathingLocation& location, const char* message, ...);
};

extern void FUN_1425204f0(IPathBuilderTracker* tracker, const char* message, ...);

class NullPathBuilderTracker : public IPathBuilderTracker {};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BSPathingRequest {
public:
    IPathBuilderTracker& GetPathBuilderTracker() const;

    char requestState[0x8c];
    float openEdgeSearchRadius;
};

class BSPathBuilder {
private:
    bool FindClosestOpenEdge(BSPathingLocation location, BSPathingLocation& result, bool searchBelow);

    IPathBuilderTracker& GetPathBuilderTracker() const {
        return request ? request->GetPathBuilderTracker() : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

    char builderState[0x38];
    BSPathingRequest* request;
};

// src: PC_PDB_2019 0x1425266f0
bool BSPathBuilder::FindClosestOpenEdge(BSPathingLocation location, BSPathingLocation& result, bool searchBelow) {
    GetPathBuilderTracker().MessageWithPathingLocation(location, "Finding the closest open edge to Location ");

    NiPoint3 closestPoint = DAT_145c08da0;
    float closestDistanceSquared = FLT_MAX;
    int closestMeshIndex = -1;
    unsigned short closestTriangleIndex = 0xffff;
    BSScrapArray<const BSNavmeshInfo*> meshInfos;
    location.GetNavMeshInfos(meshInfos);

    const unsigned int meshCount = meshInfos.GetSize();
    for (unsigned int meshIndex = 0; meshIndex < meshCount; meshIndex++) {
        BSNavmesh* mesh = nullptr;
        unsigned short triangleIndex;
        int edgeIndex;
        if (!meshInfos[meshIndex]->GetNavMesh(mesh) ||
            !mesh->FindClosestOpenEdgeForLocation(location.position, request->openEdgeSearchRadius,
                                                  &triangleIndex, &edgeIndex, searchBelow)) {
            continue;
        }

        const BSNavmeshEdgeVertices edge = mesh->GetEdgeVertices(triangleIndex, edgeIndex);
        const NiPoint3 center = mesh->GetTriangleCenter(triangleIndex);
        NiPoint3 point = center;
        if (BSNavmeshMath::Find2DIntersection(location.position, center, *edge.first, *edge.second, &point)) {
            point += (center - point) * 0.1f;
        }

        const float distanceSquared = (point - location.position).SqrLength();
        if (distanceSquared >= closestDistanceSquared) {
            continue;
        }
        closestTriangleIndex = triangleIndex;
        closestPoint = point;
        closestDistanceSquared = distanceSquared;
        closestMeshIndex = static_cast<int>(meshIndex);
    }

    if (closestMeshIndex == -1) {
        FUN_1425204f0(&GetPathBuilderTracker(), "Could not find any open edges nearby");
        return false;
    }

    result = BSPathingLocation(closestPoint, meshInfos[static_cast<unsigned int>(closestMeshIndex)], closestTriangleIndex);
    GetPathBuilderTracker().MessageWithPathingLocation(result, "Closest open edge is at ");
    return true;
}
}   // namespace f4m_1425266f0
