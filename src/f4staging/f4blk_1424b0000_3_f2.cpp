// src/f4staging/f4blk_1424b0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <cmath>
#include <math.h>

// @f4 0x1424b3360
namespace f4m_1424b3360 {
// A navmesh vertex: its position, 12 bytes (index * 3, then * 4 in the code).
struct BSNavmeshVertex { NiPoint3 Location; };

// A navmesh triangle: its three vertices, its three neighbours, 24 bytes (index * 3, then * 8).
struct BSNavmeshTriangle
{
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const;

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b3360
bool BSNavmesh::ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const
{
    const BSNavmeshTriangle& tri = static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTriangleIndex];
    const BSNavmeshVertex* vertices = static_cast<const BSNavmeshVertex*>(Vertices.data);
    const NiPoint3& v0 = vertices[tri.Vertices[0]].Location;
    // Q14: the first vertex's y is read before the other two are bound: the order of these reads decides
    // which values the compiler keeps in callee-saved registers (the result pointer in rbx, the vertex 1 index in r9).
    const float y0 = v0.y;
    const NiPoint3& v1 = vertices[tri.Vertices[1]].Location;
    const NiPoint3& v2 = vertices[tri.Vertices[2]].Location;

    // Twice the signed xy area of the triangle.
    float det = (v1.x - v0.x) * (v2.y - y0) - (v2.x - v0.x) * (v1.y - y0);
    if (fabsf(det) > 0.01f) {
        float invDet = 1.0f / det;
        // Differences from the location, grouped by coordinate.
        float dx1 = v1.x - arLocation.x;
        float dx2 = v2.x - arLocation.x;
        float dy1 = v1.y - arLocation.y;
        float dy2 = v2.y - arLocation.y;
        float dx0 = v0.x - arLocation.x;
        float dy0 = y0 - arLocation.y;

        // Barycentric coordinates in the xy plane: the area opposite each vertex over the triangle's area.
        float w0 = (dx1 * dy2 - dx2 * dy1) * invDet;
        float w1 = (dx2 * dy0 - dx0 * dy2) * invDet;
        float w2 = (dx0 * dy1 - dx1 * dy0) * invDet;

        arfRetZCoord = w0 * v0.z + w1 * v1.z + w2 * v2.z;
        return true;
    }
    return false;
}
}   // namespace f4m_1424b3360

// @f4 0x1424b3720
namespace f4m_1424b3720 {
// src: PDB 1.10.155
class BSNavmesh
{
public:
    void *pVtbl; // 0
    bool FindRandomPointAroundRadius(const NiPoint3 &aStartLocation, float aRadius, NiPoint3 *apRet1);
};

// src: PDB 1.10.155
struct FindTriangleForLocationFilter
{
};

// src: PDB 1.10.155
struct BSPathing
{
    void *pVtbl;                                         // 0
    FindTriangleForLocationFilter DefaultTriangleFilter; // 8
};

extern BSPathing *DAT_1458ceb18;  // src: PDB 1.10.155
extern const float DAT_145c08da0; // NiPoint3::ZERO.x, src: PDB 1.10.155
extern const float DAT_145c08da4; // NiPoint3::ZERO.y
extern const float DAT_145c08da8; // NiPoint3::ZERO.z

unsigned int FUN_141b12cf0();
float FUN_141b12e50(float aMin, float aMax);
unsigned short FUN_1424b2700(BSNavmesh *pMesh, NiPoint3 &aLocation, FindTriangleForLocationFilter &aFilter, float &arOutZDiff);
NiPoint3 *FUN_1424b3ab0(BSNavmesh *pMesh, NiPoint3 &aLocation, NiPoint3 &aTarget, float aRadius);

// src: PC_PDB_2019 0x1424b3720
bool BSNavmesh::FindRandomPointAroundRadius(const NiPoint3 &aStartLocation, float aRadius, NiPoint3 *apRet1)
{
    float arfOutZDiff;
    NiPoint3 testpoint;
    testpoint.x = DAT_145c08da0;
    testpoint.y = DAT_145c08da4;
    testpoint.z = DAT_145c08da8;
    NiPoint3 arLocation;
    bool result = false;
    unsigned int iAttempt = 0;
    while (!result)
    {
        float fOffsetX = FUN_141b12e50(-aRadius, aRadius);
        float fOffsetY = sqrtf(aRadius * aRadius - fOffsetX * fOffsetX);
        if (FUN_141b12cf0() < 0x7FFFFFFF)
            fOffsetY = fOffsetY * -1.0f;
        testpoint.x = fOffsetX;
        testpoint.y = fOffsetY;
        arLocation.x = testpoint.x + aStartLocation.x;
        arLocation.y = testpoint.y + aStartLocation.y;
        arLocation.z = testpoint.z + aStartLocation.z;
        result = FUN_1424b2700(this, arLocation, DAT_1458ceb18->DefaultTriangleFilter, arfOutZDiff) != 0xFFFF;
        if (++iAttempt < 8)
            continue;
        if (!result)
            return result;
        break;
    }
    testpoint.x = testpoint.x + aStartLocation.x;
    testpoint.y = testpoint.y + aStartLocation.y;
    testpoint.z = testpoint.z + aStartLocation.z;
    *apRet1 = *FUN_1424b3ab0(this, arLocation, testpoint, 64.0f);
    return true;
}
}   // namespace f4m_1424b3720

