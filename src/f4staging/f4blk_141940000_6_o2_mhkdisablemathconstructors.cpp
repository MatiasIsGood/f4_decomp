// src/f4staging/f4blk_141940000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141946d90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141946d90 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdWingedEdge::addTetrahedron (0x141946d90, 320 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?addTetrahedron@hkcdWingedEdge@@IEAAXXZ
// signature:  protected: void __cdecl hkcdWingedEdge::addTetrahedron(void)
// params:     (none)
// locals:     v0, topologyDataPtr, end, t, e, i  (names only: the PDB facts carry no local types)
// inlined:    operator=, dot, setSub, hkAddByteOffset, isSignBitSet
// callee:     0x1419465f0 hkcdWingedEdge::Triangle::calculateTriangleData
// lines:      27 statement groups from the dev PDB line table (1.10.155 rva 0x1946d80, relocations only)
//   +0x00..+0x0e hkcdwingededge.cpp:93  4 ins
//   +0x0f..+0x1f hkcdwingededge.cpp:114  3 ins
//   +0x20..+0x26 hkcdwingededge.cpp:97  1 ins  INLINED hkPadSpu<int>::operator= (hkbasetypes.h)
//   +0x27..+0x2d hkcdwingededge.cpp:110  1 ins
//   +0x2e..+0x3f hkcdwingededge.cpp:114  5 ins
//   +0x40..+0x4b hkcdwingededge.cpp:116  3 ins
//   +0x4c..+0x53 hkcdwingededge.cpp:117  2 ins
//   +0x54..+0x5b hkcdwingededge.cpp:118  2 ins
//   +0x5c..+0x5f hkcdwingededge.cpp:119  1 ins
//   +0x60..+0x6f hkcdwingededge.cpp:121  3 ins
//   +0x70..+0x76 hkcdwingededge.cpp:124  2 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0x77..+0x7a hkcdwingededge.cpp:123  1 ins
//   +0x7b..+0x7d hkcdwingededge.cpp:124  1 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0x7e..+0x97 hkcdwingededge.cpp:126  6 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0x98..+0x9b hkcdwingededge.cpp:127  1 ins
//   +0x9c..+0xa7 hkcdwingededge.cpp:126  4 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0xa8..+0xb0 hkcdwingededge.cpp:114  3 ins
//   +0xb1..+0xbc hkcdwingededge.cpp:134  2 ins  calls ?calculateTriangleData@Triangle@hkcdWingedEdge@@QEAAXXZ
//   +0xbd..+0xca hkcdwingededge.cpp:137  4 ins  INLINED hkVector4f::setSub (hkssevector4.inl)
//   +0xcb..+0xe9 hkcdwingededge.cpp:138  8 ins  INLINED hkVector4f::dot (hkssevector4.inl)
//   +0xea..+0xf0 hkcdwingededge.cpp:140  3 ins  INLINED hkSimdFloat32::isSignBitSet (hkssesimdreal.inl)
//   +0xf1..+0x102 hkcdwingededge.cpp:150  3 ins
//   +0x103..+0x114 hkcdwingededge.cpp:154  3 ins
//   +0x115..+0x11f hkcdwingededge.cpp:160  2 ins
//   +0x120..+0x127 hkcdwingededge.cpp:162  2 ins  calls ?calculateTriangleData@Triangle@hkcdWingedEdge@@QEAAXXZ
//   +0x128..+0x12f hkcdwingededge.cpp:163  3 ins
//   +0x130..+0x13f hkcdwingededge.cpp:169  5 ins
//   statement order: 93 114 97 110 114 116 117 118 119 121 124 123 124 126 127 126 114 134 137 138 140 150 154 160 162 163 169
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdWingedEdge.obj  (module hkcdWingedEdge.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/Types/hkcdWingedEdge.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/types/hkcdwingededge.h:29
// types:      5 defined here, 0 forward-declared, 1 enums
// enums:      hkcdWingedEdge::Triangle::TriangleState (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// renamed:    hkcdWingedEdge::Vertex -> hkcdWingedEdge_Vertex (its bare name is also a shared-header type; nothing binds by it)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkcdVertex;
class hkcdWingedEdge;
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkcdVertex : public hkVector4f
{
public:
};
// Havok/geometry/internal/types/hkcdwingededge.h:29  (size 0x4300)
class hkcdWingedEdge
{
public:
    struct Edge;
    struct hkcdWingedEdge_Vertex;
    struct Triangle;
    // Havok/geometry/internal/types/hkcdwingededge.h:67  (size 0x40)
    struct hkcdWingedEdge_Vertex
    {
        hkVector4f m_position;   // 0x0
        hkcdVertex m_pointAinA;   // 0x10
        hkcdVertex m_pointBinX;   // 0x20
        hkPadSpu<hkcdWingedEdge::Edge *> m_referee;   // 0x30
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:77  (size 0x20)
    struct Edge
    {
        hkcdWingedEdge::hkcdWingedEdge_Vertex* m_vertex;   // 0x0
        hkcdWingedEdge::Edge* m_next;   // 0x8
        hkcdWingedEdge::Edge* m_neighbour;   // 0x10
        hkcdWingedEdge::Triangle* m_triangle;   // 0x18
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:89  (size 0x80)
    struct Triangle
    {
        enum TriangleState {};   // enumerators are not in the PDB facts
        void calculateTriangleData();   // callee 0x1419465f0
        hkVector4f m_normal;   // 0x0
        hkcdWingedEdge::Edge m_edge[3];   // 0x10
        float m_distanceToOrigin;   // 0x70
        hkcdWingedEdge::Triangle::TriangleState m_state;   // 0x74
    };
protected:
    void addTetrahedron();   // the target
public:
    hkPadSpu<float> m_toleranceBorder;   // 0x0
    hkPadSpu<float> m_previousMinimumDistance;   // 0x4
    hkPadSpu<int> m_numVertices;   // 0x8
    hkPadSpu<int> m_numFreeTriangle;   // 0xc
    hkPadSpu<int> m_numTriangles;   // 0x10
    hkcdWingedEdge::hkcdWingedEdge_Vertex m_vertex[55];   // 0x20
    hkcdWingedEdge::Triangle* m_freeTriangle[100];   // 0xde0
    hkcdWingedEdge::Triangle m_triangles[100];   // 0x1100
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdWingedEdge hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 17152 ? 1 : -1];
typedef uint8_t hkl_off0_m_toleranceBorder[offsetof(hkl_t0, m_toleranceBorder) == 0 ? 1 : -1];
typedef char hkl_off0_m_previousMinimumDistance[offsetof(hkl_t0, m_previousMinimumDistance) == 4 ? 1 : -1];
typedef char hkl_off0_m_numVertices[offsetof(hkl_t0, m_numVertices) == 8 ? 1 : -1];
typedef char hkl_off0_m_numFreeTriangle[offsetof(hkl_t0, m_numFreeTriangle) == 12 ? 1 : -1];
typedef char hkl_off0_m_numTriangles[offsetof(hkl_t0, m_numTriangles) == 16 ? 1 : -1];
typedef char hkl_off0_m_vertex[offsetof(hkl_t0, m_vertex) == 32 ? 1 : -1];
typedef char hkl_off0_m_freeTriangle[offsetof(hkl_t0, m_freeTriangle) == 3552 ? 1 : -1];
typedef char hkl_off0_m_triangles[offsetof(hkl_t0, m_triangles) == 4352 ? 1 : -1];
typedef hkcdWingedEdge::hkcdWingedEdge_Vertex hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 64 ? 1 : -1];
typedef char hkl_off1_m_position[offsetof(hkl_t1, m_position) == 0 ? 1 : -1];
typedef char hkl_off1_m_pointAinA[offsetof(hkl_t1, m_pointAinA) == 16 ? 1 : -1];
typedef uint8_t hkl_off1_m_pointBinX[offsetof(hkl_t1, m_pointBinX) == 32 ? 1 : -1];
typedef char hkl_off1_m_referee[offsetof(hkl_t1, m_referee) == 48 ? 1 : -1];
typedef hkcdVertex hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef hkcdWingedEdge::Edge hkl_t3;
typedef uint8_t hkl_size3[sizeof(hkl_t3) == 32 ? 1 : -1];
typedef char hkl_off3_m_vertex[offsetof(hkl_t3, m_vertex) == 0 ? 1 : -1];
typedef char hkl_off3_m_next[offsetof(hkl_t3, m_next) == 8 ? 1 : -1];
typedef int8_t hkl_off3_m_neighbour[offsetof(hkl_t3, m_neighbour) == 16 ? 1 : -1];
typedef char hkl_off3_m_triangle[offsetof(hkl_t3, m_triangle) == 24 ? 1 : -1];
typedef hkcdWingedEdge::Triangle hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 128 ? 1 : -1];
typedef char hkl_off4_m_normal[offsetof(hkl_t4, m_normal) == 0 ? 1 : -1];
typedef char hkl_off4_m_edge[offsetof(hkl_t4, m_edge) == 16 ? 1 : -1];
typedef char hkl_off4_m_distanceToOrigin[offsetof(hkl_t4, m_distanceToOrigin) == 112 ? 1 : -1];
typedef char hkl_off4_m_state[offsetof(hkl_t4, m_state) == 116 ? 1 : -1];

extern const int DAT_142de0b50[];

void hkcdWingedEdge::addTetrahedron()
{
	m_numTriangles = 4;
	const int* topologyDataPtr = DAT_142de0b50;
	Triangle* const end = m_triangles + 4;
	for (Triangle* __restrict t = m_triangles; t != end; ++t)
	{
		t->m_state = (Triangle::TriangleState)0;
		t->m_edge[0].m_next = &t->m_edge[1];
		t->m_edge[1].m_next = &t->m_edge[2];
		t->m_edge[2].m_next = &t->m_edge[0];
		for (Edge* e = t->m_edge; e < 3 + t->m_edge; ++e)
		{
			(&e->m_vertex)[0] = hkAddByteOffset(m_vertex, topologyDataPtr[0]);
			e->m_neighbour = hkAddByteOffset(hkAddByteOffset(m_triangles[0].m_edge, topologyDataPtr[2]), topologyDataPtr[1]);
			(&e->m_triangle)[0] = t;
			topologyDataPtr += 3;
		}
	}
	m_triangles[3].calculateTriangleData();
	hkcdWingedEdge_Vertex* __restrict v1 = &m_vertex[1];
	hkcdWingedEdge_Vertex* v0;
	v0 = &m_vertex[0];
	Triangle* t = m_triangles;
	hkVector4f v;
	v.setSub(v0->m_position, v1->m_position);
	if (!v.dot<3>(m_triangles[3].m_normal).isSignBitSet())
	{
		m_triangles[2].m_edge[0].m_vertex = v1;
		m_triangles[1].m_edge[0].m_vertex = v1;
		t->m_edge[0].m_vertex = v1;
		m_triangles[3].m_edge[0].m_vertex = v0;
		m_triangles[1].m_edge[1].m_vertex = v0;
		t->m_edge[2].m_vertex = v0;
	}

	for (int i = 3; 0 <= i; --i)
	{
		t->calculateTriangleData();
		++t;
	}
}
}   // namespace f4m_141946d90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
