// src/f4staging/f4blk_141800000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141801270
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141801270 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkcdVertex : public hkVector4f {};

class hkcdGskBase {
public:
    class ShapeInterface {
    public:
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(const void* shapeA, const hkVector4f& directionA,
                                           const void* shapeB, const hkTransformf& bToA,
                                           hkcdVertex* supportA, hkcdVertex* supportB,
                                           hkcdVertex* supportBInA) const = 0;
    };
};

namespace hkcdGsk {
struct GetClosestPointOutput {
    hkSimdFloat32 m_distance;
    hkVector4f m_normal;
    hkVector4f m_position;
};
}

// src: PC_PDB_2019 0x141801270
void hkcdCvxCvxDistByHeuristicSampling(const hkcdGskBase::ShapeInterface* shapeInterface,
                                     const void* shapeA, const void* shapeB, const hkTransformf& bToA,
                                     hkcdVertex* closestA, hkcdVertex* closestB,
                                     hkcdGsk::GetClosestPointOutput& output)
{
    hkVector4f direction0 = hkVector4f::getConstant<HK_QUADREAL_1000>();
    hkVector4f direction1 = hkVector4f::getConstant<HK_QUADREAL_0100>();
    hkVector4f direction2 = hkVector4f::getConstant<HK_QUADREAL_0010>();
    hkVector4f direction3 = hkVector4f::getConstant<HK_QUADREAL_MINUS1>();
    direction3.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkVector4f bestDirection = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
    hkcdVertex bestA, bestB;
    bestA.setZero();
    bestB.setZero();

    const __m128 directionSignBits = _mm_castsi128_ps(_mm_shuffle_epi32(
        _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), _MM_SHUFFLE(0, 0, 0, 0)));
    for (int refinement = 0;; ++refinement) {
        for (int sample = 0; sample < 4; ++sample) {
            hkVector4f supportDirection;
            supportDirection.m_quad = _mm_xor_ps(directionSignBits, direction0.m_quad);
            hkcdVertex supportA, supportBInA, supportB;
            shapeInterface->getSupportingVertices(shapeA, supportDirection, shapeB, bToA,
                                                  &supportA, &supportB, &supportBInA);
            hkVector4f separation;
            separation.setSub(supportA, supportBInA);
            const hkSimdFloat32 distance = separation.dot<3>(direction0);
            if (distance > bestDirection.getComponent<3>()) {
                bestB = supportB;
                bestDirection.setXYZ_W(direction0, distance);
                bestA = supportA;
            }
            direction0 = direction1;
            direction1 = direction2;
            direction2 = direction3;
        }
        if (refinement >= 20) {
            break;
        }

        // Use the longer of the two perpendiculars in the XY and XZ planes.
        hkVector4f xyz;
        xyz.setXYZ_0(bestDirection);
        hkVector4f inXZ, inXY;
        inXY.setPermutation<hkVectorPermutation::YXWW>(xyz);
        inXZ.setPermutation<hkVectorPermutation::ZWXW>(xyz);
        const hkSimdFloat32 xyLength = bestDirection.lengthSquared<2>();
        const hkSimdFloat32 xzLength = inXZ.lengthSquared<4>();
        const hkVector4fComparison useXZ = xyLength.less(xzLength);
        const __m128 xSignBit = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
        inXZ.m_quad = _mm_xor_ps(xSignBit, inXZ.m_quad);
        inXY.m_quad = _mm_xor_ps(xSignBit, inXY.m_quad);
        hkVector4f tangent;
        tangent.setSelect(useXZ, inXZ, inXY);
        tangent.normalize<3>();
        hkVector4f bitangent;
        bitangent.setCross(bestDirection, tangent);
        tangent.mul(step);
        bitangent.mul(step);
        direction0.setAdd(tangent, bestDirection);
        direction1.setSub(bestDirection, tangent);
        direction2.setAdd(bitangent, bestDirection);
        direction3.setSub(bestDirection, bitangent);
        const hkSimdFloat32 inverseLength = direction0.lengthInverse<3>();
        step.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        direction0.mul(inverseLength);
        direction1.mul(inverseLength);
        direction2.mul(inverseLength);
        direction3.mul(inverseLength);
    }

    *closestA = bestA;
    *closestB = bestB;
    output.m_normal = bestDirection;
    output.m_position = bestA;
    output.m_distance = bestDirection.getComponent<3>();
}
}   // namespace f4m_141801270
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418016d0
namespace f4m_1418016d0 {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	struct Triangle;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_vertexA;
		hkcdVertex m_vertexB;
		Triangle* m_triangle;
	};

	void init(const hkcdVertex* AinA, const hkcdVertex* BinA, const hkVector4f* simplex);

