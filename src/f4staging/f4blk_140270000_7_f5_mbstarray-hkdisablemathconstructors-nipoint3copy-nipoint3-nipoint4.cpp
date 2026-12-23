// src/f4staging/f4blk_140270000_7_f5_mbstarray-hkdisablemathconstructors-nipoint3copy-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <float.h>
#include <intrin.h>
#include "NiPoint4.h"

// @f4 0x140277800
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140277800 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

namespace NVFlex
{
class PinnedArrayAllocator
{
  public:
    bool Allocate(uint32_t count, uint32_t size);
    bool Reallocate(uint32_t minimum, uint32_t front, uint32_t shift, uint32_t back, uint32_t size);
    void Deallocate();

    void *data;
    uint32_t capacity;
};

struct Triangle
{
    uint32_t a, b, c;
};

struct Quaternion
{
    float x, y, z, w;
};

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo
{
    unsigned ng, ns, g0, s0, idx;
    hknpBodyId bodyId;
    bool keepInCache, isStatic;
};
static_assert(sizeof(CollisionObjectInfo) == 28, "collision record");
static_assert(offsetof(CollisionObjectInfo, isStatic) == 25, "weld flag");

namespace timer
{
class CPU;
}

template <class Clock> class Timer
{
  public:
    explicit Timer(const char *name);
    ~Timer();

  private:
    const char *name;
    double start;
    bool enabled;
};
} // namespace NVFlex

#define NIPOINT4_SPECIAL_MEMBERS
typedef NiPoint4 FlexVector;
typedef NiPoint3 Point;
typedef NVFlex::Triangle Face;

struct FlexCapsuleGeometry
{
    float radius, halfLength;
};

union FlexCollisionGeometry {
    FlexCapsuleGeometry capsule;
    float data[4];
    struct
    {
        struct FlexTriangleMesh *mesh;
        float scale;
    } triangleMesh;
};
typedef hkRotationf Basis;

inline Basis MakeBasis(__m128 x, __m128 y, __m128 z)
{
    Basis basis;
    basis.getColumn<0>().getQuad() = x;
    basis.getColumn<1>().getQuad() = y;
    basis.getColumn<2>().getQuad() = z;
    return basis;
}

inline const hkVector4f &HavokVector(const __m128 &vector)
{
    return reinterpret_cast<const hkVector4f &>(vector);
}

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    BSTArray() {}
    BSTArray(uint32_t count, uint32_t reserved);
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    T &operator[](uint32_t index) { return static_cast<T *>(data)[index]; }
    uint32_t Add();
    uint32_t Append()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, capacity, sizeof(T));
    }
    void AppendZeroQuaternion()
    {
        uint32_t index = Append();
        if (index != uint32_t(-1))
        {
            T *slot = &(*this)[index];
            if (slot)
            {
                slot->x = 0.f;
                slot->y = 0.f;
                slot->z = 0.f;
                slot->w = 0.f;
            }
        }
    }

    T *Grow(bool checkIndex)
    {
        uint32_t index = Append();
        return checkIndex && index == ~0u ? 0 : static_cast<T *>(data) + index;
    }
};

typedef BSTArray<NiPoint3, BSTArrayHeapAllocator> VertexArray;
typedef BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator> TriangleArray;
typedef BSTArray<int, BSTArrayHeapAllocator> IndexArray;
typedef BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator> FlexGeometryArray;
typedef BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> FlexVectorArray;
typedef BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> FlexRotationArray;
typedef BSTArray<int, NVFlex::PinnedArrayAllocator> FlexIndexArray;

extern const float DAT_1436de54c;
extern const __m128 DAT_142c68040, DAT_142c68050, DAT_142c68070;

