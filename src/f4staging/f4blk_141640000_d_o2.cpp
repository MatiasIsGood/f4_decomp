// src/f4staging/f4blk_141640000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x14164d000
namespace f4m_14164d000 {
struct Matrix4 {
    __m128 rows[4];
};

__forceinline __m128 Transform(const __m128& v, const __m128& a0, const __m128& a1, const __m128& a2) {
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), a2));
}

// out = rows of b transformed by the 3x3 part of a.
void FUN_14164d000(const Matrix4* a, const Matrix4* b, Matrix4* out) {
    __m128 a0 = a->rows[0];
    __m128 a1 = a->rows[1];
    __m128 a2 = a->rows[2];
    __m128 b0 = b->rows[0];
    __m128 b1 = b->rows[1];
    __m128 b2 = b->rows[2];
    __m128 b3 = b->rows[3];
    out->rows[0] = Transform(b0, a0, a1, a2);
    out->rows[1] = Transform(b1, a0, a1, a2);
    out->rows[2] = Transform(b2, a0, a1, a2);
    out->rows[3] = Transform(b3, a0, a1, a2);
}
}   // namespace f4m_14164d000

// @f4 0x14164d0f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14164d0f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0BuildConfig@hknpConvexShape@@QEAA@XZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Convex/hknpConvexShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkRelArray;
class hkRefCountedProperties;
class hkcdVertex;
struct hknpCollisionDispatchType;
class hknpConvexShape;
class hknpShape;
template<> class hkRelArray<hkcdVertex>
{
public:
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct MassConfig;
	enum FlagsEnum {};
	struct MassConfig
	{
		enum Quality {};
		hknpShape::MassConfig::Quality m_quality;
		float m_inertiaFactor;
		float m_massOrNegativeDensity;
	};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
	struct BuildConfig;
	struct BuildConfig
	{
		BuildConfig();
		float m_simplificationTolerance;
		hkBool m_shrinkByRadius;
		float m_featurePreservationFactor;
		hkBool m_buildFaces;
		hkBool m_buildMassProperties;
		hknpShape::MassConfig m_massConfig;
		hkTransformf* m_extraTransform;
		unsigned int m_sizeOfBaseClass;
		unsigned int m_maxNumVertices;
		hkBool m_checkForDegenerateFaces;
		hkBool m_verbose;
	};
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
hknpConvexShape::BuildConfig::BuildConfig()
{
	m_massConfig.m_massOrNegativeDensity = -1.0f;
	m_massConfig.m_inertiaFactor = 1.5f;
	m_massConfig.m_quality = (hknpShape::MassConfig::Quality)2;
	m_simplificationTolerance = 0.01f;
	m_shrinkByRadius = true;
	m_featurePreservationFactor = 0.0f;
	m_buildFaces = true;
	m_buildMassProperties = true;
	hknpShape::MassConfig mc;
	mc.m_quality = (hknpShape::MassConfig::Quality)2;
	mc.m_inertiaFactor = 1.5f;
	mc.m_massOrNegativeDensity = -1.0f;
	m_massConfig = mc;
	m_extraTransform = 0;
	m_sizeOfBaseClass = 80;
	m_maxNumVertices = 252;
	m_checkForDegenerateFaces = false;
	m_verbose = false;
}
}   // namespace f4m_14164d0f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14164de00
namespace f4m_14164de00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 quad;
};

class hknpConvexShape
{
public:
    struct BuildConfig;
};

hknpConvexShape* FUN_14164de40(const hkVector4f* bounds, float radius, const hknpConvexShape::BuildConfig& config);

hknpConvexShape* FUN_14164de00(const hkVector4f& halfExtents, float radius, const hknpConvexShape::BuildConfig& config)
{
    hkVector4f bounds[2];
    bounds[1].quad = halfExtents.quad;
    __m128i mask = _mm_shuffle_epi32(_mm_insert_epi16(_mm_castps_si128(_mm_setzero_ps()), 0x8000, 1), 0);
    bounds[0].quad = _mm_xor_ps(_mm_castsi128_ps(mask), halfExtents.quad);
    return FUN_14164de40(bounds, radius, config);
}
}   // namespace f4m_14164de00