// @f4 0x1424b3900
namespace f4m_1424b3900 {
class NiPoint3 {
public:
    NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
    NiPoint3 operator+(const NiPoint3& a_rhs) const { return NiPoint3(x + a_rhs.x, y + a_rhs.y, z + a_rhs.z); }
    NiPoint3& operator+=(const NiPoint3& a_rhs)
    {
        x += a_rhs.x;
        y += a_rhs.y;
        z += a_rhs.z;
        return *this;
    }
    NiPoint3& operator=(const NiPoint3& a_rhs)
    {
        x = a_rhs.x;
        y = a_rhs.y;
        z = a_rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter();
};

struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float maxDeltaUp;
    float maxDeltaDown;
};

class BSPathing {
public:
    virtual ~BSPathing();
    FindTriangleForLocationFilterCheckDeltaZ defaultFilter;
};

extern BSPathing* DAT_1458ceb18;
extern const NiPoint3 DAT_145c08da0;

namespace BSRandom {
    float Float(float a_min, float a_max);
}

class BSNavmesh {
public:
    bool FindRandomPointWithinRadius(const NiPoint3& a_center, float a_radius, NiPoint3* a_result);
    unsigned short FindTriangleForLocation(const NiPoint3& a_point, FindTriangleForLocationFilter& a_filter, float& a_height) const;
    NiPoint3 MoveAwayFromEdge(const NiPoint3& a_point, float a_distance);
};

// src: PC_PDB_2019 0x1424b3900
bool BSNavmesh::FindRandomPointWithinRadius(const NiPoint3& a_center, float a_radius, NiPoint3* a_result)
{
    bool found = false;
    NiPoint3 offset = DAT_145c08da0;
    for (unsigned int attempt = 0; attempt < 8 && !found; ++attempt) {
        const float x = BSRandom::Float(-a_radius, a_radius);
        const float maxY = sqrtf(a_radius * a_radius - x * x);
        const float y = BSRandom::Float(-maxY, maxY);
        offset.x = x;
        offset.y = y;
        float height;
        found = FindTriangleForLocation(offset + a_center, DAT_1458ceb18->defaultFilter, height) != 0xffff;
    }
    if (found) {
        offset += a_center;
        *a_result = MoveAwayFromEdge(offset, 64.0f);
        return true;
    }
    return found;
}
}   // namespace f4m_1424b3900
