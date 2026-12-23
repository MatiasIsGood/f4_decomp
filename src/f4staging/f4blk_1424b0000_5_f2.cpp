// src/f4staging/f4blk_1424b0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1424b5aa0
namespace f4m_1424b5aa0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3& operator+=(const NiPoint3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    NiPoint3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator+(const NiPoint3A& p) const { return _mm_add_ps(*this, p); }
    NiPoint3A operator-(const NiPoint3A& p) const { return _mm_sub_ps(*this, p); }
};

template <class T>
class NiPointer {
public:
    T* object;
    T* operator->() const { return object; }
};

class NiMatrix3 {
public:
    float entry[3][4];
    NiPoint3 operator*(const NiPoint3& v) const
    {
        float x = entry[0][0] * v.x + entry[0][1] * v.y + entry[0][2] * v.z;
        float y = entry[1][0] * v.x + entry[1][1] * v.y + entry[1][2] * v.z;
        float z = entry[2][0] * v.x + entry[2][1] * v.y + entry[2][2] * v.z;
        return NiPoint3(x, y, z);
    }
    NiPoint3A Inverse(const NiPoint3& v) const
    {
        return NiPoint3A(v.x * entry[0][0] + v.y * entry[1][0] + v.z * entry[2][0],
                         v.x * entry[0][1] + v.y * entry[1][1] + v.z * entry[2][1],
                         v.x * entry[0][2] + v.y * entry[1][2] + v.z * entry[2][2]);
    }
};

class BSNavmeshObstacleData {
public:
    char pad0[0x20];
    NiPoint3A position;
    char pad1[0x40];
    NiMatrix3 rotation;
    char pad2[0x20];
    NiPoint3A localMin;
    NiPoint3A localMax;
    NiPoint3A worldMin;
    NiPoint3A worldMax;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    float height;
    uint32_t triangleFlags;
    char traversalFlags;
    bool IsDeleted() const { return (triangleFlags >> 5) & 1; }
};

struct FindTriangleForLocationFilter {
    const void** methods;
    float epsilon;
    float range;
};

class BSPathing;
class BSNavmeshMath;

class BSNavmesh {
public:
    NiPoint3 GetTriangleCenter(uint16_t ausTriangleIndex) const
    {
        const BSNavmeshTriangle& t = Triangles[ausTriangleIndex];
        NiPoint3 centroid = Vertices[t.vertices[0]];
        centroid += Vertices[t.vertices[1]];
        centroid += Vertices[t.vertices[2]];
        centroid *= 0.333333f;
        return centroid;
    }
    bool IsTriangleOverlapped(uint16_t ausTriangleIndex, const NiPointer<BSNavmeshObstacleData>& arpObstacle, const NiPoint3& afFudge);

    char pad0[0x10];
    NiPoint3* Vertices;
    char pad1[0x10];
    BSNavmeshTriangle* Triangles;
};

extern bool FUN_14248f400(BSPathing const *self, class NiPoint3 const & bound1Min, class NiPoint3 const & bound1Max, class NiPoint3 const & bound2Min, class NiPoint3 const & bound2Max);
extern bool FUN_1424fb250(class NiPoint3 const & aPoint, NiPointer<BSNavmeshObstacleData> const & aBox, float afMaxHeightFromPointToBoxBottom, float afMaxHeightFromBoxTopToPoint);
extern bool FUN_1424b31b0(BSNavmesh const *self, unsigned short asTriangleIndex, class NiPoint3 const & arLocation, struct FindTriangleForLocationFilter & arFilter, float & arfRetZDiff);
extern bool FUN_1424c7680(class NiPoint3 const & arSegmentAStart, class NiPoint3 const & arSegmentAEnd, class NiPoint3 const & arSegmentBStart, class NiPoint3 const & arSegmentBEnd, class NiPoint3 * apOutIntersection);

