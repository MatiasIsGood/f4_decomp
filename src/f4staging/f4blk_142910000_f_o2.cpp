// src/f4staging/f4blk_142910000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x14291f1d0
namespace f4m_14291f1d0 {
// src: UmbraAABB_ComputeOutcode symbol.
struct UmbraVec3
{
    float coordinates[3];

    UmbraVec3(float x, float y, float z)
    {
        coordinates[0] = x;
        coordinates[1] = y;
        coordinates[2] = z;
    }

    UmbraVec3 operator-(const UmbraVec3& other) const
    {
        return UmbraVec3(coordinates[0] - other.coordinates[0],
                         coordinates[1] - other.coordinates[1],
                         coordinates[2] - other.coordinates[2]);
    }

    float operator[](int axis) const
    {
        return coordinates[axis];
    }
};

// src: UmbraAABB_ComputeOutcode symbol.
struct UmbraAABB
{
    UmbraVec3 minimum;
    UmbraVec3 maximum;
};

// src: reasoned from the center and radius of the sphere.
struct UmbraSphere
{
    UmbraVec3 center;
    float radius;

    bool OverlapsDisplacementRange(const UmbraVec3& minDelta, const UmbraVec3& maxDelta,
                                   float& distanceSquared) const;
};

// src: reasoned from the sphere and axis-aligned box intersection test.
bool FUN_14291f1d0(const UmbraAABB& box, const UmbraSphere& sphere)
{
    // Q14: Initialize the accumulator before constructing the two displacement vectors.
    float distanceSquared = 0.0f;
    const UmbraVec3 minDelta = sphere.center - box.minimum;
    const UmbraVec3 maxDelta = sphere.center - box.maximum;

    return sphere.OverlapsDisplacementRange(minDelta, maxDelta, distanceSquared);
}

// src: reasoned from the checks against the sphere radius in box-centered intervals.
inline bool UmbraSphere::OverlapsDisplacementRange(const UmbraVec3& minDelta, const UmbraVec3& maxDelta,
                                                   float& distanceSquared) const
{
    for (int axis = 0; axis < 3; ++axis) {
        if (minDelta[axis] < 0.0f) {
            if (minDelta[axis] < -radius)
                return false;
            distanceSquared += minDelta[axis] * minDelta[axis];
        } else if (maxDelta[axis] > 0.0f) {
            if (maxDelta[axis] > radius)
                return false;
            distanceSquared += maxDelta[axis] * maxDelta[axis];
        }
    }

    return distanceSquared <= radius * radius;
}
}   // namespace f4m_14291f1d0

// @f4 0x14291f2b0
namespace f4m_14291f2b0 {
namespace Umbra {

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Triangle
{
    Vector3 v[3];
};

}

static inline float dot(const Umbra::Vector4& p, const Umbra::Vector3& v)
{
    return p.x * v.x + p.y * v.y + p.z * v.z + p.w;
}

static inline uint32_t fsign(float f)
{
    return ~(*reinterpret_cast<uint32_t*>(&f) >> 31);
}

// src: PC_PDB_2019 0x14291f2b0
bool FUN_14291f2b0(const Umbra::Vector4& plane, const Umbra::Triangle& triangle)
{
    const Umbra::Vector3& v0 = triangle.v[0];
    const Umbra::Vector3& v1 = triangle.v[1];
    const Umbra::Vector3& v2 = triangle.v[2];
    float dist0 = dot(plane, v0);
    float dist1 = dot(plane, v1);
    if ((fsign(dist0) ^ fsign(dist1)) & 1)
        return true;
    float dist2 = dot(plane, v2);
    uint8_t s0 = static_cast<uint8_t>(fsign(dist0));
    uint8_t s2 = static_cast<uint8_t>(fsign(dist2));
    uint8_t result = static_cast<uint8_t>((s0 ^ s2) & 1);
    if (result)
        return true;
    return false;
}
}   // namespace f4m_14291f2b0

