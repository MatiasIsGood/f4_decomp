// src/f4staging/f4blk_141920000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14192c4a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192c4a0 {

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct hkpConeLimitConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
class hkpRagdollLimitsData;
struct hkpSetLocalRotationsConstraintAtom;
struct hkpTwistLimitConstraintAtom;
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
    enum MeasurementMode {};   // enumerators are not in the PDB facts
    unsigned char m_isEnabled;   // 0x2
    unsigned char m_twistAxisInA;   // 0x3
    unsigned char m_refAxisInB;   // 0x4
    hkEnum<hkpConeLimitConstraintAtom::MeasurementMode,unsigned char> m_angleMeasurementMode;   // 0x5
    unsigned char m_memOffsetToAngleOffset;   // 0x6
    float m_minAngle;   // 0x8
    float m_maxAngle;   // 0xc
    float m_angularLimitsTauFactor;   // 0x10
    unsigned char m_padding[12];   // 0x14
};
class hkpConstraintData : public hkReferencedObject
{
public:
    unsigned __int64 m_userData;   // 0x10
};
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
    hkRotationf m_rotationA;   // 0x10
    hkRotationf m_rotationB;   // 0x40
};
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
    unsigned char m_isEnabled;   // 0x2
    unsigned char m_twistAxis;   // 0x3
    unsigned char m_refAxis;   // 0x4
    float m_minAngle;   // 0x8
    float m_maxAngle;   // 0xc
    float m_angularLimitsTauFactor;   // 0x10
    unsigned char m_padding[12];   // 0x14
};
class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    struct Atoms;
    struct Atoms
    {
        hkpSetLocalRotationsConstraintAtom m_rotations;   // 0x0
        hkpTwistLimitConstraintAtom m_twistLimit;   // 0x70
        hkpConeLimitConstraintAtom m_coneLimit;   // 0x90
        hkpConeLimitConstraintAtom m_planesLimit;   // 0xb0
    };
    hkpRagdollLimitsData::Atoms m_atoms;   // 0x20
};


// src: havokstuff 2014SDK Common/Base/Math/Types/Sse/hkSseMathTypes.h:136 HK_TRANSPOSE3f (macro rewritten as an inline function)
static __forceinline void transpose3(hkVector4f& _a, hkVector4f& _b, hkVector4f& _c)
{
    const hkQuadFloat32 _tmp = _mm_unpacklo_ps(_a.m_quad,_b.m_quad);
    const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(_a.m_quad,_b.m_quad),_c.m_quad,_MM_SHUFFLE(3,2,1,0));
    _a.m_quad = _mm_movelh_ps(_tmp,_c.m_quad);
    _b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(_a.m_quad,_tmp),_c.m_quad,_MM_SHUFFLE(3,1,1,0));
    _c.m_quad = _ctmp;
}
// src: havokstuff 2014SDK Common/Base/Math/Vector/hkVector4Util.inl:878-905 hkVector4UtilImpl<hkFloat32>::rotateInversePoints (HK_FORCE_INLINE there)
static __forceinline void rotateInversePoints(const hkRotationf& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut)
{
    hkVector4f c1 = t.getColumn<1>();
    hkVector4f c0 = t.getColumn<0>();
    hkVector4f c2 = t.getColumn<2>();
    transpose3(c0,c1,c2);

    for( int i = 0; i < numVectors; ++i )
    {
        // src: havokstuff 2014SDK kit_include/hkPlanarPrelude.h:22348-22356 _setRotatedInverseDir body (intrinsics), y-first
        const hkQuadFloat32 b = vectorsIn[i].m_quad;
        const hkQuadFloat32 b1 = _mm_shuffle_ps( b, b, (((1) << 6) | ((1) << 4) | ((1) << 2) | ((1))));
        const hkQuadFloat32 b0 = _mm_shuffle_ps( b, b, (((0) << 6) | ((0) << 4) | ((0) << 2) | ((0))));
        const hkQuadFloat32 b2 = _mm_shuffle_ps( b, b, (((2) << 6) | ((2) << 4) | ((2) << 2) | ((2))));
        const hkQuadFloat32 r1 = _mm_mul_ps( b1, c1.m_quad );
        const hkQuadFloat32 r0 = _mm_mul_ps( b0, c0.m_quad );
        const hkQuadFloat32 r2 = _mm_mul_ps( b2, c2.m_quad );
        hkVector4f out;
        out.m_quad = _mm_add_ps( _mm_add_ps( r1, r0 ), r2 );
        vectorsOut[i] = out;
    }
}

