// src/f4staging/f4blk_140640000_a_f2_mnipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x14064a610
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14064a610 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 (Sky: the wind speed at 0x31C and direction at 0x320)
class Sky
{
public:
    static Sky* GetInstance();

    char cData000[0x31C];
    float fWindSpeed;       // 0x31C
    float fWindDirection;   // 0x320
};

// src: PC_PDB_2019 (BGSShaderParticleGeometryData, 80 bytes: Data, a BSTArray<SETTING_VALUE>, at 0x20)
class BGSShaderParticleGeometryData
{
public:
    static void GetWindVector(float afSpeed, float afDirection, NiPoint3& arWind);

    char cData00[0x20];
    SETTING_VALUE* pData;   // 0x20: the buffer of Data (the gravity velocity first)
};

// src: PC_PDB_2019 (Precipitation)
class Precipitation
{
public:
    void UpdateRainOcclusionData(const BGSShaderParticleGeometryData* apData);
};

extern float DAT_143718b98;      // the wind speed scale for precipitation
extern NiPoint3 DAT_1459db948;   // the direction the rain falls in

// Points the rain along the wind plus the particles' fall.
// src: PC_PDB_2019 0x14064a610
void Precipitation::UpdateRainOcclusionData(const BGSShaderParticleGeometryData* apData)
{
    const float fWindSpeed = DAT_143718b98 * Sky::GetInstance()->fWindSpeed;
    const Sky* const pSky = Sky::GetInstance();
    __declspec(align(16)) NiPoint3A gravityVelocity;
    gravityVelocity.x = 0.0f;
    gravityVelocity.y = 0.0f;
    gravityVelocity.z = -apData->pData[0].f;
    __declspec(align(16)) NiPoint3A windVelocity;
    BGSShaderParticleGeometryData::GetWindVector(fWindSpeed, pSky->fWindDirection, windVelocity);
    const __m128 kSum = _mm_add_ps(_mm_load_ps(&windVelocity.x), _mm_load_ps(&gravityVelocity.x));
    __declspec(align(16)) NiPoint3A kRainDirection;
    _mm_store_ps(&kRainDirection.x, kSum);
    const float fLength = kRainDirection.Length();
    if (fLength > 1e-06f)
    {
        const float fRecip = 1.0f / fLength;
        DAT_1459db948.x = kRainDirection.x * fRecip;
        DAT_1459db948.y = kRainDirection.y * fRecip;
        DAT_1459db948.z = kRainDirection.z * fRecip;
    }
    else
    {
        DAT_1459db948.x = 0.0f;
        DAT_1459db948.y = 0.0f;
        DAT_1459db948.z = 0.0f;
    }
}
}   // namespace f4m_14064a610
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
