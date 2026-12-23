// src/f4staging/f4blk_141810000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14181b090
namespace f4m_14181b090 {
extern unsigned char DAT_14382a4d0[];

extern "C" int FUN_1414d7140(void* result, void* allocator, void* data, int needed, int itemSize);

// Vertex in the hull's used-vertex list. // src: reasoned
struct HullVertex
{
    HullVertex* m_next;      // 0x00
    char m_pad08[8];         // 0x08
    __m128 m_source;         // 0x10
    int m_coord[3];          // 0x20
};

// Private hull implementation. // src: reasoned
struct HullData
{
    char m_pad00[0x30];
    HullVertex* m_used;      // 0x30
    int m_numUsed;           // 0x38
    char m_pad3c[0xd4];
    __m128 m_origin;         // 0x110
    char m_pad120[0x10];
    __m128 m_scaleInv;       // 0x130
};

struct Hull
{
    char m_pad00[0x10];
    HullData* m_data;        // 0x10
};

struct PositionArray
{
    __m128* m_data;          // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

// src: PC_PDB_2019 0x14181b090
void FUN_14181b090(Hull* hull, int inputs, PositionArray* positions)
{
    HullData* data = hull->m_data;
    int numUsed = data->m_numUsed;
    int oldSize = positions->m_size;
    int capacity = positions->m_capacityAndFlags & 0x3fffffff;
    int required = oldSize + numUsed;
    int result;

    if (inputs == 0)
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            FUN_1414d7140(&result, &DAT_14382a4d0, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        HullVertex* vertex = data->m_used;
        __m128* out = positions->m_data + oldSize;
        while (vertex != nullptr)
        {
            __m128* target = out;
            ++out;
            *target = vertex->m_source;
            vertex = vertex->m_next;
        }
    }
    else
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            FUN_1414d7140(&result, &DAT_14382a4d0, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        HullVertex* vertex = data->m_used;
        __m128* out = positions->m_data + oldSize;
        int zero = 0;
        while (vertex != nullptr)
        {
            __m128i coords = _mm_set_epi32(zero, vertex->m_coord[2], vertex->m_coord[1], vertex->m_coord[0]);
            __m128* target = out;
            ++out;
            __m128 value = _mm_cvtepi32_ps(coords);
            value = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(value), 4), 4));
            value = _mm_add_ps(_mm_mul_ps(value, data->m_scaleInv), data->m_origin);
            *target = value;
            vertex = vertex->m_next;
        }
    }
}
}   // namespace f4m_14181b090

// @f4 0x14181b1e0
namespace f4m_14181b1e0 {
// Heap allocator instance the arrays grow from. // src: PDB 1.10.155 (hkContainerHeapAllocator::s_alloc)
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

// src: PC_PDB_2019 0x14181b1e0
class hkgpConvexHull
{
public:
    int getNumPlanes() const;
    const hkVector4f& getPlane(int index) const;
    void fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const;
};

// Appends a copy of every plane of the hull to the given array.
// src: PDB 1.10.155 hkgpConvexHull::fetchPlanes
void hkgpConvexHull::fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const
{
    hkVector4f* dst = planes._expandBy(DAT_14382a4d0, getNumPlanes());
    for (int i = 0, numPlanes = getNumPlanes(); i < numPlanes; ++i)
    {
        *dst++ = getPlane(i);
    }
}
}   // namespace f4m_14181b1e0

// @f4 0x14181b2b0
namespace f4m_14181b2b0 {
// src: PC_PDB_2019 0x14181b2b0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBoolByte {
	char value;
};

struct hkgpConvexHullStub {
	char pad[0x10];
	void *impl;
};

int FUN_141820270(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int FUN_14181b2b0(const hkgpConvexHullStub *self, int inputs, void *verticesPerFace, void *indices, hkBoolByte maximizeArea)
{
	return FUN_141820270(self->impl, verticesPerFace, indices, inputs == 0, maximizeArea.value != 0);
}
}   // namespace f4m_14181b2b0

// @f4 0x14181b2f0
namespace f4m_14181b2f0 {
// src: PC_PDB_2019 0x14181b2f0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBoolByte {
	char value;
};

struct hkgpConvexHullStub {
	char pad[0x10];
	void *impl;
};

int FUN_141820b20(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int FUN_14181b2f0(const hkgpConvexHullStub *self, int inputs, void *verticesPerFace, void *indices, hkBoolByte maximizeArea)
{
	return FUN_141820b20(self->impl, verticesPerFace, indices, inputs == 0, maximizeArea.value != 0);
}
}   // namespace f4m_14181b2f0

// @f4 0x14181b820
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14181b820 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#undef hkSse_floatHalf
#undef hkSse_floatThree