protected:
	void addTetrahedron();

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
};

// src: PC_PDB_2019 0x1418016d0
void hkcdWingedEdge::init(const hkcdVertex* AinA, const hkcdVertex* BinA, const hkVector4f* simplex)
{
	m_numVertices = 4;
	Vertex* __restrict v = m_vertex;
	for (int i = 0; i < 4; i++)
	{
		v[i].m_vertexA = AinA[i];
		v[i].m_vertexB = BinA[i];
		v[i].m_position = simplex[i];
		v[i].m_triangle = nullptr;
	}
	addTetrahedron();
	m_numFreeTriangle = 0;
}
}   // namespace f4m_1418016d0

// @f4 0x1418017a0
namespace f4m_1418017a0 {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	enum WingedEdgeStatus
	{
		WINGED_EDGE_OK = 0,
		WINGED_EDGE_FAILED = 2
	};

	struct Triangle;
	struct Edge;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_pointAinA;
		hkcdVertex m_pointBinX;
		Edge* m_referee;
	};

	struct Edge
	{
		Vertex* m_vertex;
		Edge* m_next;
		Edge* m_neighbour;
		Triangle* m_triangle;
	};

	struct Triangle
	{
		enum TriangleState
		{
			TRIANGLE_STATE_NONE = 0
		};

		hkVector4f m_normal;
		Edge m_edge[3];
		float m_distanceToOrigin;
		TriangleState m_state;
		hkUint8 m_pad78[0x80 - 0x78];
	};

protected:
	WingedEdgeStatus initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v);

	__forceinline hkBool32 calculateTriangleDataWithCheck(Triangle* t, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2)
	{
		hkVector4f e0; e0.setSub(p0, p1);
		hkVector4f e1; e1.setSub(p1, p2);
		hkVector4f normal; normal.setCross(e0, e1);
		if (normal.lengthSquared<3>().isGreaterZero())
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			const hkSimdFloat32 d = p0.dot<3>(normal);
			d.store<1>(&t->m_distanceToOrigin);
			t->m_normal = normal;
			return true;
		}
		return false;
	}

	__forceinline void resetTriangleAndVertexStates()
	{
		for (int i = 0; i < m_numTriangles; i++)
		{
			m_triangles[i].m_state = Triangle::TRIANGLE_STATE_NONE;
		}
		for (int i = 0; i < m_numVertices; i++)
		{
			m_vertex[i].m_referee = nullptr;
		}
	}

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
	Triangle* m_freeTriangle[100];
	Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1418017a0