// @f4 0x14291f3a0
namespace f4m_14291f3a0 {
// Plane / AABB straddle test (Umbra-style math helpers).

inline uint32_t floatBitPattern(float f) { return *(uint32_t*)&f; }
inline uint32_t isPositiveBit(float f) { return ~(floatBitPattern(f) >> 31) & 1; }

struct Vector3_14291f3a0 {
    Vector3_14291f3a0() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3_14291f3a0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }
    float x, y, z;
};

struct Vector4_14291f3a0 {
    float x, y, z, w;
};

struct AABB_14291f3a0 {
    Vector3_14291f3a0 mn;
    Vector3_14291f3a0 mx;
};

inline float dot(const Vector3_14291f3a0& a, const Vector3_14291f3a0& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

bool FUN_14291f3a0(const Vector4_14291f3a0& plane, const AABB_14291f3a0& box)
{
    Vector3_14291f3a0 vNegative;
    Vector3_14291f3a0 vPositive;
    Vector3_14291f3a0 n(plane.x, plane.y, plane.z);
    for (int i = 0; i < 3; i++) {
        if (!(floatBitPattern(n[i]) & 0x80000000)) {
            vNegative[i] = box.mn[i];
            vPositive[i] = box.mx[i];
        } else {
            vPositive[i] = box.mn[i];
            vNegative[i] = box.mx[i];
        }
    }
    float dNegative = dot(vNegative, n) + plane.w;
    float dPositive = dot(vPositive, n) + plane.w;
    return (isPositiveBit(dNegative) ^ isPositiveBit(dPositive)) != 0;
}
}   // namespace f4m_14291f3a0

// @f4 0x14291f520
namespace f4m_14291f520 {
// Target: FUN_14291f520 (235 bytes)
// Signed volume (scalar triple product) of points a,b,c relative to d.
struct V { float x, y, z;
  V operator-(const V& o) const { V r; r.x = x - o.x; r.y = y - o.y; r.z = z - o.z; return r; }
};
float FUN_14291f520(const V& a, const V& b, const V& c, const V& d)
{
    V A = a - d, B = b - d, C = c - d;
    return A.x * (B.y * C.z - B.z * C.y) + B.x * (C.y * A.z - C.z * A.y) + C.x * (A.y * B.z - A.z * B.y);
}
}   // namespace f4m_14291f520

// @f4 0x14291f610
namespace f4m_14291f610 {
// Reasoned layouts: three floats; a box as its min and max corners.
struct Vec3 {
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    float x, y, z;
};

struct Box {
    Vec3 kMin;  // 00
    Vec3 kMax;  // 0C
};

// The box corners nearest to and farthest along a direction.
struct BoxExtremes {
    BoxExtremes(const Vec3& arNear, const Vec3& arFar) : kNear(arNear), kFar(arFar) {}

    Vec3 kNear;  // 00
    Vec3 kFar;   // 0C
};

// src: PC_PDB_2019 0x14291f610 (no symbol): for each axis, the corner component the direction points away from
// (near) and towards (far); a negative direction component is detected from its sign bit.
BoxExtremes FUN_14291f610(const Box& arBox, const Vec3& arDir)
{
    Vec3 kNear;
    Vec3 kFar;
    for (int i = 0; i < 3; ++i) {
        float fComponent = arDir[i];
        if ((*reinterpret_cast<unsigned int*>(&fComponent) & 0x80000000) == 0) {
            kNear[i] = arBox.kMin[i];
            kFar[i] = arBox.kMax[i];
        } else {
            kFar[i] = arBox.kMin[i];
            kNear[i] = arBox.kMax[i];
        }
    }
    return BoxExtremes(kNear, kFar);
}
}   // namespace f4m_14291f610