inline float Component(__m128 value, __m128 mask, float units = DAT_1436de54c)
{
    __m128 part = _mm_and_ps(value, _mm_load_ps(mask.m128_f32));
    part = _mm_or_ps(_mm_shuffle_ps(part, part, 0x4e), part);
    return _mm_cvtss_f32(_mm_or_ps(part, _mm_shuffle_ps(part, part, 0xb1))) * units;
}
inline float BoundComponent(__m128 value, __m128 mask, float units)
{
    __m128 part = _mm_and_ps(mask, value);
    part = _mm_or_ps(_mm_shuffle_ps(part, part, 0x4e), part);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(part, part, 0xb1), part)) * units;
}
inline __m128 LengthSquared(__m128 vec)
{
    __m128 sq = _mm_mul_ps(vec, vec);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0), _mm_shuffle_ps(sq, sq, 0x55)),
                      _mm_shuffle_ps(sq, sq, 0xaa));
}
inline __m128 RefinedInverse(__m128 sq)
{
    __m128 inv = _mm_rsqrt_ps(sq);
    const __m128 half = *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf);
    const __m128 three = *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatThree);
    __m128 corrected = _mm_mul_ps(_mm_mul_ps(half, inv), _mm_sub_ps(three, _mm_mul_ps(_mm_mul_ps(inv, sq), inv)));
    return corrected;
}
inline __m128 Cross(const __m128 &a, __m128 b)
{
    __m128 delta = _mm_sub_ps(_mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9)), _mm_mul_ps(_mm_shuffle_ps(a, a, 0xc9), b));
    return _mm_shuffle_ps(delta, delta, 0xc9);
}

// Q14: Pass the second edge first to keep the face loads in their original order.
// The normal follows the winding of the triangle, edgeA crossed with edgeB.
inline __m128 FaceCross(const __m128 &edgeB, const __m128 &edgeA)
{
    __m128 delta = _mm_sub_ps(_mm_mul_ps(edgeA, _mm_shuffle_ps(edgeB, edgeB, 0xc9)),
                              _mm_mul_ps(_mm_shuffle_ps(edgeA, edgeA, 0xc9), edgeB));
    return _mm_shuffle_ps(delta, delta, 0xc9);
}

struct Bounds
{
    __m128 lower, upper;
};
class hknpShape;
struct ShapeDispatch
{
    void *methods[6];
    void (*getBounds)(const hknpShape *, const hkTransformf *, Bounds *);
};
struct RelativeVertices
{
    uint16_t count, offset;
    // Offsets are in bytes relative to this header. Each vertex occupies 16 bytes.
    const __m128 &operator[](ptrdiff_t i) const
    {
        return *reinterpret_cast<const __m128 *>(reinterpret_cast<const char *>(this) + (offset + i * sizeof(__m128)));
    }
    const __m128 *Data() const
    {
        return reinterpret_cast<const __m128 *>(reinterpret_cast<const char *>(this) + offset);
    }
};
class hknpShape
{
  public:
    ShapeDispatch *ops;
    uintptr_t references;
    uint32_t type;
    float radius;
    uintptr_t userData;
    void *properties;
    uintptr_t padding;
};

class __declspec(align(16)) hknpConvexShape : public hknpShape
{
  public:
    RelativeVertices vertices;
};
static_assert(sizeof(hknpConvexShape) == 64, "Convex shape layout");
struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_indices[3];
        int m_material;
    };

    virtual ~hkGeometry();
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkStridedVertices
{
    const void *m_vertices;
    int m_numVertices, m_striding;
};

class hkGeometryUtility
{
  public:
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, hkArray<hkVector4f> &);
};

