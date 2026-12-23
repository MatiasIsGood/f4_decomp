// src/f4staging/f4blk_1424b0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>

// @f4 0x1424b2700
namespace f4m_1424b2700 {
class NiPoint3;
struct FindTriangleForLocationFilter;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

struct BSNavmeshGrid {
    void GetTriangleData(const NiPoint3& location, const BSTArray<unsigned short>*& triangles) const;
};

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short neighbors[3];
    enum Flags : unsigned int {
        Disabled = 1
    };

    bool IsDisabled() const
    {
        return (flags & Disabled) != 0;
    }

    float planeData;
    unsigned int edgeFlags : 5;
    Flags flags : 27;
    unsigned char traversalData;
};

class BSNavmesh {
public:
    unsigned short FindTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const;
    bool IsPointInsideTriangle(unsigned short triangle, const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const;

private:
    unsigned char meshData[0x28];
    BSTArray<BSNavmeshTriangle> triangles;
    unsigned char pathingData[0x90];
    BSNavmeshGrid grid;
};

// src: reasoned name, confirmed by the registered symbol
unsigned short BSNavmesh::FindTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const
{
    const unsigned short invalidTriangle = 0xffff;
    unsigned short closestTriangle = invalidTriangle;
    float closestDistance = FLT_MAX;
    const BSTArray<unsigned short>* candidates = 0;
    grid.GetTriangleData(location, candidates);
    if (candidates) {
        const unsigned candidateCount = candidates->size;
        bool found = false;
        for (unsigned index = 0; index < candidateCount; ++index) {
            if (found) {
                break;
            }
            const unsigned short triangle = (*candidates)[index];
            float triangleDistance;
            const BSNavmeshTriangle& candidate = triangles[triangle];
            if (candidate.IsDisabled()) {
                continue;
            }
            if (IsPointInsideTriangle(triangle, location, filter, triangleDistance)) {
                triangleDistance = fabsf(triangleDistance);
                if (triangleDistance < closestDistance) {
                    closestTriangle = triangle;
                    closestDistance = triangleDistance;
                    found = triangleDistance < 1.0f;
                }
            }
        }
        if (closestTriangle != invalidTriangle) {
            distance = closestDistance;
        }
    }
    return closestTriangle;
}
}   // namespace f4m_1424b2700

// @f4 0x1424b28d0
namespace f4m_1424b28d0 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator+=(const NiPoint3& point)
    {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float SqrLength() const { return x * x + y * y + z * z; }

    float x;
    float y;
    float z;
};

class BSNavmesh;

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter();
    virtual bool operator()(const NiPoint3& location, const BSNavmesh& mesh, unsigned short triangle, const NiPoint3& closestPoint);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

struct BSNavmeshGrid {
    void GetTriangleData(const NiPoint3& location, const BSTArray<unsigned short>*& triangles) const;
};

class BSNavmeshVertex : public NiPoint3 {};

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short neighbors[3];

    enum Flags : unsigned int {
        Disabled = 1
    };

    bool IsDisabled() const { return (flags & Disabled) != 0; }

    float planeData;
    unsigned int edgeFlags : 5;
    Flags flags : 27;
    unsigned char traversalData;
};

class BSNavmesh {
public:
    bool FindClosestTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, unsigned short& outTriangle,
                                        bool& outInside, float* outZDiff) const;
    bool IsPointInsideTriangle(unsigned short triangle, const NiPoint3& location, FindTriangleForLocationFilter& filter,
                               float& outZDiff) const;

private:
    unsigned char refCountedBase[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned char extraPathingData[0x90];
    BSNavmeshGrid MeshGrid;
};

// src: reasoned name, confirmed by the registered symbol
bool BSNavmesh::FindClosestTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter,
                                               unsigned short& outTriangle, bool& outInside, float* outZDiff) const
{
    const unsigned short invalidTriangle = 0xffff;
    unsigned short closestTriangle = invalidTriangle;
    float closestDistance = FLT_MAX;
    float closestZDiff = FLT_MAX;
    const BSTArray<unsigned short>* candidates = 0;
    MeshGrid.GetTriangleData(location, candidates);
    if (candidates && candidates->size) {
        bool inside = false;
        const unsigned short candidateCount = static_cast<unsigned short>(candidates->size);
        bool closeEnough = false;
        for (unsigned short index = 0; index < candidateCount; ++index) {
            if (closeEnough) {
                break;
            }
            const unsigned short triangleIndex = (*candidates)[index];
            if (Triangles[triangleIndex].IsDisabled()) {
                continue;
            }
            float zDiff;
            if (IsPointInsideTriangle(triangleIndex, location, filter, zDiff)) {
                inside = true;
                zDiff = fabsf(zDiff);
                if (zDiff < closestZDiff) {
                    closestTriangle = triangleIndex;
                    closestZDiff = zDiff;
                    if (zDiff < 1.0f) {
                        closeEnough = true;
                    }
                }
                continue;
            }
            if (inside) {
                continue;
            }
            const BSNavmeshTriangle& triangle = Triangles[triangleIndex];
            NiPoint3 center(Vertices[triangle.vertices[0]]);
            center += Vertices[triangle.vertices[1]];
            center += Vertices[triangle.vertices[2]];
            center *= 0.333333f;
            const float distance = (center - location).SqrLength();
            if (distance < closestDistance && filter(location, *this, triangleIndex, center)) {
                closestTriangle = triangleIndex;
                closestDistance = distance;
            }
        }
        if (closestTriangle != invalidTriangle) {
            outTriangle = closestTriangle;
            outInside = inside;
        }
    } else {
        const unsigned short triangleCount = static_cast<unsigned short>(Triangles.size);
        for (unsigned short triangleIndex = 0; triangleIndex < triangleCount; ++triangleIndex) {
            const BSNavmeshTriangle& triangle = Triangles[triangleIndex];
            NiPoint3 center(Vertices[triangle.vertices[0]]);
            center += Vertices[triangle.vertices[1]];
            center += Vertices[triangle.vertices[2]];
            center *= 0.333333f;
            const float distance = (center - location).SqrLength();
            if (distance < closestDistance && filter(location, *this, triangleIndex, center)) {
                closestTriangle = triangleIndex;
                closestDistance = distance;
            }
        }
        if (closestTriangle != invalidTriangle) {
            outTriangle = closestTriangle;
            outInside = false;
        }
    }
    if (outZDiff) {
        *outZDiff = closestZDiff;
    }
    return closestTriangle != invalidTriangle;
}
}   // namespace f4m_1424b28d0
