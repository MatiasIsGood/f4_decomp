// src/f4staging/f4blk_141f70000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f77d80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f77d80 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77d80
void BSLookAtModifierBoneData::GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisFwdLS);
    arOut.normalize<3>();
}
}   // namespace f4m_141f77d80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f77e00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f77e00 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77e00
void BSLookAtModifierBoneData::GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisUpLS);
    arOut.normalize<3>();
}
}   // namespace f4m_141f77e00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f77e80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f77e80 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77e80
void BSLookAtModifierBoneData::GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisSideLS);
    arOut.normalize<3>();
}
}   // namespace f4m_141f77e80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