namespace hkcdTriangleUtil
{
unsigned int isDegenerate(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
}
struct FlexTriangleMesh;

namespace NVFlex
{
class CollisionGeometryCache
{
  public:
    FlexTriangleMesh *FindTriangleMesh(const hknpShape *, unsigned int);
    FlexTriangleMesh *CreateTriangleMesh(const hknpShape *, unsigned int);
};

void getHullEdges2d(VertexArray &vertices, IndexArray &perimeter);
void convertVerticesConvex(const hknpConvexShape &, float, bool, CollisionObjectInfo &, FlexGeometryArray &,
                           FlexIndexArray &);
void getMeshShape(const hknpShape &, FlexTriangleMesh *, const hkTransformf &, float, bool, CollisionObjectInfo &,
                  FlexGeometryArray &, FlexVectorArray &, FlexVectorArray &, FlexVectorArray &, FlexRotationArray &,
                  FlexVectorArray &, FlexRotationArray &, FlexIndexArray &, FlexIndexArray &);
} // namespace NVFlex
extern float DAT_1458e13e8;
extern Point DAT_145c08da0;
extern "C" void flexUpdateTriangleMesh(FlexTriangleMesh *, void *, void *, unsigned, unsigned, Point *, Point *, int);

static inline __m128 Dot(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0)),
                      _mm_shuffle_ps(product, product, 0xaa));
}
static inline __m128 Unit(__m128 v)
{
    __m128 sq = LengthSquared(v);
    return _mm_mul_ps(v, _mm_andnot_ps(_mm_cmple_ps(sq, _mm_setzero_ps()), RefinedInverse(sq)));
}
static inline float Length(__m128 v)
{
    __m128 sq = LengthSquared(v);
    return _mm_cvtss_f32(_mm_andnot_ps(_mm_cmple_ps(sq, _mm_setzero_ps()), _mm_mul_ps(sq, RefinedInverse(sq))));
}
static inline Basis ProjectedBasis(__m128 normal, __m128 edge, float &inverseLength)
{
    __m128 x = _mm_sub_ps(edge, _mm_mul_ps(Dot(edge, normal), normal));
    inverseLength = 1.f / Length(x);
    x = _mm_mul_ps(x, _mm_set1_ps(inverseLength));
    __m128 y = Cross(normal, x);
    Basis basis = MakeBasis(x, y, normal);
    basis._setTranspose(basis);
    return basis;
}
// The transform here is always the identity. Keep the three column products in
// the four-vertex loop so the compiler can share their loads across iterations.
static __forceinline void IncludeIdentityVertex(__m128 point, __m128 &lo, __m128 &hi, const hkRotationf &identity)
{
    __m128 rotated = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x55),
                                                      _mm_load_ps(g_vectorfConstants[HK_QUADREAL_0100].m128_f32)),
                                           _mm_mul_ps(_mm_shuffle_ps(point, point, 0), identity.getColumn<0>().m_quad)),
                                _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), g_vectorfConstants[HK_QUADREAL_0010]));
    lo = _mm_min_ps(lo, rotated);
    hi = _mm_max_ps(hi, rotated);
}
static inline void Visit(const int &index, unsigned char *visited, hkArray<int> &unique)
{
    if (!visited[index])
    {
        visited[index] = true;
        unique.pushBack(index);
    }
}
struct SimdScalar
{
    __m128 value;
    int operator<(const SimdScalar &other) const { return _mm_ucomilt_ss(value, other.value); }
    int operator>(const SimdScalar &other) const { return _mm_ucomigt_ss(value, other.value); }
};