// src: PC_PDB_2019 0x14192c4a0
void FUN_14192c4a0(hkpRagdollLimitsData* self, hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & twistAxisW, hkVector4f const & planeAxisW)
{
    hkVector4f constraintBaseInW[3];
    constraintBaseInW[0] = twistAxisW;
    constraintBaseInW[0].normalize<3>();
    constraintBaseInW[1] = planeAxisW;
    constraintBaseInW[1].normalize<3>();
    constraintBaseInW[2].setCross(constraintBaseInW[0], constraintBaseInW[1]);
    rotateInversePoints(bodyATransform.getRotation(), constraintBaseInW, 3, &self->m_atoms.m_rotations.m_rotationA.getColumn<0>());
    rotateInversePoints(bodyBTransform.getRotation(), constraintBaseInW, 3, &self->m_atoms.m_rotations.m_rotationB.getColumn<0>());
}

}   // namespace f4m_14192c4a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192c670
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192c670 {
// src: rebuilt from the listing and PDB layouts
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setInBodySpace@hkpRagdollLimitsData@@QEAAXAEBVhkVector4f@@000@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Physics/Constraint/Data/RagdollLimits/hkpRagdollLimitsData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
struct hkpConeLimitConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
class hkpRagdollLimitsData;
struct hkpSetLocalRotationsConstraintAtom;
struct hkpTwistLimitConstraintAtom;
struct hkpConstraintAtom
{
	enum AtomType {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
	enum MeasurementMode {};
	unsigned char m_isEnabled;
	unsigned char m_twistAxisInA;
	unsigned char m_refAxisInB;
	hkEnum<hkpConeLimitConstraintAtom::MeasurementMode,unsigned char> m_angleMeasurementMode;
	unsigned char m_memOffsetToAngleOffset;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
	unsigned char m_padding[12];
};
class hkpConstraintData : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
	hkRotationf m_rotationA;
	hkRotationf m_rotationB;
};
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled;
	unsigned char m_twistAxis;
	unsigned char m_refAxis;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
	unsigned char m_padding[12];
};
class hkpRagdollLimitsData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalRotationsConstraintAtom m_rotations;
		hkpTwistLimitConstraintAtom m_twistLimit;
		hkpConeLimitConstraintAtom m_coneLimit;
		hkpConeLimitConstraintAtom m_planesLimit;
	};
	void setInBodySpace(hkVector4f const & planeAxisA, hkVector4f const & planeAxisB, hkVector4f const & twistAxisA, hkVector4f const & twistAxisB);
	hkpRagdollLimitsData::Atoms m_atoms;
};
void hkpRagdollLimitsData::setInBodySpace(hkVector4f const & planeAxisA, hkVector4f const & planeAxisB, hkVector4f const & twistAxisA, hkVector4f const & twistAxisB)
{
	hkRotationf* __restrict rAp = &m_atoms.m_rotations.m_rotationA; hkRotationf& rA = *rAp;
	hkRotationf* __restrict rBp = &m_atoms.m_rotations.m_rotationB; hkRotationf& rB = *rBp;
	rA.getColumn(0) = twistAxisA;
	rA.getColumn(0).normalize<3>();
	rA.getColumn(1) = planeAxisA;
	rA.getColumn(1).normalize<3>();
	rA.getColumn(2).setCross(rA.getColumn(0), rA.getColumn(1));
	rB.getColumn(0) = twistAxisB;
	rB.getColumn(0).normalize<3>();
	rB.getColumn(1) = planeAxisB;
	rB.getColumn(1).normalize<3>();
	rB.getColumn(2).setCross(rB.getColumn(0), rB.getColumn(1));
}
}   // namespace f4m_14192c670
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