// @f4 0x14291f7f0
namespace f4m_14291f7f0 {
extern const __m128 DAT_146733820; // the listing's per-sample offset vector, bound by address

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d) {
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

// src: unnamed (no pdb.json); the 4x4 tile edge-sample block of the rasterizer family (submitted/0x142921bb0 inlines
// the same block): four edges, four rows, one 16-bit coverage mask
unsigned FUN_14291f7f0(const __m128 &position, const __m128 &slopeX, const __m128 &slopeY) {
    const __m128 aBase = _mm_shuffle_ps(position, position, 0x00);
    const __m128 aX = _mm_shuffle_ps(slopeX, slopeX, 0x00);
    const __m128 aY = _mm_shuffle_ps(slopeY, slopeY, 0x00);
    const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
    const __m128 a1 = _mm_add_ps(a, aY);
    const __m128 a2 = _mm_add_ps(a1, aY);
    const __m128 a3 = _mm_add_ps(a2, aY);
    const __m128 bBase = _mm_shuffle_ps(position, position, 0x55);
    const __m128 bX = _mm_shuffle_ps(slopeX, slopeX, 0x55);
    const __m128 bY = _mm_shuffle_ps(slopeY, slopeY, 0x55);
    const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
    const __m128 b1 = _mm_add_ps(b, bY);
    const __m128 b2 = _mm_add_ps(b1, bY);
    const __m128 b3 = _mm_add_ps(b2, bY);
    const __m128 cBase = _mm_shuffle_ps(position, position, 0xaa);
    const __m128 cX = _mm_shuffle_ps(slopeX, slopeX, 0xaa);
    const __m128 cY = _mm_shuffle_ps(slopeY, slopeY, 0xaa);
    const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
    const __m128 c1 = _mm_add_ps(c, cY);
    const __m128 c2 = _mm_add_ps(c1, cY);
    const __m128 c3 = _mm_add_ps(c2, cY);
    const __m128 dBase = _mm_shuffle_ps(position, position, 0xff);
    const __m128 dX = _mm_shuffle_ps(slopeX, slopeX, 0xff);
    const __m128 dY = _mm_shuffle_ps(slopeY, slopeY, 0xff);
    const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
    const __m128 d1 = _mm_add_ps(d, dY);
    const __m128 d2 = _mm_add_ps(d1, dY);
    const __m128 d3 = _mm_add_ps(d2, dY);
    const unsigned row0 = coveredRow(a, b, c, d);
    const unsigned row1 = coveredRow(a1, b1, c1, d1);
    const unsigned row2 = coveredRow(a2, b2, c2, d2);
    const unsigned row3 = coveredRow(a3, b3, c3, d3);
    return ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
}
}   // namespace f4m_14291f7f0

// @f4 0x14291fa60
namespace f4m_14291fa60 {
typedef struct {
    void* p0;
    void* p8;
    __m128 v10;
    __m128 v20;
    __m128 v30;
    __m128 v40;
    int v50;
    int v54;
    int v58;
    int v5c;
    int v60;
} Result;

typedef struct {
    unsigned char c0;
    unsigned char c1;
    unsigned char c2;
    unsigned char pad[5];
    void* base;
} Coord;

// src: reasoned
Result* FUN_14291fa60(Result* out, int base, int x, int y, int z,
                      __m128 const* p1, __m128 const* p2, __m128 const* p3,
                      Coord const* a, Coord const* b)
{
    out->v20 = *p1;
    out->v10 = *p1;
    int dy = y - base;
    out->v30 = *p2;
    out->v40 = *p3;
    out->v50 = dy;

    int c = (x - a->c1) * (a->c2 - a->c0) - a->c0;
    int idx = base + c * 2;
    out->p0 = (char*)a->base + (long long)idx * 2;

    c = (x - b->c1) * (b->c2 - b->c0) - b->c0;
    idx = base + c * 2;
    out->p8 = (char*)b->base + (long long)idx * 2;

    out->v58 = (a->c2 - a->c0) * 2 - dy + 1;
    out->v5c = (b->c2 - b->c0) * 2 - dy + 1;
    out->v60 = (z - x) * dy;
    out->v50 = dy - 1;
    out->v54 = dy - 1;
    int t = out->v50; out->v50 = out->v54; out->v54 = t;
    return out;
}
}   // namespace f4m_14291fa60