namespace {

// src: PC_PDB_2019 0x14181b820
bool _intersectLineSphere(const hkVector4& dirOfLine, const hkVector4& pointOnLine,
                          const hkVector4& sphere, hkSimdReal& tMinOut, hkSimdReal& tMaxOut)
{
    hkVector4 offset;
    offset.setSub(pointOnLine, sphere);
    const hkSimdReal radius = sphere.getComponent<3>();
    const hkSimdReal center = -dirOfLine.dot<3>(offset);
    hkVector4 closest;
    closest.setAddMul(offset, dirOfLine, center);
    const hkSimdReal discriminant = radius * radius - closest.dot<3>(closest);
    if (!discriminant.isGreaterEqualZero())
        return false;

    hkSimdReal extent = discriminant;
    extent.mul(hkSimdReal::convert(hkMath::quadReciprocalSquareRoot(discriminant.m_real)));
    extent.zeroIfTrue(discriminant.lessEqualZero());

    tMinOut = center - extent;
    tMaxOut = center + extent;
    return true;
}
}
}   // namespace f4m_14181b820
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14181b900
namespace f4m_14181b900 {
static __forceinline bool clipLineToSphere(const hkVector4f& sphere, const hkVector4f& origin,
                                         const hkVector4f& direction,
                                         hkSimdFloat32& lo, hkSimdFloat32& hi) {
  hkSimdFloat32 zero;
  zero.setZero();
  hkVector4f offset;
  offset.setSub(origin, sphere);
  const hkSimdFloat32 t = zero - offset.dot<3>(direction);
  hkVector4f projected;
  projected.setAddMul(offset, direction, t);
  const hkSimdFloat32 radius = sphere.getComponent<3>();
  hkSimdFloat32 disc;
  disc.setSub(radius * radius, projected.lengthSquared<3>());
  if (disc.isGreaterEqual(zero)) {
    const hkSimdFloat32 halfWidth = disc.sqrt();
    lo = t - halfWidth;
    hi = t + halfWidth;
    return true;
  }
  return false;
}

// src: PC_PDB_2019 0x14181b900
bool _intersectDiscDisc(const hkVector4f& sphereA, const hkVector4f& normalA,
                        const hkVector4f& sphereB, const hkVector4f& normalB) {
  hkSimdFloat32 zero;
  zero.setZero();
  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
  const hkSimdFloat32 det = one - cosAngle * cosAngle;
  if (!det.isGreater(zero))
    return false;

  hkSimdFloat32 invDet;
  invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
  const hkSimdFloat32 planeA = sphereA.dot<3>(normalA);
  const hkSimdFloat32 planeB = sphereB.dot<3>(normalB);
  hkVector4f origin;
  origin.setMul(normalA, planeA + cosAngle * planeB);
  origin.addMul(normalB, planeB + cosAngle * planeA);

  hkVector4f direction;
  direction.setCross(normalA, normalB);
  direction.mul(invDet.sqrt());
  origin.mul(invDet);

  hkSimdFloat32 loA, hiA, loB, hiB;
  if (clipLineToSphere(sphereA, origin, direction, loA, hiA) &&
      clipLineToSphere(sphereB, origin, direction, loB, hiB)) {
    return !(loA > hiB || loB > hiA);
  }
  return false;
}
}   // namespace f4m_14181b900

// @f4 0x14181bbd0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14181bbd0 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;

// src: PC_PDB_2019 0x14181bbd0
void _intersectPlanes(const hkVector4f *planes, int indexA, int indexB,
                      int indexC, const hkVector4f &crossBC,
                      const hkVector4f &crossCA, const hkVector4f &crossAB,
                      int numPlanes, const hkSimdFloat32 &distanceTolerance,
                      hkArrayBase<hkVector4f> &pointsOut) {
  hkSimdFloat32 det = crossAB.dot<3>(planes[indexC]);
  hkSimdFloat32 magnitude;
  magnitude.setAbs(det);
  if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    const hkSimdFloat32 invDet = det.reciprocal();
    hkVector4f termA = crossBC;
    termA.mul(planes[indexA].getComponent<3>());
    hkVector4f termB = crossCA;
    termB.mul(planes[indexB].getComponent<3>());
    hkVector4f termC;
    termC.setMul(planes[indexC].getComponent<3>(), crossAB);
    hkVector4f point;
    point.setAdd(termA, termB);
    point.add(termC);
    point.mul(-invDet);
    int i = 0;
    for (; i < indexA; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexB; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexC; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < numPlanes; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    pointsOut._pushBack(DAT_14382a4c8, point);
  }
}
}   // namespace f4m_14181bbd0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14181be60
namespace f4m_14181be60 {
struct hkgpConvexHull;
struct hkgpConvexHull_Triangle;
struct hkgpConvexHull_Vertex;

struct hkgpConvexHull_TriangleData {
    uint64_t pad00[2];
    hkgpConvexHull_Vertex* vertices[2];
    uint64_t pad20;
    uint64_t pad28;
};

struct hkgpConvexHull_EdgeList {
    uint32_t* data;
    int32_t count;
};

extern "C" int32_t FUN_141819690(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle);
extern "C" int32_t FUN_141819460(hkgpConvexHull* hull, const hkgpConvexHull_Vertex* vertex);

// src: PC_PDB_2019 0x14181be60
void FUN_14181be60(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle, hkgpConvexHull_EdgeList* edgesOut)
{
    const hkgpConvexHull_TriangleData* tri = (const hkgpConvexHull_TriangleData*)triangle;
    int32_t planeA = FUN_141819690(hull, (const hkgpConvexHull_Triangle*)((uint64_t)tri->pad28 & 0xfffffffffffffffcULL));
    int32_t planeB = FUN_141819690(hull, triangle);
    if (planeB == planeA)
        return;

    int32_t indexA = FUN_141819460(hull, tri->vertices[0]);
    int32_t indexB = FUN_141819460(hull, tri->vertices[1]);
    uint32_t edge;
    if ((uint32_t)indexA < (uint32_t)indexB)
        edge = ((uint32_t)indexA << 16) | (uint16_t)indexB;
    else
        edge = ((uint32_t)indexB << 16) | (uint16_t)indexA;

    int32_t count = edgesOut->count;
    int32_t seen = 0;
    int64_t index = 0;
    if (count > 0) {
        uint32_t* item = edgesOut->data;
        while (index < count) {
            if (*item == edge) {
                if (seen != -1)
                    return;
                break;
            }
            ++index;
            ++seen;
            ++item;
        }
    }
    edgesOut->data[count] = edge;
    ++edgesOut->count;
}
}   // namespace f4m_14181be60