hkcdWingedEdge::WingedEdgeStatus hkcdWingedEdge::initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v)
{
	Edge* currentEdge = edgeChain;
	for (int i = 0; i < numTriangles; i++)
	{
		if (!currentEdge)
		{
			return WINGED_EDGE_FAILED;
		}
		Triangle* currentT = newTriangles[i];
		Triangle* nextT = (i + 1 < numTriangles) ? newTriangles[i + 1] : newTriangles[0];

		currentT->m_edge[0].m_triangle = currentT;
		currentT->m_edge[0].m_next = &currentT->m_edge[1];
		currentT->m_edge[1].m_triangle = currentT;
		currentT->m_edge[1].m_next = &currentT->m_edge[2];
		currentT->m_edge[2].m_triangle = currentT;
		currentT->m_edge[2].m_next = &currentT->m_edge[0];

		Vertex* v1 = currentEdge->m_next->m_vertex;
		Vertex* v2 = currentEdge->m_vertex;
		Vertex* v3 = v;
		currentT->m_edge[0].m_vertex = v1;
		currentT->m_edge[1].m_vertex = v2;
		currentT->m_edge[2].m_vertex = v3;

		currentEdge->m_neighbour = &currentT->m_edge[0];
		currentT->m_edge[0].m_neighbour = currentEdge;
		nextT->m_edge[1].m_neighbour = &currentT->m_edge[2];
		currentT->m_edge[2].m_neighbour = &nextT->m_edge[1];

		if (!calculateTriangleDataWithCheck(currentT, v1->m_position, v2->m_position, v3->m_position))
		{
			return WINGED_EDGE_FAILED;
		}

		Edge* nextEdge = currentEdge->m_next->m_vertex->m_referee;
		currentEdge->m_next->m_vertex->m_referee = nullptr;
		currentEdge = nextEdge;
	}

	resetTriangleAndVertexStates();
	return (edgeChain != currentEdge) ? WINGED_EDGE_FAILED : WINGED_EDGE_OK;
}
}   // namespace f4m_1418017a0

// @f4 0x1418019d0
namespace f4m_1418019d0 {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	enum WingedEdgeStatus
	{
		WINGED_EDGE_OK = 0,
		WINGED_EDGE_FAILED = 2
	};

	struct Triangle;
	struct Edge;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_pointAinA;
		hkcdVertex m_pointBinX;
		Edge* m_referee;
	};

	struct Edge
	{
		Vertex* m_vertex;
		Edge* m_next;
		Edge* m_neighbour;
		Triangle* m_triangle;
	};

	struct Triangle
	{
		enum TriangleState
		{
			TRIANGLE_STATE_NONE = 0
		};

		hkVector4f m_normal;
		Edge m_edge[3];
		float m_distanceToOrigin;
		TriangleState m_state;
		hkUint8 m_pad78[0x80 - 0x78];
	};

public:
	WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView);

	__forceinline WingedEdgeStatus initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v)
{
		Edge* currentEdge = edgeChain;
		for (int i = 0; i < numTriangles; i++)
		{
			if (!currentEdge)
			{
				return WINGED_EDGE_FAILED;
			}
			Triangle* currentT = newTriangles[i];
			Triangle* nextT = (i + 1 < numTriangles) ? newTriangles[i + 1] : newTriangles[0];
	
			currentT->m_edge[0].m_triangle = currentT;
			currentT->m_edge[0].m_next = &currentT->m_edge[1];
			currentT->m_edge[1].m_triangle = currentT;
			currentT->m_edge[1].m_next = &currentT->m_edge[2];
			currentT->m_edge[2].m_triangle = currentT;
			currentT->m_edge[2].m_next = &currentT->m_edge[0];
	
			Vertex* v1 = currentEdge->m_next->m_vertex;
			Vertex* v2 = currentEdge->m_vertex;
			Vertex* v3 = v;
			currentT->m_edge[0].m_vertex = v1;
			currentT->m_edge[1].m_vertex = v2;
			currentT->m_edge[2].m_vertex = v3;
	
			currentEdge->m_neighbour = &currentT->m_edge[0];
			currentT->m_edge[0].m_neighbour = currentEdge;
			nextT->m_edge[1].m_neighbour = &currentT->m_edge[2];
			currentT->m_edge[2].m_neighbour = &nextT->m_edge[1];
	
			if (!calculateTriangleDataWithCheck(currentT, v1->m_position, v2->m_position, v3->m_position))
			{
				return WINGED_EDGE_FAILED;
			}
	
			Edge* nextEdge = currentEdge->m_next->m_vertex->m_referee;
			currentEdge->m_next->m_vertex->m_referee = nullptr;
			currentEdge = nextEdge;
		}
	
		resetTriangleAndVertexStates();
		return (edgeChain != currentEdge) ? WINGED_EDGE_FAILED : WINGED_EDGE_OK;
	}

	__forceinline void allocateTriangles(Triangle** triangles, int numTriangles)
	{
		int numAllocated = 0;
		for (int f = m_numFreeTriangle - 1; numTriangles && f >= 0; f--)
		{
			triangles[numAllocated] = m_freeTriangle[f];
			m_numFreeTriangle--;
			numAllocated++;
			numTriangles--;
		}
		for (int j = 0; j < numTriangles; j++)
		{
			const int idx = m_numTriangles++;
			triangles[numAllocated++] = &m_triangles[idx];
		}
	}

	__forceinline hkBool32 calculateTriangleDataWithCheck(Triangle* t, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2)
	{
		hkVector4f e0; e0.setSub(p0, p1);
		hkVector4f e1; e1.setSub(p1, p2);
		hkVector4f normal; normal.setCross(e0, e1);
		if (normal.lengthSquared<3>().isGreaterZero())
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			const hkSimdFloat32 d = p0.dot<3>(normal);
			d.store<1>(&t->m_distanceToOrigin);
			t->m_normal = normal;
			return true;
		}
		return false;
	}

	__forceinline void resetTriangleAndVertexStates()
	{
		for (int i = 0; i < m_numTriangles; i++)
		{
			m_triangles[i].m_state = Triangle::TRIANGLE_STATE_NONE;
		}
		for (int i = 0; i < m_numVertices; i++)
		{
			m_vertex[i].m_referee = nullptr;
		}
	}

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
	Triangle* m_freeTriangle[100];
	Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1418019d0