// @f4 0x14291fb60
namespace f4m_14291fb60 {
struct Object_14291fb60 {
    char data[0x80];
    int32_t index;     // 80
    uint32_t count;    // 84
    uint32_t capacity; // 88
};

// Clears the object with no index and a capacity of 1024.
Object_14291fb60* FUN_14291fb60(Object_14291fb60* object)
{
    memset(object, 0, 0x84);
    object->index = -1;
    object->count = 0;
    object->capacity = 0x400;
    return object;
}
}   // namespace f4m_14291fb60

// @f4 0x14291fc10
namespace f4m_14291fc10 {
extern const __m128 DAT_1467337e0;
extern const __m128 DAT_1467337f0;

struct TileRange
{
    TileRange(int minX, int minY, int maxX, int maxY,
              const __m128& origin, const __m128& axisX, const __m128& axisY);

    __m128 vUnknown00;  // meaning unknown
    __m128 vUnknown10;  // meaning unknown
    __m128 vUnknown20;  // meaning unknown
    __m128 vUnknown30;  // meaning unknown
    __m128 vUnknown40;  // meaning unknown
    __m128 vUnknown50;  // meaning unknown
    __m128 vUnknown60;  // meaning unknown
    __m128 vUnknown70;  // meaning unknown
    __m128 vUnknown80;  // meaning unknown
    int iUnknown90;  // meaning unknown
    int iUnknown94;  // meaning unknown
    int iUnknown98;  // meaning unknown
    int iUnknown9C;  // meaning unknown
    int iUnknownA0;  // meaning unknown
};

// src: reasoned from the four-unit grid and the stored tile bounds
TileRange::TileRange(int minX, int minY, int maxX, int maxY,
                     const __m128& origin, const __m128& axisX, const __m128& axisY)
{
    const int beginX = minX >> 2;
    const int beginY = minY >> 2;
    const int endX = (maxX + 3) >> 2;

    vUnknown30 = _mm_mul_ps(axisX, DAT_1467337e0);
    vUnknown40 = _mm_mul_ps(axisY, DAT_1467337e0);
    const __m128 stepX = _mm_mul_ps(axisX, DAT_1467337f0);
    vUnknown50 = stepX;
    const __m128 stepY = _mm_mul_ps(axisY, DAT_1467337f0);  // Q14: loading Y before calculating the X offset preserves scheduling.
    const __m128 offsetX = _mm_mul_ps(_mm_set1_ps(static_cast<float>(minX & 3)), stepX);
    vUnknown70 = offsetX;
    vUnknown60 = stepY;
    const __m128 offsetY = _mm_mul_ps(_mm_set1_ps(static_cast<float>(minY & 3)), stepY);
    vUnknown80 = offsetY;

    const __m128 gridX = _mm_cvtepi32_ps(_mm_set1_epi32(beginX));
    const __m128 gridY = _mm_cvtepi32_ps(_mm_set1_epi32(beginY));
    const __m128 rowOrigin = _mm_add_ps(_mm_mul_ps(gridX, vUnknown30), origin);
    const __m128 tileOrigin = _mm_add_ps(rowOrigin, _mm_mul_ps(gridY, vUnknown40));
    iUnknown90 = beginX;
    iUnknown94 = endX - 1;
    iUnknown98 = beginX;
    iUnknown9C = beginY;
    vUnknown20 = _mm_add_ps(offsetY, offsetX);  // Q14: keeping this store with the final writes preserves scheduling.
    vUnknown10 = tileOrigin;
    vUnknown00 = tileOrigin;
    const int endY = (maxY + 3) >> 2;
    iUnknownA0 = (endY - beginY) * (endX - beginX);
}
}   // namespace f4m_14291fc10