// @f4 0x14181bf20
namespace f4m_14181bf20 {
class hkgpConvexHull {
public:
    struct Vertex;
    struct Triangle {
        uintptr_t bookkeeping[3];
        Vertex* vertices[3];
        uintptr_t adjacent[3];
    };
    int getIndex(const Vertex*) const;
    int getPlaneIndex(const Triangle*) const;
};

void FUN_14181bf20(const hkgpConvexHull* hull, const hkgpConvexHull::Triangle* triangle, hkArray<uint32_t>* edges) {
    typedef hkgpConvexHull::Triangle Triangle;
    const Triangle* adjacent = reinterpret_cast<const Triangle*>(triangle->adjacent[0] & ~uintptr_t(3));
    const int otherPlane = hull->getPlaneIndex(adjacent);
    if (hull->getPlaneIndex(triangle) == otherPlane)
        return;
    uint32_t a = hull->getIndex(triangle->vertices[0]);
    uint32_t b = hull->getIndex(triangle->vertices[1]);
    uint32_t key = a < b ? (a << 16) | uint16_t(b) : (b << 16) | uint16_t(a);
    if (edges->indexOf(key) == -1)
        edges->pushBackUnchecked(key);
}
}   // namespace f4m_14181bf20

// @f4 0x14181bfe0
namespace f4m_14181bfe0 {
struct Hull_14181bfe0;
struct Vertex_14181bfe0;

struct Triangle_14181bfe0 {
    void* unk00;
    void* unk08;
    Vertex_14181bfe0* vertexA;
    void* unk18;
    Vertex_14181bfe0* vertexB;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct EdgeList_14181bfe0 {
    int* edges;
    int count;
    int indexOf(const int& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0) endIdx = count;
        for (int i = startIdx; i < endIdx; ++i)
            if (edges[i] == t) return i;
        return -1;
    }
    void pushBackUnchecked(const int& e) { edges[count] = e; count++; }
};

int FUN_141819690(const Hull_14181bfe0* hull, const Triangle_14181bfe0* triangle);
int FUN_141819460(const Hull_14181bfe0* hull, const Vertex_14181bfe0* vertex);

// src: PC_PDB_2019 0x14181bfe0
void FUN_14181bfe0(const Hull_14181bfe0* hull, const Triangle_14181bfe0* triangle, EdgeList_14181bfe0* edgesOut)
{
    const Triangle_14181bfe0* linkedTriangle = (const Triangle_14181bfe0*)((uintptr_t)triangle->unk38 & ~(uintptr_t)3);
    int linkedPlane = FUN_141819690(hull, linkedTriangle);
    int ownPlane = FUN_141819690(hull, triangle);
    if (ownPlane == linkedPlane)
        return;

    int firstIndex = FUN_141819460(hull, triangle->vertexB);
    int secondIndex = FUN_141819460(hull, triangle->vertexA);
    int edge = (unsigned)firstIndex < (unsigned)secondIndex ? ((firstIndex << 16) | (secondIndex & 0xffff)) : ((secondIndex << 16) | (firstIndex & 0xffff));

    if (edgesOut->indexOf(edge) == -1)
        edgesOut->pushBackUnchecked(edge);
}
}   // namespace f4m_14181bfe0
