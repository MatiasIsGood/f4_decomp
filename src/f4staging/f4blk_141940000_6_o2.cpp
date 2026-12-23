// src/f4staging/f4blk_141940000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141946180
namespace f4m_141946180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_141946400(Object*, void*);

void FUN_141946180(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_141946400(apArg1, apArg1->m0);
        apArg1->m0 = 0;
    }
}
}   // namespace f4m_141946180

// @f4 0x1419461b0
namespace f4m_1419461b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419461b0)

struct hkMemoryAllocator_1419461b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419461b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419461b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419461b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419461b0<Elem_1419461b0>;
}   // namespace f4m_1419461b0

// @f4 0x1419462f0
namespace f4m_1419462f0 {
// src: PC_PDB_2019 0x1419462f0
// hkArray<char, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

// The engine's allocator instances.
extern hkMemoryAllocator DAT_14382a4d0;
extern hkMemoryAllocator DAT_14382a4d0;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(DAT_14382a4d0, i, t, count);
}

template void hkArray<char, hkContainerHeapAllocator>::insertAt(int i, char const* t, int count);
}   // namespace f4m_1419462f0

// @f4 0x141946330
namespace f4m_141946330 {
// FUN_141946330: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141946330(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141946330(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141946330(const uint64_t& t);
}   // namespace f4m_141946330

// @f4 0x141946400
namespace f4m_141946400 {
namespace hkXmlParser
{
    struct Node : hkReferencedObject {};
}

// src: PC_PDB_2019 0x141946400
class hkTree
{
public:
    struct Node
    {
        Node* m_firstChild;
        Node* m_nextSibling;
        Node* m_parent;
        void* m_value;
    };

    Node* m_root;

    void remove(Node* iter);
};

void hkTree::remove(Node* iter)
{
    Node* node = iter;
    Node* parent = iter->m_parent;
    if (parent)
    {
        if (parent->m_firstChild == iter)
        {
            parent->m_firstChild = 0;
        }
        else
        {
            Node* child = parent->m_firstChild;
            while (child->m_nextSibling != iter)
            {
                child = child->m_nextSibling;
            }
            child->m_nextSibling = iter->m_nextSibling;
        }
        iter->m_parent = 0;
    }

    for (;;)
    {
        Node* child = node->m_firstChild;
        while (child)
        {
            node = child;
            child = child->m_firstChild;
        }

        Node* next = node->m_nextSibling;
        if (!next)
        {
            next = node->m_parent;
        }
        if (node->m_parent)
        {
            node->m_parent->m_firstChild = 0;
        }

        hkXmlParser::Node* value = static_cast<hkXmlParser::Node*>(node->m_value);
        if (value)
        {
            value->removeReference();
        }
        node->m_value = 0;

        hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));

        node = next;
        if (!node)
        {
            break;
        }
    }
}
}   // namespace f4m_141946400