template <int shuffle> inline SimdScalar Lane(__m128 v)
{
    SimdScalar out = {_mm_shuffle_ps(v, v, shuffle)};
    return out;
}
inline SimdScalar MinYZ(__m128 v)
{
    return Lane<0x55>(v) < Lane<0xaa>(v) ? Lane<0x55>(v) : Lane<0xaa>(v);
}
inline SimdScalar MinXYZ(__m128 v)
{
    return Lane<0>(v) < MinYZ(v) ? Lane<0>(v) : MinYZ(v);
}
inline SimdScalar MaxYZ(__m128 v)
{
    return Lane<0x55>(v) > Lane<0xaa>(v) ? Lane<0x55>(v) : Lane<0xaa>(v);
}
inline SimdScalar MaxXYZ(__m128 v)
{
    return Lane<0>(v) > MaxYZ(v) ? Lane<0>(v) : MaxYZ(v);
}
namespace NVFlex
{
// Q14: Return the four components by value so the local rotation can expire
// before the position and rotation buffers are updated.
inline hkVector4f QuaternionVector(const Basis &basis)
{
    hkQuaternionf rotation;
    rotation.set(basis);
    return rotation.m_vec;
}

// src: PC_PDB_2019 0x140277800
void getConvexShape(CollisionGeometryCache *cache, VertexArray *suppliedVertices, TriangleArray *suppliedFaces,
                    NiPoint3 *suppliedLower, NiPoint3 *suppliedUpper, const hknpConvexShape &s,
                    const hkTransformf &trans, float scale, float particleRadius, bool update,
                    CollisionObjectInfo &counts, FlexGeometryArray &geometry, FlexVectorArray &lower,
                    FlexVectorArray &upper, FlexVectorArray &positions, FlexRotationArray &rotations,
                    FlexVectorArray &oldPositions, FlexRotationArray &oldRotations, FlexIndexArray &indices,
                    FlexIndexArray &flags, const hknpShape *cacheShape, unsigned cacheKey)
{
    Timer<timer::CPU> t("NVFlex::getConvexShape");
    Bounds bounds;
    const hknpConvexShape *shape = &s;
    const hkTransformf *transform = &trans;
    const RelativeVertices &source = shape->vertices;
    const int count = s.vertices.count;
    if (count >= 4)
    {
        const __m128 signMask =
            _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
        __m128 lo = g_vectorfConstants[HK_QUADREAL_MAX], hi = _mm_xor_ps(lo, signMask);
        const __m128 *points = source.Data();
        for (int remaining = source.count; remaining > 0; remaining -= 4)
        {
            const hkRotationf rotation = hkRotationf::getIdentity();
            const __m128 first = points[0], second = points[1], third = points[2], fourth = points[3];
            points += 4;
            IncludeIdentityVertex(first, lo, hi, rotation);
            IncludeIdentityVertex(second, lo, hi, rotation);
            IncludeIdentityVertex(third, lo, hi, rotation);
            IncludeIdentityVertex(fourth, lo, hi, rotation);
        }
        // Apply the identity translation to the lower bound first.
        _mm_store_ps(lo.m128_f32, _mm_add_ps(lo, g_vectorfConstants[HK_QUADREAL_0001]));
        hi = _mm_add_ps(hi, g_vectorfConstants[HK_QUADREAL_0001]);
        const __m128 extent = _mm_sub_ps(hi, lo);
        float smallest = _mm_cvtss_f32(MinXYZ(extent).value);
        float largest = _mm_cvtss_f32(MaxXYZ(extent).value);
        FlexTriangleMesh *mesh = cache ? cache->FindTriangleMesh(cacheShape ? cacheShape : shape, cacheKey) : 0;
        VertexArray localVertices;
        TriangleArray localFaces;
        VertexArray &vertices = suppliedVertices ? *suppliedVertices : localVertices;
        TriangleArray &faces = suppliedFaces ? *suppliedFaces : localFaces;
        Point minPoint(FLT_MAX, FLT_MAX, FLT_MAX), maxPoint(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        Point &low = suppliedLower ? *suppliedLower : minPoint;
        Point &high = suppliedUpper ? *suppliedUpper : maxPoint;
        if (shape->radius == 0 && smallest >= 1.0e-7f)
            goto simpleShape;
        if (largest < smallest * 42.0f)
        {
            bool found = false;
            __m128 normal;
            // The original walks the entire range and keeps the last valid normal.
            int candidate = count - 2;
            for (; candidate > 0; --candidate)
            {
                points = source.Data();
                hkSimdFloat32 tolerance;
                tolerance.m_real = _mm_set1_ps(1.e-7f);
                if (!hkcdTriangleUtil::isDegenerate(HavokVector(points[0]), HavokVector(points[candidate]),
                                                    HavokVector(points[count - 1]), tolerance))
                {
                    found = true;
                    hkVector4f n, edge0, edge1;
                    edge0.m_quad = _mm_sub_ps(source[candidate], source[0]);
                    edge1.m_quad = _mm_sub_ps(source[ptrdiff_t(count) - 1], source[0]);
                    n.setCross(edge0, edge1);
                    n.normalize<3>();
                    normal = n.m_quad;
                }
            }
            if (!found)
                goto finishArrays;
            // The countdown ends at zero. This can leave a zero projection edge and needs runtime review.
            float inverseLength;
            Basis basis = ProjectedBasis(normal, _mm_sub_ps(source[candidate], source[0]), inverseLength);
            float minHeight = 0, maxHeight = 0;
            // Q14: MSVC 2012 uses R15 for the index and R12 for the byte offset
            // when the entry guard and the pointer-sized end test are separate.
            ptrdiff_t i = 1;
            const ptrdiff_t endIndex = count;
            while (i < count)
            {
                hkVector4f offset;
                offset.getQuad() = _mm_sub_ps(source[i], source[0]);
                offset.setRotatedDir(basis, offset);
                float z = offset(2);
                if (z < minHeight)
                    minHeight = z;
                if (z > maxHeight)
                    maxHeight = z;
                if (maxHeight - minHeight > 0.002f)
                {
                    goto simpleShape;
                }
                if (++i >= endIndex)
                    break;
            }
        }

        {
            float radius = shape->radius * scale;
            hkStridedVertices input;
            hkArray<hkVector4f> planes;
            input.m_vertices = s.vertices.Data();
            input.m_numVertices = source.count;
            input.m_striding = sizeof(hkVector4f);
            hkGeometry hull;
            hkGeometryUtility::createConvexGeometry(input, hull, planes);
            const int triangleCount = hull.m_triangles.getSize();
            hkArray<unsigned char> visited(hull.m_vertices.getSize(), 0);
            hkArray<int> unique;
            __m128 faceNormal = _mm_set_ps(0.f, 0.f, 0.f, -2.f);

            for (int i = 0; i < triangleCount; ++i)
            {
                __m128 corners[3];
                for (int j = 0; j < 3; ++j)
                    corners[j] = hull.m_vertices[hull.m_triangles[i].m_indices[j]].getQuad();
                // Q14: Pass the broadcast tolerance directly so MSVC prepares R9 before storing it.
                if (hkcdTriangleUtil::isDegenerate(HavokVector(corners[0]), HavokVector(corners[1]),
                                                   HavokVector(corners[2]),
                                                   hkSimdFloat32::convert(_mm_set1_ps(1.e-6f))))
                    continue;
                __m128 normal = Unit(FaceCross(_mm_sub_ps(corners[2], corners[0]),
                                                 _mm_sub_ps(corners[1], corners[0])));
                // Broadcast the saved normal's X component to test the -2 sentinel.
                if (_mm_cvtss_f32(_mm_shuffle_ps(faceNormal, faceNormal, 0)) == -2.0f)
                    faceNormal = normal;
                float rounding = shape->radius;
                hkVector4f expansion;
                expansion.set(rounding, rounding, rounding, 0.0f);
                // Scale the working normal in place, keeping the saved unit normal intact.
                normal = _mm_mul_ps(normal, expansion.getQuad());
                const hkGeometry::Triangle &faceIndices = hull.m_triangles[i];
                Visit(faceIndices.m_indices[0], visited.begin(), unique);
                Visit(faceIndices.m_indices[1], visited.begin(), unique);
                Visit(faceIndices.m_indices[2], visited.begin(), unique);
                if (!mesh)
                {
                    unsigned base = vertices.size;
                    for (unsigned j = 0; j < 3; ++j)
                    {
                        corners[j] = _mm_add_ps(corners[j], normal);
                        Point v;
                        v.x = Component(corners[j], DAT_142c68040);
                        v.y = Component(corners[j], DAT_142c68050);
                        v.z = Component(corners[j], DAT_142c68070);
                        const float lowx = low.x < v.x ? low.x : v.x;
                        const float lowy = low.y < v.y ? low.y : v.y;
                        const float lowz = low.z < v.z ? low.z : v.z;
                        low.x = lowx;
                        low.y = lowy;
                        low.z = lowz;
                        const float highx = high.x > v.x ? high.x : v.x;
                        const float highy = high.y > v.y ? high.y : v.y;
                        const float highz = high.z > v.z ? high.z : v.z;
                        high.x = highx;
                        high.y = highy;
                        high.z = highz;
                        Point *point = vertices.Grow(true);
                        if (point)
                        {
                            point->x = v.x;
                            point->y = v.y;
                            point->z = v.z;
                        }
                    }
                    Face tri = {base, base + 1, base + 2};
                    Face *face = faces.Grow(false);
                    if (face)
                    {
                        face->b = tri.b;
                        face->c = tri.c;
                        face->a = tri.a;
                    }
                }
            }
            if (cache && faces.size)
            {
                mesh = cache->CreateTriangleMesh(cacheShape ? cacheShape : shape, cacheKey);
                flexUpdateTriangleMesh(mesh, vertices.data, faces.data, vertices.size, faces.size, &low, &high, 0);
            }
            if (mesh)
                getMeshShape(s, mesh, trans, scale, update, counts, geometry, lower, upper, positions, rotations,
                             oldPositions, oldRotations, indices, flags);
            if (radius > DAT_1458e13e8 * particleRadius && unique.getSize() > 2)
            {
                __m128 origin = hull.m_vertices[unique[0]].getQuad();
                __m128 edge = _mm_sub_ps(hull.m_vertices[unique[1]].getQuad(), origin);
                float invLength;
                Basis basis = ProjectedBasis(faceNormal, edge, invLength);
                VertexArray projectedVertices(unique.getSize(), unique.getSize());
                projectedVertices[0] = DAT_145c08da0;
                projectedVertices[0].z = static_cast<float>(unique[0]);
                for (int i = 1; i < unique.getSize(); ++i)
                {
                    hkVector4f offset;
                    offset.getQuad() =
                        _mm_sub_ps(hull.m_vertices[unique[i]].getQuad(), hull.m_vertices[unique[0]].getQuad());
                    offset.setRotatedDir(basis, offset);
                    projectedVertices[i].x = offset(0);
                    float amount = invLength;
                    projectedVertices[i].x *= invLength;
                    float yCoord = _mm_cvtss_f32(_mm_set1_ps(offset(1)));
                    projectedVertices[i].y = yCoord;
                    projectedVertices[i].y *= amount;
                    projectedVertices[i].z = static_cast<float>(unique[i]);
                }
                IndexArray perimeter;
                getHullEdges2d(projectedVertices, perimeter);
                // The position and rotation buffers are distinct and do not overlap the conversion constant.
                const float *__restrict unitScale = &DAT_1436de54c;
                unsigned previous = perimeter.size - 1;
                for (unsigned i = 0; static_cast<int>(i) < static_cast<int>(perimeter.size) && i != previous; ++i)
                {
                    unsigned index = counts.ns + counts.s0;
                    unsigned capsule = counts.ng + counts.g0;
                    if (!update)
                    {
                        lower.Append();
                        upper.Append();
                        indices.Append();
                        positions.Append();
                        rotations.AppendZeroQuaternion();
                        oldPositions.Append();
                        oldRotations.AppendZeroQuaternion();
                        geometry.Append();
                        flags.Append();
                        ++counts.ng;
                    }
                    ++counts.ns;
                    hkVector4f transformedStart, transformedEnd;
                    transformedStart.setTransformedPos(trans, hull.m_vertices[perimeter[i]]);
                    transformedEnd.setTransformedPos(trans, hull.m_vertices[perimeter[previous]]);

                    hkVector4f middle;
                    middle.setAdd(transformedStart, transformedEnd);
                    middle.m_quad = _mm_mul_ps(middle.m_quad, _mm_set1_ps(0.5f));
                    __m128 center = middle.m_quad;
                    __m128 axis = _mm_sub_ps(transformedStart.getQuad(), center);
                    float halfLength = Length(axis);
                    axis = _mm_mul_ps(axis, _mm_set1_ps(1.f / halfLength));
                    __m128 axisYZX = _mm_shuffle_ps(axis, axis, 0xc9);
                    __m128 ref = _mm_set_ps(0.f, 0.f, 0.f, 1.f);
                    __m128 refYZX = _mm_shuffle_ps(ref, ref, 0xc9);
                    __m128 ba = _mm_mul_ps(axis, refYZX);
                    __m128 ab = _mm_mul_ps(ref, axisYZX);
                    __m128 delta = _mm_sub_ps(ab, ba);
                    __m128 tangent = _mm_shuffle_ps(delta, delta, 0xc9);
                    float tangentLength = Length(tangent);
                    Basis axisBasis = hkRotationf::getIdentity();
                    if (tangentLength > 1.0e-6)
                    {
                        tangent = _mm_mul_ps(tangent, _mm_set1_ps(1.f / tangentLength));
                        __m128 lhs = _mm_mul_ps(axis, _mm_shuffle_ps(tangent, tangent, 0xc9));
                        __m128 rhs = _mm_mul_ps(tangent, axisYZX);
                        __m128 normal = _mm_sub_ps(lhs, rhs);
                        Basis oriented = MakeBasis(axis, tangent, _mm_shuffle_ps(normal, normal, 0xc9));
                        axisBasis.mul(oriented);
                    }
                    // Q14: Keep X by value to preserve the original capsule store addressing.
                    const float px = Component(center, DAT_142c68040);
                    const float &py = Component(center, DAT_142c68050);
                    const float &pz = Component(center, DAT_142c68070);
                    const hkVector4f orientation = QuaternionVector(axisBasis);
                    const float units = DAT_1436de54c;
                    // Q14: Read W after acquiring the position buffer on each path.
                    if (update)
                    {
                        Quaternion q;
                        const NiPoint4::NiPoint4Struct &current = positions[index].v;
                        const float qw = orientation.m_quad.m128_f32[3];
                        NiPoint4::NiPoint4Struct &prior = oldPositions[index].v;
                        // Q14: The three temporaries hold position Y, Z, W until the
                        // previous position is saved, then quaternion X, Y, Z.
                        float c2 = _mm_cvtss_f32(_mm_load_ss(&current.w));
                        const float *__restrict currentZ = &current.z;
                        float c1 = _mm_cvtss_f32(_mm_load_ss(currentZ));
                        const float *__restrict currentY = &current.y;
                        float c0 = _mm_cvtss_f32(_mm_load_ss(currentY));
                        const float x0 = current.x;
                        prior.x = x0;
                        prior.y = c0;
                        prior.z = c1;
                        prior.w = c2;
                        c0 = orientation.m_quad.m128_f32[0];
                        c1 = orientation.m_quad.m128_f32[1];
                        c2 = orientation.m_quad.m128_f32[2];
                        oldRotations[index] = rotations[index];
                        positions[index].Set(px, py, pz, 1.f);
                        q.w = qw;
                        q.x = c0;
                        q.y = c1;
                        q.z = c2;
                        rotations[index] = q;
                    }
                    else
                    {
                        NiPoint4 *__restrict currentPositions = static_cast<NiPoint4 *>(positions.data);
                        const float qw = orientation.m_quad.m128_f32[3];
                        FlexCollisionGeometry g;
                        const float &qx = orientation.m_quad.m128_f32[0];
                        g.capsule.halfLength = DAT_1436de54c * halfLength;
                        float qy = orientation.m_quad.m128_f32[1];
                        float qz = orientation.m_quad.m128_f32[2];
                        currentPositions[index].Set(px, py, pz, 1.0f);
                        // Q14: Read X between the current and previous position writes.
                        Quaternion q = {qx, qy, qz, qw};
                        NiPoint4 *__restrict previousPosition = static_cast<NiPoint4 *>(oldPositions.data) + index;
                        previousPosition->Set(px, py, pz, 1.0f);
                        Quaternion *__restrict currentRotation = &rotations[index];
                        *currentRotation = q;
                        Quaternion *__restrict previousRotations = static_cast<Quaternion *>(oldRotations.data);
                        previousRotations[index] = q;
                        g.capsule.radius = radius * (*unitScale);
                        indices[index] = static_cast<int>(capsule);
                        geometry[capsule] = g;
                        flags[index] = 1;
                    }
                    // Q14: Keep the scale in the low lane for the last two upper-bound components.
                    const __m128 unitLane = _mm_set_ss(units);
                    hkVector4f boundsRadius;
                    boundsRadius.set(radius, radius, radius, 0.0f);
                    __m128 padding = boundsRadius.getQuad();
                    // Read both endpoints again after forming the orientation.
                    __m128 lo = _mm_sub_ps(_mm_min_ps(transformedStart.getQuad(), transformedEnd.getQuad()), padding);
                    __m128 hi = _mm_add_ps(_mm_max_ps(transformedStart.getQuad(), transformedEnd.getQuad()), padding);
                    const float &lox = Component(lo, DAT_142c68040, units);
                    const float &loy = BoundComponent(lo, DAT_142c68050, units);
                    const float &loz = BoundComponent(lo, DAT_142c68070, units);
                    const float &hix = Component(hi, DAT_142c68040, units);
                    __m128 upperY = _mm_and_ps(DAT_142c68050, hi);
                    upperY = _mm_or_ps(_mm_shuffle_ps(upperY, upperY, 0x4e), upperY);
                    const float &hiy = _mm_cvtss_f32(
                        _mm_mul_ss(_mm_or_ps(_mm_shuffle_ps(upperY, upperY, 0xb1), upperY), unitLane));
                    __m128 upperZ = _mm_and_ps(DAT_142c68070, hi);
                    upperZ = _mm_or_ps(_mm_shuffle_ps(upperZ, upperZ, 0x4e), upperZ);
                    const float &hiz = _mm_cvtss_f32(
                        _mm_mul_ss(_mm_or_ps(_mm_shuffle_ps(upperZ, upperZ, 0xb1), upperZ), unitLane));
                    NiPoint4 &lo4 = lower[index];
                    lo4.v.x = lox;
                    lo4.v.y = loy;
                    lo4.v.z = loz;
                    lo4.v.w = 0.0f;
                    NiPoint4 &hi4 = upper[index];
                    hi4.v.x = hix;
                    hi4.v.y = hiy;
                    hi4.v.z = hiz;
                    hi4.v.w = 0.0f;
                    previous = i;
                }
            }
        }
        goto finishArrays;
    simpleShape: {
        unsigned index = counts.s0 + counts.ns;
        if (!update)
        {
            lower.Append();
            upper.Append();
            indices.Append();
            positions.Append();
            rotations.Add();
            oldPositions.Append();
            oldRotations.Add();
            indices[index] = static_cast<int>(counts.g0 + counts.ng);
        }
        shape->ops->getBounds(shape, transform, &bounds);
        __m128 padding = _mm_mul_ps(_mm_sub_ps(g_vectorfConstants[HK_QUADREAL_INV_2],
                                               _mm_mul_ps(_mm_set1_ps(scale), g_vectorfConstants[HK_QUADREAL_INV_2])),
                                    _mm_sub_ps(bounds.lower, bounds.upper));
        bounds.lower = _mm_sub_ps(bounds.lower, padding);
        bounds.upper = _mm_add_ps(bounds.upper, padding);
        // src: PC_PDB_2019 0x1436de54c
        // Q14: Use utility.obj's constant for the six bounds components.
        const float fHk2BSScaleSC = 69.99125f;
        const float &lox = Component(bounds.lower, DAT_142c68040, fHk2BSScaleSC);
        const float &loy = BoundComponent(bounds.lower, DAT_142c68050, fHk2BSScaleSC);
        const float &loz = BoundComponent(bounds.lower, DAT_142c68070, fHk2BSScaleSC);
        const float &hix = Component(bounds.upper, DAT_142c68040, fHk2BSScaleSC);
        const float &hiy = BoundComponent(bounds.upper, DAT_142c68050, fHk2BSScaleSC);
        const float &hiz = BoundComponent(bounds.upper, DAT_142c68070, fHk2BSScaleSC);
        NiPoint4 &lo4 = lower[index];
        lo4.v.x = lox;
        lo4.v.y = loy;
        lo4.v.z = loz;
        lo4.v.w = 0.0f;
        NiPoint4 &hi4 = upper[index];
        hi4.v.x = hix;
        hi4.v.y = hiy;
        hi4.v.z = hiz;
        hi4.v.w = 0.0f;
        const hkVector4f orientation = QuaternionVector(trans.getRotation());
        __m128 translation = trans.getTranslation().getQuad();
        float px = Component(translation, DAT_142c68040);
        float py = Component(translation, DAT_142c68050);
        const float &pz = Component(translation, DAT_142c68070);
        if (update)
        {
            const NiPoint4::NiPoint4Struct &current = positions[index].v;
            // Q14: Reuse the three position temporaries as in the capsule update.
            float c2 = current.w, c1 = current.z, c0 = current.y, x0 = current.x;
            NiPoint4::NiPoint4Struct &prior = oldPositions[index].v;
            Quaternion q;
            prior.x = x0;
            prior.y = c0;
            prior.z = c1;
            prior.w = c2;
            c0 = orientation.m_quad.m128_f32[0];
            c1 = orientation.m_quad.m128_f32[1];
            c2 = orientation.m_quad.m128_f32[2];
            oldRotations[index] = rotations[index];
            NiPoint4 &p = positions[index];
            p.v.w = 1.0f;
            p.v.z = pz;
            q.w = orientation.m_quad.m128_f32[3];
            p.v.x = px;
            p.v.y = py;
            q.x = c0;
            q.y = c1;
            q.z = c2;
            rotations[index] = q;
        }
        else
        {
            NiPoint4 *__restrict positionSlot = &positions[index];
            NiPoint4 &p = *positionSlot;
            p.v.x = px;
            const float &qx = orientation(0);
            float qy = orientation(1);
            p.v.z = pz;
            p.v.w = 1.f;
            p.v.y = py;
            NiPoint4 *__restrict previousSlot = &oldPositions[index];
            NiPoint4 &previousPositions = *previousSlot;
            previousPositions.v.x = px;
            float qw = orientation(3);
            previousPositions.v.z = pz;
            previousPositions.v.w = 1.f;
            const float &qz = orientation(2);
            previousPositions.v.y = py;
            Quaternion q = {qx, qy, qz, qw};
            rotations[index] = q;
            oldRotations[index] = q;
        }
        convertVerticesConvex(s, scale, update, counts, geometry, flags);
    }
    finishArrays:;
    }
}
} // namespace NVFlex
}   // namespace f4m_140277800
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
