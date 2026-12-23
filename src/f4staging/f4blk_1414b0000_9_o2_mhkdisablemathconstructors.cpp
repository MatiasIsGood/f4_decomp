// src/f4staging/f4blk_1414b0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414b9c70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1414b9c70 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?calcSurfaceVelocity@hknpLinearSurfaceVelocity@@UEBAXAEBVhkVector4f@@0AEBVhkTransformf@@PEAV2@2@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Modifier/SurfaceVelocity/LinearSurfaceVelocity/hknpLinearSurfaceVelocity.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hknpLinearSurfaceVelocity;
class hknpSurfaceVelocity;
class hknpSurfaceVelocity : public hkReferencedObject
{
public:
	enum Space {};
};
class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity
{
public:
	enum ProjectMethod {};
	virtual void calcSurfaceVelocity(hkVector4f const & positionWs, hkVector4f const & normalWs, hkTransformf const & shapeTransform, hkVector4f * linearSurfaceVelocityWsOut, hkVector4f * angularSurfaceVelocityWsOut) const;
	hkEnum<hknpSurfaceVelocity::Space,unsigned char> m_space;
	hkEnum<hknpLinearSurfaceVelocity::ProjectMethod,unsigned char> m_projectMethod;
	float m_maxVelocityScale;
	hkVector4f m_velocityMeasurePlane;
	hkVector4f m_velocity;
};
void hknpLinearSurfaceVelocity::calcSurfaceVelocity(hkVector4f const & positionWs, hkVector4f const & normalWs, hkTransformf const & shapeTransform, hkVector4f * linearSurfaceVelocityWsOut, hkVector4f * __restrict angularSurfaceVelocityWsOut) const
{
    hkVector4f zero;
    zero.setZero();
    *angularSurfaceVelocityWsOut = zero;
    hkVector4f vel;
    if (m_space == 0)
    {
        vel._setRotatedDir(shapeTransform.getRotation(), m_velocity);
    }
    else
    {
        vel = m_velocity;
    }
    if (m_projectMethod != 0)
    {
        const hkSimdFloat32 speed = vel.length<3>();
        const hkSimdFloat32 d = normalWs.dot<3>(vel);
        vel.subMul(d, normalWs);
        hkVector4f t = vel;
        t.subMul(m_velocityMeasurePlane.dot<3>(vel), m_velocityMeasurePlane);
        hkSimdFloat32 len = t.lengthInverse<3>();
        const hkSimdFloat32 maxScale = hkSimdFloat32::fromFloat(m_maxVelocityScale);
        len.setMax(len, -maxScale);
        len.setMin(len, maxScale);
        len.mul(speed);
        vel.mul(len);
    }
    *linearSurfaceVelocityWsOut = vel;
}
}   // namespace f4m_1414b9c70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