hkcdWingedEdge::WingedEdgeStatus hkcdWingedEdge::patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView)
{
	Triangle* newTriangles[100];
	allocateTriangles(newTriangles, chainLength);
	WingedEdgeStatus status = initializePolytopeExpansion(newTriangles, chainLength, edgeChain, pointOfView);
	return status;
}
}   // namespace f4m_1418019d0

// @f4 0x141801c80
namespace f4m_141801c80 {
class Quad_141801c80
{
public:
    void operator=(const Quad_141801c80& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class SupportPoint_141801c80 : public Quad_141801c80
{
};

class Transform_141801c80;

class ShapeInterface_141801c80
{
public:
    virtual void unk00() const = 0;
    virtual void unk08(const void* shapeA, const Quad_141801c80& directionA, const void* shapeB,
                                       const Transform_141801c80& aTb, SupportPoint_141801c80& vertexAinA,
                                       SupportPoint_141801c80& vertexBinB, Quad_141801c80& vertexBinA) const = 0;
};

struct Sample_141801c80
{
    SupportPoint_141801c80 m_vertexAinA;
    SupportPoint_141801c80 m_vertexBinB;
    Quad_141801c80 m_separatingNormalA;
};

// src: PC_PDB_2019 0x141801c80
void FUN_141801c80(Sample_141801c80* self, const ShapeInterface_141801c80* shapeInterface, const void* shapeA,
                   const void* shapeB, const Transform_141801c80& aTb, const Quad_141801c80& direction)
{
    Quad_141801c80 negDir;
    negDir.m_quad = _mm_xor_ps(direction.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));
    SupportPoint_141801c80 vertexAinA;
    SupportPoint_141801c80 vertexBinB;
    Quad_141801c80 vertexBinA;
    shapeInterface->unk08(shapeA, negDir, shapeB, aTb, vertexAinA, vertexBinB, vertexBinA);
    __m128 diffInA = _mm_sub_ps(vertexAinA.m_quad, vertexBinA.m_quad);
    __m128 x2 = _mm_mul_ps(diffInA, direction.m_quad);
    __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
    __m128 z = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 dist = _mm_add_ps(z, xySum);
    __m128 w = _mm_shuffle_ps(self->m_separatingNormalA.m_quad, self->m_separatingNormalA.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    if (_mm_ucomigt_ss(dist, w))
    {
        self->m_separatingNormalA.m_quad = _mm_shuffle_ps(direction.m_quad, _mm_unpackhi_ps(direction.m_quad, dist), _MM_SHUFFLE(3, 0, 1, 0));
        self->m_vertexAinA = vertexAinA;
        self->m_vertexBinB = vertexBinB;
    }
}
}   // namespace f4m_141801c80
