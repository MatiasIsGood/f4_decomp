// src/f4staging/f4blk_140060000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140065000
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_140065000 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpBody;
class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir; dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir; invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
	{
		hkVector4f direction; direction.setSub(end, start);
		setDirection(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		m_origin = start;
	}
};

struct hknpCollisionQuery
{
	hknpCollisionFilter* m_filter;
	hkUint16 m_shapeTagCodec;
	hkUint32 m_filterData;
	void* m_userData;
	hkUint8 m_levelOfDetail;

	hknpCollisionQuery()
	{
		m_shapeTagCodec = 0xffff;
		m_filterData = 0;
		m_userData = 0;
		m_filter = 0;
		m_levelOfDetail = 0;
	}
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkcdRay m_ray;
	hkPadSpu<float> m_accuracy;
	hkPadSpu<float> m_startTolerance;
	hkPadSpu<float> m_hitTolerance;
	hkPadSpu<const hknpBody*> m_body;

	hknpShapeCastQuery(const hknpShape& shape, const hkVector4f& castStartPosition, const hkVector4f& castDirection);
};

// src: PC_PDB_2019 0x140065000
hknpShapeCastQuery::hknpShapeCastQuery(const hknpShape& shape, const hkVector4f& castStartPosition, const hkVector4f& castDirection)
: m_body(0)
{
	m_shape = &shape;
	m_accuracy = 0.001f;
	m_hitTolerance = 0.0f;
	m_startTolerance = 0.0f;
	m_ray.setEndPoints(castStartPosition, castDirection);
}
}   // namespace f4m_140065000
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
