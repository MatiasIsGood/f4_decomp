// src/f4staging/f4blk_141830000_2_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141832690
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141832690 {
// src: PC_PDB_2019 0x141832690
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
		static void __cdecl createTaperedCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal startRadius, hkReal endRadius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut);
};

// src: PC_PDB_2019 (hkRotationf::setAxisAngle, bound by address)
extern "C" void FUN_1416a3920(hkRotation* self, hkVector4Parameter axis, hkSimdRealParameter angle);
// src: PC_PDB_2019 (hkArray<hkVector4f,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void FUN_141837e00(hkArray<hkVector4>* self, hkArray<hkVector4>& other);
// src: PC_PDB_2019 (hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void FUN_141837dd0(hkArray<hkGeometry::Triangle>* self, hkArray<hkGeometry::Triangle>& other);

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:921
void __cdecl hkGeometryUtils::createTaperedCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal startRadius, hkReal endRadius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut)
{
	hkSimdReal bigRadius, smallRadius;
	hkVector4 big, small;

	if (startRadius > endRadius)
	{
		big = start;
		small = end;
		bigRadius.setFromFloat(startRadius);
		smallRadius.setFromFloat(endRadius);
	}
	else
	{
		big = end;
		small = start;
		bigRadius.setFromFloat(endRadius);
		smallRadius.setFromFloat(startRadius);
	}
	const int phiSamples = thetaSamples >> 1;
	hkArray<hkVector4> verts;

	hkVector4 axis;
	axis.setSub(big, small);
	hkSimdReal height = axis.normalizeWithLength<3>() + hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	const hkVector4& xAxis = hkVector4::getConstant<HK_QUADREAL_1000>();
	const hkVector4& yAxis = hkVector4::getConstant<HK_QUADREAL_0100>();
	const hkVector4& zAxis = hkVector4::getConstant<HK_QUADREAL_0010>();

	// Create "transform" from start, end.
	hkTransform capsuleToLocal;
	{
		if (height > (hkSimdReal::getConstant<HK_QUADREAL_EPS>() + hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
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
				if (axis.dot<3>(zAxis).isLessZero())
				{
					// Capsule oriented along -z
					hkRotation rotation;
					FUN_1416a3920(&rotation, xAxis, hkSimdReal::getConstant<HK_QUADREAL_PI>());
					capsuleToLocal.setRotation(rotation);
				}
				else
				{
					capsuleToLocal.setIdentity();
				}
			}
		}
		else
		{
			capsuleToLocal.setIdentity();
		}

		hkVector4 center;
		center.setAdd(start, end);
		center.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
		capsuleToLocal.setTranslation(center);
	}

	hkVector4 localBig;   localBig.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
	hkVector4 localSmall; localSmall.setNeg<4>(localBig);

	verts.reserveExactly(2 * phiSamples * thetaSamples + 2 + (heightSamples - 1) * thetaSamples);

	hkVector4 vert;

	//
	// GET BIG SPHERE VERTICES
	//
	vert.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + bigRadius);
	vert._setTransformedPos(capsuleToLocal, vert);
	verts.pushBack(vert);

	hkSimdReal sinTheta; sinTheta.setClamped((bigRadius - smallRadius) / height, hkSimdReal::getConstant<HK_QUADREAL_MINUS1>(), hkSimdReal::getConstant<HK_QUADREAL_1>());
	hkSimdReal cosTheta = (hkSimdReal::getConstant<HK_QUADREAL_1>() - sinTheta * sinTheta).sqrt();
	// Q14: the game computes asin on the SIMD value (no float round trip through memory); 2013.2 has theta.setFromFloat(hkMath::asin(sinTheta.getReal()))
	hkSimdReal theta = hkVector4Util::aSin(sinTheta);

	hkSimdReal invPhiSamples; invPhiSamples.setReciprocal(hkSimdReal::fromInt32(phiSamples));
	hkSimdReal invThetaSamples; invThetaSamples.setReciprocal(hkSimdReal::fromInt32(thetaSamples)); invThetaSamples.mul(hkSimdReal::getConstant<HK_QUADREAL_TWO_PI>());
	for (int i = phiSamples - 1; i >= 0; i--)
	{
		hkSimdReal frac = hkSimdReal::fromInt32(i) * invPhiSamples;
		hkSimdReal angle = -theta * (hkSimdReal::getConstant<HK_QUADREAL_1>() - frac) + hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>() * frac;

		hkQuaternion qTop; qTop.setAxisAngle(yAxis, -angle);
		hkVector4 topElevation;
		topElevation._setRotatedDir(qTop, xAxis);

		for (int j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationTop; rotationTop.setAxisAngle(zAxis, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 topDirection;
			topDirection._setRotatedDir(rotationTop, topElevation);

			vert.setAddMul(localBig, topDirection, bigRadius);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	//
	// GET CONE VERTICES
	//
	hkSimdReal sMin = -smallRadius * sinTheta;
	hkSimdReal sMax = height - bigRadius * sinTheta;

	hkSimdReal rMin = smallRadius * cosTheta;
	hkSimdReal rMax = bigRadius * cosTheta;

	hkSimdReal invHeightSamples; invHeightSamples.setReciprocal(hkSimdReal::fromInt32(heightSamples));
	for (int j = heightSamples - 1; j > 0; j--)
	{
		for (int i = 0; i < thetaSamples; i++)
		{
			//
			// Calculate direction vector for this angle
			//
			hkQuaternion q; q.setAxisAngle(zAxis, hkSimdReal::fromInt32(i) * invThetaSamples);
			hkVector4 direction;
			direction._setRotatedDir(q, xAxis);

			hkSimdReal axisFrac = hkSimdReal::fromInt32(j) * invHeightSamples;

			hkSimdReal s = (hkSimdReal::getConstant<HK_QUADREAL_1>() - axisFrac) * sMin + axisFrac * sMax;

			hkVector4 coneZ;
			coneZ.setAddMul(localSmall, zAxis, s);

			hkSimdReal rad = (hkSimdReal::getConstant<HK_QUADREAL_1>() - axisFrac) * rMin + axisFrac * rMax;

			vert.setAddMul(coneZ, direction, rad);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	//
	// GET SMALL SPHERE VERTICES
	//
	for (int i = 0; i < phiSamples; i++)
	{
		hkSimdReal frac = hkSimdReal::fromInt32(i) * invPhiSamples;
		hkSimdReal angle = theta * (hkSimdReal::getConstant<HK_QUADREAL_1>() - frac) + hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>() * frac;

		hkQuaternion qBottom; qBottom.setAxisAngle(yAxis, angle);
		hkVector4 bottomElevation;
		bottomElevation._setRotatedDir(qBottom, xAxis);

		for (int j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationBottom; rotationBottom.setAxisAngle(zAxis, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 bottomDirection;
			bottomDirection._setRotatedDir(rotationBottom, bottomElevation);

			vert.setAddMul(localSmall, bottomDirection, smallRadius);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	vert.setMul(zAxis, -(height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + smallRadius));
	vert._setTransformedPos(capsuleToLocal, vert);

	// Push back bottom vertex
	verts.pushBack(vert);

	{
		for (int vi = 0; vi < verts.getSize(); ++vi)
		{
			verts[vi]._setTransformedPos(transform, verts[vi]);
		}
	}
	//
	// CONSTRUCT FACE DATA
	//

	// Num. samples AROUND axis is thetaSamples.
	// First off, we have thetaSamples worth of faces connected to the top
	hkGeometry::Triangle tr;
	hkArray<hkGeometry::Triangle> tris;
	tr.m_material = -1;

	int currentBaseIndex = 1;
	for (int i = 0; i < thetaSamples; i++)
	{
		tr.m_a = 0;
		tr.m_b = currentBaseIndex + i;
		tr.m_c = currentBaseIndex + (i + 1) % (thetaSamples);
		tris.pushBack(tr);
	}

	// Next we have phi-1 + height + phi-1 lots of thetaSamples*2 worth of faces connected to the previous row
	for (int j = 0; j < 2 * (phiSamples - 1) + heightSamples; j++)
	{
		for (int i = 0; i < thetaSamples; i++)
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
	for (int i = 0; i < thetaSamples; i++)
	{
		tr.m_b = currentBaseIndex + i;
		tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
		tr.m_c = currentBaseIndex + thetaSamples;
		tris.pushBack(tr);
	}

	FUN_141837e00(&geometryOut.m_vertices, verts);
	FUN_141837dd0(&geometryOut.m_triangles, tris);
}
}   // namespace f4m_141832690
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