// @f4 0x141946520
namespace f4m_141946520 {
void FUN_141946520(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141946520

// @f4 0x141946550
namespace f4m_141946550 {
// src: PC_PDB_2019 0x141946550  hkXmlParser::Node* hkRefPtr<hkXmlParser::Node>::val() const
struct FUN_141946550
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_141946550::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141946550

// @f4 0x141946560
namespace f4m_141946560 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141946560(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141946560

// @f4 0x141946580
namespace f4m_141946580 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141946580(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141946580

// @f4 0x1419465b0
namespace f4m_1419465b0 {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 FUN_1419465b0(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace f4m_1419465b0

// @f4 0x1419465d0
namespace f4m_1419465d0 {
// src: PC_PDB_2019 0x1419465d0
class hkcdWingedEdge {
public:
    static void codeEnd();
};

void hkcdWingedEdge::codeEnd()
{
}
}   // namespace f4m_1419465d0

// @f4 0x1419465e0
namespace f4m_1419465e0 {
// src: PC_PDB_2019 0x1419465e0
class hkcdWingedEdge {
public:
    static void FUN_1419465e0();
};

void hkcdWingedEdge::FUN_1419465e0()
{
}
}   // namespace f4m_1419465e0

// @f4 0x1419465f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419465f0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkcdWingedEdge
{
public:
    struct Triangle;

    struct WingedEdgeVertex
    {
        hkVector4f m_position;
    };

    struct Edge
    {
        WingedEdgeVertex* m_start;
        Edge* m_twin;
        Triangle* m_triangle;
        Edge* m_next;
    };

    struct Triangle
    {
        void calculateTriangleData();

        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
    };
};

// src: PC_PDB_2019 0x1419465f0
void hkcdWingedEdge::Triangle::calculateTriangleData()
{
    const hkVector4f& first = m_edge[0].m_start->m_position;
    const hkVector4f& v1 = m_edge[1].m_start->m_position;
    const hkVector4f& v2 = m_edge[2].m_start->m_position;
    hkVector4f a;
    a.setSub(first, v1);
    hkVector4f b;
    b.setSub(v1, v2);

    hkVector4f normal;
    normal.setCross(a, b);
    normal.normalize<3>();
    m_normal = normal;
    normal.dot<3>(first).store<1>(&m_distanceToOrigin);
}
}   // namespace f4m_1419465f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419466a0
namespace f4m_1419466a0 {
// src: PC_PDB_2019 0x1419466a0. Edge and vertex fields are named for their geometric roles.
class hkcdWingedEdge
{
public:
    struct Edge;
    struct Triangle;

    struct SupportVertex
    {
        hkVector4f m_position;
        hkVector4f m_supportA;
        hkVector4f m_supportB;
        Edge* m_edge;
    };

    struct Edge
    {
        SupportVertex* m_start;
        Edge* m_next;
        Edge* m_twin;
        Triangle* m_triangle;
    };

    struct Triangle
    {
        enum TriangleState
        {
            UNVISITED = 0,
            VISITED = 3
        };

        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
        TriangleState m_state;
    };

    Triangle* findTriangleNearestOrigin(Triangle* triangleOnNearestPlane);

private:
    void resetTriangleAndVertexStates()
    {
        for (int i = 0; i < m_numTriangles; ++i)
        {
            m_triangles[i].m_state = Triangle::UNVISITED;
        }
        for (int i = 0; i < m_numVertices; ++i)
        {
            m_vertex[i].m_edge = nullptr;
        }
    }

    hkPadSpu<float> m_toleranceBorder;
    hkPadSpu<float> m_previousMinimumDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangle;
    hkPadSpu<int> m_numTriangles;
    SupportVertex m_vertex[55];
    Triangle* m_freeTriangle[100];
    Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1419466a0
hkcdWingedEdge::Triangle* hkcdWingedEdge::findTriangleNearestOrigin(Triangle* triangleOnNearestPlane)
{
    resetTriangleAndVertexStates();

    Triangle* nearestTriangle = triangleOnNearestPlane;
    Edge* goodEdge = nullptr;
    hkBool failed = false;
    int e;
    do
    {
        if (failed)
        {
            break;
        }

        nearestTriangle->m_state = Triangle::VISITED;
        for (e = 0; e < 3; ++e)
        {
            if (&nearestTriangle->m_edge[e] == goodEdge)
            {
                continue;
            }

            hkVector4f edgeNormal;
            const hkVector4f& start = nearestTriangle->m_edge[e].m_start->m_position;
            hkSimdFloat32 tol;
            hkVector4f edgeVector;
            edgeVector.setSub(nearestTriangle->m_edge[e].m_next->m_start->m_position, start);
            hkVector4f edgeComponentsSquared;
            edgeComponentsSquared.setMul(edgeVector, edgeVector);
            edgeNormal.setCross(edgeVector, nearestTriangle->m_normal);
            const hkSimdFloat32 distanceToEdge = edgeNormal.dot<3>(start);
            const hkSimdFloat32 edgeLengthSquared = edgeComponentsSquared.horizontalAdd<3>();
            tol.setFromFloat(-1.0e-5f * 1.0e-5f);
            hkSimdFloat32 absDistanceToEdge;
            absDistanceToEdge.setAbs(distanceToEdge);

            if (distanceToEdge * absDistanceToEdge < edgeLengthSquared * tol)
            {
                Triangle* neighbourTriangle = nearestTriangle->m_edge[e].m_twin->m_triangle;
                if (triangleOnNearestPlane->m_distanceToOrigin > 0.0f &&
                    triangleOnNearestPlane->m_distanceToOrigin * 0.9f > neighbourTriangle->m_distanceToOrigin)
                {
                    continue;
                }

                goodEdge = nearestTriangle->m_edge[e].m_twin;
                failed = neighbourTriangle->m_state == Triangle::VISITED;
                nearestTriangle = neighbourTriangle;
                break;
            }
        }
    } while (e != 3);

    return nearestTriangle;
}
}   // namespace f4m_1419466a0

// @f4 0x141946850
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141946850 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkcdVertex : public hkVector4f {};

class hkcdWingedEdge {
public:
  struct WingVertex;
  struct Triangle;
  struct Edge {
    WingVertex *m_vertex;
    Edge *m_next;
    Edge *m_neighbour;
    Triangle *m_triangle;
  };
  struct WingVertex {
    hkVector4f m_position;
    hkcdVertex m_pointAinA, m_pointBinX;
    hkPadSpu<Edge *> m_referee;
  };
  struct Triangle {
    hkVector4f m_normal;
    Edge m_edge[3];
    float m_distanceToOrigin;
    int m_state;
  };
  hkPadSpu<float> m_toleranceBorder, m_previousMinimumDistance;
  hkPadSpu<int> m_numVertices, m_numFreeTriangle, m_numTriangles;
  WingVertex m_vertex[55];
  Triangle *m_freeTriangle[100];
  Triangle m_triangles[100];
  static void find2ClosestMultiTriangles(hkcdWingedEdge &we0,
                                         hkcdWingedEdge &we1,
                                         hkVector4f &directionOut,
                                         Triangle *&nearestTriangle0,
                                         Triangle *&nearestTriangle1);
};

// src: PC_PDB_2019 0x141946850
void hkcdWingedEdge::find2ClosestMultiTriangles(hkcdWingedEdge &we0,
                                                hkcdWingedEdge &we1,
                                                hkVector4f &directionOut,
                                                Triangle *&nearestTriangle0,
                                                Triangle *&nearestTriangle1) {
  hkSimdFloat32 best = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  hkSimdFloat32 bestA, bestB;
  bestA.setZero();
  bestB.setZero();
  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  for (int i = we0.m_numTriangles - 1; i >= 0; --i) {
    Triangle &t0 = we0.m_triangles[i];
    hkSimdFloat32 a = hkSimdFloat32::fromFloat(t0.m_distanceToOrigin);
    const hkVector4f &n0 = t0.m_normal;
    hkSimdFloat32 aa = a * a;
    if (aa > best)
      continue;
    for (int j = we1.m_numTriangles - 1; j >= 1; --j) {
      Triangle &t1 = we1.m_triangles[j];
      hkSimdFloat32 b = hkSimdFloat32::fromFloat(t1.m_distanceToOrigin);
      hkSimdFloat32 bb = b * b;
      if (bb > best)
        continue;
      hkSimdFloat32 c = n0.dot<3>(t1.m_normal);
      if (c < -half)
        continue;
      hkSimdFloat32 da = a - b * c, db = b - a * c;
      hkSimdFloat32 w0, w1, dist;
      if (da > eps) {
        if (db > eps) {
          hkSimdFloat32 p, q;
          if (da > db) {
            hkSimdFloat32 ratio = db / da;
            w0.setReciprocal(one + ratio * c);
            w1 = w0 * ratio;
            p = w0 * a;
            q = p * ratio;
          } else {
            hkSimdFloat32 ratio = da / db;
            w1.setReciprocal(one + ratio * c);
            w0 = w1 * ratio;
            q = w1 * b;
            p = q * ratio;
          }
          p.addMul(q, c);
          const hkSimdFloat32 &projection = p;
          dist = projection * projection + (one - c * c) * q * q;
        } else {
          hkVector4fComparison active = b.greaterZero();
          w0.setSelect(active, one, half);
          w1.setSelect(active, zero, half);
          dist.setSelect(active, aa, -c * c);
        }
      } else {
        hkVector4fComparison active = a.greater(eps);
        w0.setSelect(active, zero, half);
        w1.setSelect(active, one, half);
        dist.setSelect(active, bb, -c * c);
      }
      if (dist < best) {
        nearestTriangle0 = &t0;
        nearestTriangle1 = &t1;
        bestA = w0;
        bestB = w1;
        best = dist;
      }
    }
  }
  hkSimdFloat32 positive;
  positive.setMax(zero, best);
  directionOut.setMul(nearestTriangle0->m_normal, bestA);
  directionOut.addMul(nearestTriangle1->m_normal, bestB);
  directionOut.normalize<3>();
  directionOut.setW(positive.sqrt());
}
}   // namespace f4m_141946850
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141946f00
namespace f4m_141946f00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 unknown000;
};

struct hkcdConvexPenetrationUtil;

struct Solver
{
    virtual void unknown000();
    virtual void unknown008(uint64_t second, const hkVector4f& point,
                            uint64_t fourth, hkcdConvexPenetrationUtil* fifth,
                            hkVector4f* sixth, hkVector4f* seventh,
                            hkVector4f* eighth);
};

struct hkcdConvexPenetrationUtil
{
    uint8_t unknown000[0x50];
    Solver* unknown050;
    uint8_t unknown058[0x18];
    uint64_t unknown070;
    uint64_t unknown078;
};

namespace hkcdWingedEdge
{
    struct Vertex
    {
        hkVector4f unknown000;
        hkVector4f unknown010;
        hkVector4f unknown020;
    };
}

void FUN_141946f00(hkcdConvexPenetrationUtil* object, const hkVector4f& point,
                   hkcdWingedEdge::Vertex* vertex)
{
    hkVector4f firstPoint;
    hkVector4f secondPoint;
    object->unknown050->unknown008(object->unknown070, point, object->unknown078,
                                   object, &vertex->unknown010, &secondPoint,
                                   &firstPoint);
    vertex->unknown000.unknown000 = _mm_sub_ps(vertex->unknown010.unknown000,
                                               firstPoint.unknown000);
    vertex->unknown020.unknown000 = _mm_shuffle_ps(
        firstPoint.unknown000,
        _mm_unpackhi_ps(firstPoint.unknown000, secondPoint.unknown000),
        0xc4);
}
}   // namespace f4m_141946f00

// @f4 0x141946f80
namespace f4m_141946f80 {
class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

template <class T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu& operator=(const hkPadSpu& other)
    {
        m_storage = other.m_storage;
        return *this;
    }
};

namespace hkcdWingedEdge {
    struct Edge;

    struct Vertex {
        hkVector4f m_position;
        hkVector4f m_pointAinA;
        hkVector4f m_pointBinX;
        hkPadSpu<Edge*> m_referee;
    };
}

// Sum of the x, y and z products, splatted to every lane.
inline __m128 DotXYZ(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 x = _mm_shuffle_ps(product, product, 0x00);
    __m128 y = _mm_shuffle_ps(product, product, 0x55);
    __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

class hkcdConvexPenetrationUtil {
public:
    hkSimdFloat32 findBestProjection(const hkVector4f& direction, const hkVector4f& from, hkcdWingedEdge::Vertex& result);
    void getPointForSimplex(const hkVector4f& direction, hkcdWingedEdge::Vertex* __restrict vertexOut);
};

// Finds the support vertices along the direction and its negation and keeps the one projecting further from the point.
// src: PC_PDB_2019 0x141946f80
hkSimdFloat32 hkcdConvexPenetrationUtil::findBestProjection(const hkVector4f& direction, const hkVector4f& from, hkcdWingedEdge::Vertex& result)
{
    hkVector4f negDirection;
    __m128i signMask = _mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0);
    negDirection.m_quad = _mm_xor_ps(_mm_castsi128_ps(signMask), direction.m_quad);

    hkcdWingedEdge::Vertex candidate;
    getPointForSimplex(direction, &candidate);
    getPointForSimplex(negDirection, &result);

    __m128 projection = DotXYZ(_mm_sub_ps(candidate.m_position.m_quad, from.m_quad), direction.m_quad);
    __m128 negProjection = DotXYZ(_mm_sub_ps(result.m_position.m_quad, from.m_quad), negDirection.m_quad);

    hkSimdFloat32 best;
    best.m_real = _mm_max_ps(projection, negProjection);
    if (_mm_ucomilt_ss(negProjection, projection))
        result = candidate;
    return best;
}
}   // namespace f4m_141946f80
