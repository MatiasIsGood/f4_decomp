// src/f4staging/f4blk_1424b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <DirectXMath.h>

// @f4 0x1424b1d30
namespace f4m_1424b1d30 {
extern "C" const __m128 DAT_142c49380;  // Mask for the three spatial lanes.
extern "C" const __m128 DAT_142c4a520;  // Positive infinity in every lane.

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        z -= other.z;
        y -= other.y;
        x -= other.x;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}

    NiPoint3A Cross(const NiPoint3A& other) const
    {
        const __m128 right = _mm_load_ps(&other.x);
        const __m128 left = _mm_load_ps(&x);
        const __m128 leftYZX = _mm_shuffle_ps(left, left, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 rightZXY = _mm_shuffle_ps(right, right, _MM_SHUFFLE(3, 1, 0, 2));
        const __m128 leftProduct = _mm_mul_ps(leftYZX, rightZXY);
        const __m128 leftZXY = _mm_shuffle_ps(leftYZX, leftYZX, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 rightYZX = _mm_shuffle_ps(rightZXY, rightZXY, _MM_SHUFFLE(3, 1, 0, 2));
        const __m128 cross = _mm_sub_ps(leftProduct, _mm_mul_ps(leftZXY, rightYZX));
        return NiPoint3A(_mm_and_ps(cross, DAT_142c49380));
    }

    void Unitize()
    {
        const __m128 vector = _mm_load_ps(&x);
        const __m128 length = _mm_sqrt_ps(DirectX::XMVector3Dot(vector, vector));
        const __m128 normal = _mm_div_ps(vector, length);
        const __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        const __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
        _mm_store_ps(&x, _mm_and_ps(_mm_and_ps(normal, nonzero), finite));
    }

private:
    explicit NiPoint3A(__m128 value)
    {
        _mm_store_ps(&x, value);
    }
    float w;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSNavmeshVertex : NiPoint3 {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    NiPoint3 GetNormal(uint16_t triangleIndex) const;

private:
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> triangles;
};

// src: PC_PDB_2019 0x1424b1d30
NiPoint3 BSNavmesh::GetNormal(uint16_t triangleIndex) const
{
    const BSNavmeshVertex* points = static_cast<const BSNavmeshVertex*>(vertices.data);
    const BSNavmeshTriangle* triangleData = static_cast<const BSNavmeshTriangle*>(triangles.data);
    const BSNavmeshTriangle& triangle = triangleData[triangleIndex];
    const BSNavmeshVertex& origin = points[triangle.vertices[0]];
    const NiPoint3 second = points[triangle.vertices[1]];
    const BSNavmeshVertex& third = points[triangle.vertices[2]];
    NiPoint3A firstEdge(second);
    firstEdge -= origin;
    const NiPoint3A secondEdge(third - origin);
    NiPoint3A normal = firstEdge.Cross(secondEdge);
    normal.Unitize();
    return normal;
}
}   // namespace f4m_1424b1d30

// @f4 0x1424b1e70
namespace f4m_1424b1e70 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    float x, y, z;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t traversalFlags;
    uint8_t flags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    NiPoint3 GetCircumCenter(uint16_t triangleIndex) const;

private:
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

// src: PC_PDB_2019 0x1424b1e70
NiPoint3 BSNavmesh::GetCircumCenter(uint16_t triangleIndex) const
{
    const BSNavmeshTriangle& triangle = triangles[triangleIndex];
    const NiPoint3 a = vertices[triangle.vertices[0]];
    const NiPoint3 b = vertices[triangle.vertices[1]];
    const NiPoint3 c = vertices[triangle.vertices[2]];
    const float bx = b.x - a.x;
    const float by = b.y - a.y;
    const float cx = c.x - a.x;
    const float cy = c.y - a.y;
    const float bLength = by * by + bx * bx;
    const float cLength = cy * cy + cx * cx;
    const float reciprocal = 0.5f / (cy * bx - cx * by);
    float z = c.z;
    if (a.z >= b.z && a.z >= c.z)
        z = a.z;
    else if (b.z >= c.z)
        z = b.z;
    return NiPoint3(a.x - (cLength * by - bLength * cy) * reciprocal,
        (cLength * bx - bLength * cx) * reciprocal + a.y, z);
}
}   // namespace f4m_1424b1e70