// @f4 0x14291fdb0
namespace f4m_14291fdb0 {
int FUN_1429209b0(void* object, int size);

namespace Umbra
{
    // Private stand-in until include/ has the type; fields are named by their offsets, the bitmap by its use.
    class BufferAllocator
    {
    public:
        // src: PDB 1.10.155 (function name)
        void* allocate(int size, bool allocFromTop);

    private:
        int bitmap[33];
        int unknown084;
        int unknown088;
        int unknown08C;
        uint8_t unknown090[32];
    };

    void* BufferAllocator::allocate(int size, bool allocFromTop)
    {
        int start;
        int end;

        int freeCount = unknown088 - unknown084;
        if (freeCount < size)
        {
            while (freeCount < size && unknown084 > 0)
            {
                int pos = unknown084 - 1;
                if ((bitmap[pos >> 5] & (1u << (pos & 31))) != 0)
                    break;
                --unknown084;
                ++freeCount;
            }
        }

        if (allocFromTop && freeCount >= size)
        {
            start = (unknown088 -= size);
        }
        else
        {
            if (freeCount >= size)
            {
                start = unknown084;
                end = start + size;
                unknown084 = end;
            }
            else
            {
                start = FUN_1429209b0(this, size);
                if (start == -1)
                    return NULL;
                end = start + size;
                unknown084 = std::max(unknown084, end);
            }

            unsigned int firstMask = ~((1u << (start & 31)) - 1u);
            int remaining = end - start;
            int* wordPtr = &bitmap[start >> 5];

            if (firstMask != 0xFFFFFFFFu && (start >> 5) != (end >> 5))
            {
                *wordPtr |= static_cast<int>(firstMask);
                ++wordPtr;
                remaining += (start & 31) - 32;
                firstMask = 0xFFFFFFFFu;
            }

            unsigned int wordCount = static_cast<unsigned int>(remaining >> 5);
            memset(wordPtr, 0xFF, wordCount * 4);

            if ((remaining & 31) != 0)
            {
                unsigned int lastMask = ((1u << (end & 31)) - 1u) & firstMask;
                wordPtr[wordCount] |= static_cast<int>(lastMask);
            }
        }

        return &unknown090[start << 5];
    }
}
}   // namespace f4m_14291fdb0

// @f4 0x14291ff20
namespace f4m_14291ff20 {
struct Rect_14291ff20
{
    uint32_t left;
    uint32_t top;
    uint32_t right;
    unsigned int bottom;
};

struct Bounds_14291ff20
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    uint32_t unk04;
    void* buffer;
};

struct AllocContext_14291ff20
{
    uint8_t unk00[0x8090];
    void* fallbackBuffer;
    bool FUN_14291ff20(Bounds_14291ff20* bounds,
                   const Rect_14291ff20* rect, uint8_t flags);
};

extern "C" void* FUN_14291fdb0(AllocContext_14291ff20* context, size_t byteCount, uint32_t flags);

bool AllocContext_14291ff20::FUN_14291ff20(Bounds_14291ff20* bounds,
                   const Rect_14291ff20* rect, uint8_t flags)
{
    int32_t area = (rect->bottom - rect->top) * (rect->right - rect->left);

    bounds->left = (uint8_t)rect->left;
    bounds->top = (uint8_t)rect->top;
    bounds->right = (uint8_t)rect->right;
    bounds->bottom = (uint8_t)rect->bottom;

    int64_t scaled = (int64_t)area * 4 + 31;
    size_t byteCount = (uint64_t)scaled >> 5;
    void* buffer = FUN_14291fdb0(this, byteCount, flags);
    bounds->buffer = buffer;

    if (buffer == 0)
    {
        bounds->buffer = this->fallbackBuffer;
        return false;
    }
    return true;
}
}   // namespace f4m_14291ff20
