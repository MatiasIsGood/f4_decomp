// src/f4staging/f4blk_141960000_e_o2_mhkmasktocmpfdat142de0cf0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142de0cf0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142de0cf0[16*4]; }

// @f4 0x14196ec90
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14196ec90 {
// This unit's copy of the comparison mask table.
#define HK_MASKTOCMP_F DAT_142de0cf0


// src: PC_PDB_2019 0x14196ec90
struct hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad00[0x20];
		hkVector4f m_position;
	};

	struct Triangle
	{
		hkUint8 m_pad00[0x10];
		Vertex* m_vertices[3];

		Vertex* vertex(int i) const { return m_vertices[i]; }
	};
};

struct hkgpMesh
{
	struct IConvexOverlap
	{
		struct IConvexShape
		{
			virtual ~IConvexShape() {}
			virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const = 0;
		};
	};

	struct TriangleShape : public IConvexOverlap::IConvexShape
	{
		hkgpMeshBase::Triangle* m_triangle;

		virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const;
	};
};

// Picks the triangle corner farthest along the direction; its index goes into w.
void hkgpMesh::TriangleShape::getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const
{
	const hkVector4f vertices[3] = { m_triangle->vertex(0)->m_position, m_triangle->vertex(1)->m_position, m_triangle->vertex(2)->m_position };
	hkVector4f dots;
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(direction, vertices[0], vertices[1], vertices[2], dots);
	const int index = dots.getIndexOfMaxComponent<3>();
	out = vertices[index];
	out.setInt24W(index);
}
}   // namespace f4m_14196ec90
#pragma pop_macro("HK_MASKTOCMP_F")
