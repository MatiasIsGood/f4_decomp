// src/f4staging/f4blk_140650000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406523f0
namespace f4m_1406523f0 {
// src: PC_PDB_2019 0x1406523f0

// src: PC_PDB_2019 0x1406523f0
struct NiColor {
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    NiColor operator+(const NiColor& c) const {
        NiColor result = *this;
        result.r += c.r;
        result.g += c.g;
        result.b += c.b;
        return result;
    }

    NiColor operator-(const NiColor& c) const {
        NiColor result = *this;
        result.r -= c.r;
        result.g -= c.g;
        result.b -= c.b;
        return result;
    }

    NiColor operator*(float fScalar) const {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }
};

extern "C" {
    extern const NiColor DAT_145c0a048;
}

// src: PC_PDB_2019 0x1406523f0
class BGSLightingTemplate;

// src: PC_PDB_2019 0x1406523f0
class Sky {
public:
    uint64_t aHead[7];
    float fLightingTransition;
    float fLightingTransitionTimer;
    uint64_t aPreSkyColors[13];
    NiColor SkyColor[19];
    NiColor PrevSkyColorA[19];
    uint32_t aPostPrev[73];
    uint32_t uiFlags;

protected:
    BGSLightingTemplate* GetCurrentRoomLightingTemplate() const;
    BGSLightingTemplate* GetPreviousRoomLightingTemplate() const;

public:
    void GetLightingColors(
        BGSLightingTemplate* apTemplate,
        NiColor& arDirCol,
        NiColor& arAmbCol,
        NiColor& arFogColNear,
        NiColor& arFogColFar,
        NiColor& arFogColHighNear,
        NiColor& arFogColHighFar);

    void UpdateColorsFromTemplate();
};

// src: PC_PDB_2019 0x1406523f0
void Sky::UpdateColorsFromTemplate() {
    if (fLightingTransition > 0.0f) {
        NiColor kdircol0 = DAT_145c0a048;
        NiColor kdircol1 = DAT_145c0a048;
        NiColor kambcol0 = DAT_145c0a048;
        NiColor kambcol1 = DAT_145c0a048;
        NiColor kfogcolnear0 = DAT_145c0a048;
        NiColor kfogcolnear1 = DAT_145c0a048;
        NiColor kfogcolfar0 = DAT_145c0a048;
        NiColor kfogcolfar1 = DAT_145c0a048;
        NiColor kfogcolhighnear0 = DAT_145c0a048;
        NiColor kfogcolhighnear1 = DAT_145c0a048;
        NiColor kfogcolhighfar0 = DAT_145c0a048;
        NiColor kfogcolhighfar1 = DAT_145c0a048;

        GetLightingColors(
            GetCurrentRoomLightingTemplate(),
            kdircol1,
            kambcol1,
            kfogcolnear1,
            kfogcolfar1,
            kfogcolhighnear1,
            kfogcolhighfar1);

        bool bUsePrev = (uiFlags & 0x800000) != 0;
        if (bUsePrev) {
            kdircol0 = PrevSkyColorA[4];
            kambcol0 = PrevSkyColorA[3];
            kfogcolnear0 = PrevSkyColorA[1];
            kfogcolfar0 = PrevSkyColorA[12];
            kfogcolhighnear0 = PrevSkyColorA[17];
            kfogcolhighfar0 = PrevSkyColorA[18];
        } else {
            GetLightingColors(
                GetPreviousRoomLightingTemplate(),
                kdircol0,
                kambcol0,
                kfogcolnear0,
                kfogcolfar0,
                kfogcolhighnear0,
                kfogcolhighfar0);
        }

        SkyColor[4] = kdircol0 + (kdircol1 - kdircol0) * fLightingTransition;
        SkyColor[3] = kambcol0 + (kambcol1 - kambcol0) * fLightingTransition;
        SkyColor[1] = kfogcolnear0 + (kfogcolnear1 - kfogcolnear0) * fLightingTransition;
        SkyColor[12] = kfogcolfar0 + (kfogcolfar1 - kfogcolfar0) * fLightingTransition;
        SkyColor[17] = kfogcolhighnear0 + (kfogcolhighnear1 - kfogcolhighnear0) * fLightingTransition;
        SkyColor[18] = kfogcolhighfar0 + (kfogcolhighfar1 - kfogcolhighfar0) * fLightingTransition;
    } else {
        GetLightingColors(
            GetCurrentRoomLightingTemplate(),
            SkyColor[4],
            SkyColor[3],
            SkyColor[1],
            SkyColor[12],
            SkyColor[17],
            SkyColor[18]);
    }
    SkyColor[9] = SkyColor[4];
}
}   // namespace f4m_1406523f0
