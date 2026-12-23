// src/f4staging/f4blk_141df0000_f_f4_mhkdisablemathconstructors-hkmasktocmpfdat142e8a4c0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142e8a4c0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
extern "C" { extern const __declspec(align(16)) int DAT_142e8a4c0[16*4]; }

// @f4 0x141dff570
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dff570 {
#define HK_MASKTOCMP_F DAT_142e8a4c0

#define HK_DISABLE_MATH_CONSTRUCTORS

class hclPlaneShape {
public:
    hclPlaneShape(const hkVector4f& planeEquation);
};

struct Obj_141dff570 {
    char pad[0x20];
    hkVector4f m_planeEquation;

    hclPlaneShape* FUN_141dff570(const hkTransformf& t, void* mem) const;
};

hclPlaneShape* Obj_141dff570::FUN_141dff570(const hkTransformf& t, void* mem) const {
    hkVector4f transformedPlane;
    transformedPlane._setRotatedDir(t.getRotation(), m_planeEquation);
    hkSimdFloat32 d = m_planeEquation.getComponent(3) - transformedPlane.dot<3>(t.getTranslation());
    transformedPlane(3) = d.getReal();
    if (mem) {
        return new (mem) hclPlaneShape(transformedPlane);
    }
    return 0;
}
}   // namespace f4m_141dff570
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141dff610
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dff610 {
#define HK_MASKTOCMP_F DAT_142e8a4c0

#define HK_DISABLE_MATH_CONSTRUCTORS

class hclPlaneShape {
public:
    hclPlaneShape(const hkVector4f& planeEquation);
};

struct Obj_141dff570 {
    char pad[0x20];
    hkVector4f m_planeEquation;

    hclPlaneShape* FUN_141dff570(const hkTransformf& t, void* mem) const;
};

hclPlaneShape* Obj_141dff570::FUN_141dff570(const hkTransformf& t, void* mem) const {
    hkVector4f transformedPlane;
    transformedPlane._setRotatedDir(t.getRotation(), m_planeEquation);
    hkSimdFloat32 d = m_planeEquation.getComponent(3) - transformedPlane.dot<3>(t.getTranslation());
    transformedPlane(3) = d.getReal();
    if (mem) {
        return new (mem) hclPlaneShape(transformedPlane);
    }
    return 0;
}
}   // namespace f4m_141dff610
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
