// src/f4staging/f4blk_141760000_7_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417671b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417671b0 {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp (computeGeometrySurfaceMassProperties)
// src: PC_PDB_2019 0x1417671b0 (layouts of hkGeometry and hkMassProperties)
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" void FUN_14169cdf0(hkMatrix3f* self, const hkMatrix3f& a); // src: PC_PDB_2019 0x14169cdf0 (hkMatrix3f::add)

// src: Havok 2013.2 Common/Base/Types/Geometry/hkGeometry.h
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h
struct hkMassProperties
{
	hkMassProperties()
		: m_volume(0), m_mass(0)
	{
		m_centerOfMass.setZero();
		m_inertiaTensor.setZero();
	}

	hkReal m_volume;
	hkReal m_mass;
	hkVector4 m_centerOfMass;
	hkMatrix3 m_inertiaTensor;
};

// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h
class hkInertiaTensorComputer
{
public:
	static hkResult __cdecl computeGeometrySurfaceMassProperties(const hkGeometry* geom, hkReal surfaceThickness, hkBool distributeUniformly, hkReal mass, hkMassProperties& result);
	static hkResult __cdecl computeTriangleSurfaceMassProperties(const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, hkReal mass, hkReal surfaceThickness, hkMassProperties& result);
	static void __cdecl shiftInertiaToCom(const hkVector4& shift, const hkSimdReal& mass, hkMatrix3& inertia);
	static void __cdecl shiftInertiaFromCom(const hkVector4& shift, const hkSimdReal& mass, hkMatrix3& inertia);
};

hkResult __cdecl hkInertiaTensorComputer::computeGeometrySurfaceMassProperties(const hkGeometry* geom, hkReal surfaceThickness, hkBool distributeUniformly, hkReal mass, hkMassProperties& result)
{
	hkSimdReal m; m.load<1>(&mass);
	hkSimdReal mArg; mArg.load<1>(&mass); // Q14: avoid address-escape of m across loops
	if (m.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkSimdReal s; s.load<1>(&surfaceThickness);
	if (s.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	result.m_inertiaTensor.setZero();
	result.m_centerOfMass.setZero();

	int i;

	const hkSimdReal minTwiceArea = hkSimdReal::fromFloat(1e-5f);
	hkArray<hkSimdReal> triArea;
	hkSimdReal totalArea;

	if (distributeUniformly)
	{
		triArea.setSize(geom->m_triangles.getSize());
		totalArea.setZero();
		for (i = 0; i < geom->m_triangles.getSize(); i++)
		{
			const hkGeometry::Triangle& tri = geom->m_triangles[i];

			hkVector4 normal;
			{
				const hkVector4& v0 = geom->m_vertices[tri.m_a];
				const hkVector4& v1 = geom->m_vertices[tri.m_b];
				const hkVector4& v2 = geom->m_vertices[tri.m_c];

				hkVector4 cb;
				hkVector4 ab;
				cb.setSub(v2, v1);
				ab.setSub(v0, v1);

				normal.setCross(cb, ab);
			}
			const hkSimdReal twiceArea = normal.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();

			// A minimum area is allowed so as to avoid breaking the convex hull code
			triArea[i].setMax(minTwiceArea, twiceArea);
			triArea[i].mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

			totalArea.add(triArea[i]);
		}
		totalArea.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(totalArea);
	}
	else
	{
		// Every triangle gets the same area
		totalArea.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(geom->m_triangles.getSize()));
	}

	for (i = 0; i < geom->m_triangles.getSize(); i++)
	{
		const hkGeometry::Triangle& tri = geom->m_triangles[i];

		const hkVector4& v0 = geom->m_vertices[tri.m_a];
		const hkVector4& v1 = geom->m_vertices[tri.m_b];
		const hkVector4& v2 = geom->m_vertices[tri.m_c];

		hkSimdReal triMass = m * totalArea;
		hkSimdReal triMassArg;
		triMassArg.m_real = triMass.m_real; // Q14: avoid address-escape of triMass across computeTriangleSurfaceMassProperties
		if (distributeUniformly)
		{
			triMass.mul(triArea[i]);
			triMassArg.m_real = triMass.m_real;
		}

		hkMassProperties triMassProperties;
		if (computeTriangleSurfaceMassProperties(v0, v1, v2, triMass.getReal(), surfaceThickness, triMassProperties) != HK_FAILURE)
		{
			const hkVector4& com = triMassProperties.m_centerOfMass;
			hkMatrix3& it = triMassProperties.m_inertiaTensor;

			result.m_centerOfMass.addMul(triMass, com);
			// Move the tensor to a common space before adding it
			shiftInertiaFromCom(com, triMassArg, it);
			FUN_14169cdf0(&result.m_inertiaTensor, it);
		}
	}

	result.m_mass = mass;
	hkSimdReal invM; invM.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(m);
	result.m_centerOfMass.mul(invM);
	// Shift back to the new center of mass
	shiftInertiaToCom(result.m_centerOfMass, mArg, result.m_inertiaTensor);

	return HK_SUCCESS;
}
}   // namespace f4m_1417671b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
