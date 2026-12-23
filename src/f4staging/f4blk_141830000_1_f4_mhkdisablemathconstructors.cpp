// src/f4staging/f4blk_141830000_1_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418319c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418319c0 {
// src: PC_PDB_2019 0x1418319c0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Common/Base/Types/Geometry/hkGeometry.h (Triangle is declared POD there)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;	// HK_DECLARE_POD_TYPE()

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl createCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal radius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut);
};

// src: PC_PDB_2019 (hkArray<hkVector4f,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void FUN_141837e00(hkArray<hkVector4>* self, hkArray<hkVector4>& other);
// src: PC_PDB_2019 (hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void FUN_141837dd0(hkArray<hkGeometry::Triangle>* self, hkArray<hkGeometry::Triangle>& other);

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:688
void __cdecl hkGeometryUtils::createCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal radius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut)
{
	const int phiSamples = thetaSamples >> 1;

	hkArray<hkVector4> verts;

	// Create "transform" from start, end.
	hkTransform capsuleToLocal;

	const hkVector4& zAxis = hkVector4::getConstant<HK_QUADREAL_0010>();
	hkVector4 axis;
	axis.setSub(end, start);
	hkSimdReal height = axis.length<3>();
	if (height.isGreaterZero())
	{
		axis.normalize<3>();

		hkSimdReal axisDot; axisDot.setAbs(axis.dot<3>(zAxis));
		if (axisDot < hkSimdReal::fromFloat(1.0f - 1e-5f))
		{
			hkRotation rotation;
			hkVector4& col0 = rotation.getColumn(0);
			hkVector4& col1 = rotation.getColumn(1);
			hkVector4& col2 = rotation.getColumn(2);

			col2 = axis;
			col1.setCross(col2, zAxis);
			col1.normalize<3>();
			col0.setCross(col1, col2);
			capsuleToLocal.setRotation(rotation);
		}
		else
		{
			capsuleToLocal.setIdentity();
		}
	}
	else
	{
		capsuleToLocal.setIdentity();
	}

	// Now recenter
	{
		hkVector4 toCentre;
		toCentre.setAdd(start, end);
		toCentre.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
		capsuleToLocal.setTranslation(toCentre);
	}

	int i, j;

	hkVector4 vert;

	hkVector4 bottomInGeom; bottomInGeom.setMul(zAxis, -height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
	hkVector4 topInGeom; topInGeom.setNeg<4>(bottomInGeom);
	hkVector4 axisInGeom;
	axisInGeom.setSub(topInGeom, bottomInGeom);
	hkVector4 axisNInGeom = zAxis;
	// Q14: the game reads the 1000 constant from memory at each use (no stack copy); 2013.2 has a by-value hkVector4 normalInGeom
	const hkVector4& normalInGeom = hkVector4::getConstant<HK_QUADREAL_1000>();
	hkVector4 binormalInGeom; binormalInGeom.setMul(hkVector4::getConstant<HK_QUADREAL_0100>(), hkSimdReal::getConstant<HK_QUADREAL_MINUS1>());

	verts.reserveExactly(2 * phiSamples * thetaSamples + 2 + (heightSamples - 1) * thetaSamples);

	//
	// GET TOP VERTICES
	//
	const hkSimdReal radiusSr = hkSimdReal::fromFloat(radius);

	vert.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + radiusSr);
	vert._setTransformedPos(capsuleToLocal, vert);
	verts.pushBack(vert);

	const hkSimdReal invPhiSamples = hkSimdReal::fromInt32(phiSamples).reciprocal() * hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>();
	const hkSimdReal invThetaSamples = hkSimdReal::fromInt32(thetaSamples).reciprocal() * hkSimdReal::getConstant<HK_QUADREAL_TWO_PI>();
	for (i = phiSamples - 1; i >= 0; i--)
	{
		hkQuaternion qTop; qTop.setAxisAngle(binormalInGeom, hkSimdReal::fromInt32(i) * invPhiSamples);
		hkVector4 topElevation;
		topElevation._setRotatedDir(qTop, normalInGeom);

		for (j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationTop; rotationTop.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 topDirection;
			topDirection._setRotatedDir(rotationTop, topElevation);

			vert.setAddMul(topInGeom, topDirection, radiusSr);

			vert._setTransformedPos(capsuleToLocal, vert);

			// push back the rest of the vertices
			verts.pushBack(vert);
		}
	}

	//
	// GET MIDDLE VERTICES
	//
	const hkSimdReal invHeightSamples = hkSimdReal::fromInt32(heightSamples).reciprocal();
	for (j = heightSamples - 1; j > 0; j--)
	{
		for (i = 0; i < thetaSamples; i++)
		{
			//
			// Calculate direction vector for this angle
			//
			hkQuaternion q; q.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(i) * invThetaSamples);
			hkVector4 direction;
			direction._setRotatedDir(q, normalInGeom);

			hkVector4 s;
			s.setAddMul(bottomInGeom, axisInGeom, hkSimdReal::fromInt32(j) * invHeightSamples);

			vert.setAddMul(s, direction, radiusSr);

			vert._setTransformedPos(capsuleToLocal, vert);

			verts.pushBack(vert);
		}
	}

	//
	// GET BOTTOM VERTICES
	//
	for (i = 0; i < phiSamples; i++)
	{
		hkQuaternion qBottom; qBottom.setAxisAngle(binormalInGeom, -hkSimdReal::fromInt32(i) * invPhiSamples);
		hkVector4 bottomElevation;
		bottomElevation._setRotatedDir(qBottom, normalInGeom);

		for (j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationBottom; rotationBottom.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 bottomDirection;
			bottomDirection._setRotatedDir(rotationBottom, bottomElevation);

			vert.setAddMul(bottomInGeom, bottomDirection, radiusSr);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	vert.setMul(zAxis, -(height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + radiusSr));
	vert._setTransformedPos(capsuleToLocal, vert);

	// Push back bottom vertex
	verts.pushBack(vert);

	// Transform all the points by m_transform.
	{
		for (int vi = 0; vi < verts.getSize(); ++vi)
		{
			verts[vi]._setTransformedPos(transform, verts[vi]);
		}
	}

	//
	// CONSTRUCT FACE DATA
	//

	// First off, we have thetaSamples worth of faces connected to the top
	hkGeometry::Triangle tr;
	hkArray<hkGeometry::Triangle> tris;
	tr.m_material = -1;

	int currentBaseIndex = 1;
	for (i = 0; i < thetaSamples; i++)
	{
		tr.m_a = 0;
		tr.m_b = currentBaseIndex + i;
		tr.m_c = currentBaseIndex + (i + 1) % (thetaSamples);

		tris.pushBack(tr);
	}

	// Next we have phi-1 + height + phi-1 lots of thetaSamples*2 worth of faces connected to the previous row
	for (j = 0; j < 2 * (phiSamples - 1) + heightSamples; j++)
	{
		for (i = 0; i < thetaSamples; i++)
		{
			tr.m_a = currentBaseIndex + i;
			tr.m_b = currentBaseIndex + thetaSamples + i;
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);

			tris.pushBack(tr);

			tr.m_b = currentBaseIndex + i;
			tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);

			tris.pushBack(tr);
		}
		currentBaseIndex += thetaSamples;
	}

	// Finally, we have thetaSamples worth of faces connected to the bottom
	for (i = 0; i < thetaSamples; i++)
	{
		tr.m_b = currentBaseIndex + i;
		tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
		tr.m_c = currentBaseIndex + thetaSamples;

		tris.pushBack(tr);
	}

	FUN_141837e00(&geometryOut.m_vertices, verts);
	FUN_141837dd0(&geometryOut.m_triangles, tris);
}
}   // namespace f4m_1418319c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