extern BSPathing* DAT_1458ceb18;
extern float DAT_142c4cfe4;
static const float kObstacleTop = 16.0f;
extern float DAT_142c4b1bc;
extern const void* DAT_142c49170[];
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x1424b5aa0
bool BSNavmesh::IsTriangleOverlapped(uint16_t ausTriangleIndex, const NiPointer<BSNavmeshObstacleData>& arpObstacle, const NiPoint3& afFudge)
{
    bool bOverlapped = false;
    NiPoint3 cornersLocalSpace[4];
    cornersLocalSpace[0] = NiPoint3(arpObstacle->localMin.x - afFudge.x, arpObstacle->localMin.y - afFudge.y, arpObstacle->localMin.z);
    cornersLocalSpace[1] = NiPoint3(arpObstacle->localMin.x - afFudge.x, afFudge.y + arpObstacle->localMax.y, arpObstacle->localMin.z);
    cornersLocalSpace[2] = NiPoint3(afFudge.x + arpObstacle->localMax.x, afFudge.y + arpObstacle->localMax.y, arpObstacle->localMin.z);
    cornersLocalSpace[3] = NiPoint3(afFudge.x + arpObstacle->localMax.x, arpObstacle->localMin.y - afFudge.y, arpObstacle->localMin.z);

    for (int k = 0; k < 4; ++k)
        bOverlapped &= (k < ausTriangleIndex);
    const BSNavmeshTriangle* tri = &Triangles[ausTriangleIndex];
    if (!tri || tri->IsDeleted())
        return bOverlapped;
    {
        NiPoint3 wtriMin(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 wtriMax(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        for (int i = 0; i < 3; ++i) {
            const NiPoint3& v = Vertices[tri->vertices[i]];
            if (wtriMin.x >= v.x) wtriMin.x = v.x;
            if (wtriMin.y >= v.y) wtriMin.y = v.y;
            if (wtriMin.z >= v.z) wtriMin.z = v.z;
            if (wtriMax.x <= v.x) wtriMax.x = v.x;
            if (wtriMax.y <= v.y) wtriMax.y = v.y;
            if (wtriMax.z <= v.z) wtriMax.z = v.z;
        }
        wtriMin.z += -16.0f;
        wtriMax.z += DAT_142c4cfe4;

        bool aabb;
        {
            NiPoint3A fa(afFudge);
            NiPoint3A fb(afFudge);
            aabb = FUN_14248f400(DAT_1458ceb18, arpObstacle->worldMin - fa, arpObstacle->worldMax + fb, wtriMin, wtriMax);
        }
        if (aabb) {
            FindTriangleForLocationFilter filter;
            filter.methods = DAT_142c49170;
            filter.epsilon = 128.0f;
            filter.range = 16.0f;
            float fdontCare;
            if (FUN_1424fb250(GetTriangleCenter(ausTriangleIndex), arpObstacle, 128.0f, 16.0f))
                return true;
            if (FUN_1424b31b0(this, ausTriangleIndex, arpObstacle->position, filter, fdontCare))
                return true;

            for (unsigned i = 0; i < 3 && !bOverlapped; ++i) {
                unsigned next = i + 1;
                if (next == 3)
                    next = 0;
                NiPoint3 vert1 = arpObstacle->rotation * (Vertices[tri->vertices[i]] - arpObstacle->position);
                NiPoint3 vert2 = arpObstacle->rotation * (Vertices[tri->vertices[next]] - arpObstacle->position);
                for (unsigned j = 0; j < 4 && !bOverlapped; ++j) {
                    unsigned jn = (j + 1 == 4) ? 0 : j + 1;
                    NiPoint3 intersectionPoint = DAT_145c08da0;
                    if (FUN_1424c7680(vert1, vert2, cornersLocalSpace[j], cornersLocalSpace[jn], &intersectionPoint)) {
                        NiPoint3A w = arpObstacle->position + arpObstacle->rotation.Inverse(intersectionPoint);
                        bOverlapped = !(w.z < arpObstacle->worldMin.z - DAT_142c4cfe4 - afFudge.z)
                                   && !(w.z > arpObstacle->worldMax.z + kObstacleTop + afFudge.z);
                    }
                }
            }
        }
    }
    return bOverlapped;
}
}   // namespace f4m_1424b5aa0
