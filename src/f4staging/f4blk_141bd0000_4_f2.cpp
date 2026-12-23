// src/f4staging/f4blk_141bd0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bd48d0
namespace f4m_141bd48d0 {
// src: RTTI (.?AVNiSpotLight@@); fields from this function, names from the modding community (Gamebryo)
class NiSpotLight {
public:
    virtual ~NiSpotLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint32_t unk198;
    float outerSpotAngle;  // 19C
    float innerSpotAngle;  // 1A0
    float spotExponent;    // 1A4
};

bool FUN_141ba8680(NiSpotLight* light, NiSpotLight* other);  // NiPointLight::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiSpotLight) and RTTI. Equal when the point light part is
// equal and the spot angles and exponent are the same.
bool IsEqual(NiSpotLight* light, NiSpotLight* other)
{
    if (!FUN_141ba8680(light, other)) {
        return false;
    }
    if (light->outerSpotAngle != other->outerSpotAngle ||
        light->spotExponent != other->spotExponent ||
        light->innerSpotAngle != other->innerSpotAngle) {
        return false;
    }
    return true;
}
}   // namespace f4m_141bd48d0
