// src/f4staging/f4blk_1428d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428db720
namespace f4m_1428db720 {
extern float DAT_1438cbc78;  // the parabolic shadow range shared with the shaders (-1 when none)
extern float DAT_1438cbc7c;  // the facing of the parabolic map being drawn (+1 front, -1 back)

// src: reasoned layout. One shadow map of the light (0xF0 bytes).
struct ParabolicShadowMap {
    void* unk000;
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
};

// src: reasoned layout. The light's shadow parameters (the range at +0x138).
struct ParabolicShadowParams {
    void* unk000;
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
    float range;  // 138
};

// src: RTTI (.?AVBSShadowParabolicLight@@); fields from this function
class BSShadowParabolicLight {
public:
    virtual ~BSShadowParabolicLight();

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
    ParabolicShadowParams* params;   // B8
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
    uint32_t mapCount;               // 190
    uint32_t unk194;
    ParabolicShadowMap* maps;        // 198
};

void FUN_1428c9800(BSShadowParabolicLight* light, ParabolicShadowMap* map);  // renders one shadow map

// src: RTTI (slot 10 of BSShadowParabolicLight's vtable) and a reasoned name. Renders the shadow maps selected in mask,
// the second facing backwards, with the light's range published for the shaders while each is drawn.
void RenderShadowMaps(BSShadowParabolicLight* light, uint32_t mask)
{
    for (uint32_t i = 0; i < light->mapCount; ++i) {
        if (mask & (1 << i)) {
            DAT_1438cbc7c = -1.0f;
            if (i != 1) {
                DAT_1438cbc7c = 1.0f;
            }
            DAT_1438cbc78 = light->params->range;
            FUN_1428c9800(light, &light->maps[i]);
            DAT_1438cbc78 = -1.0f;
        }
    }
}
}   // namespace f4m_1428db720

// @f4 0x1428db7d0
namespace f4m_1428db7d0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428db7d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428db7d0

// @f4 0x1428db860
namespace f4m_1428db860 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428db860(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428db860

// @f4 0x1428db880
namespace f4m_1428db880 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428db880(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428db880

// @f4 0x1428db8d0
namespace f4m_1428db8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_1428dad50(void*, int);

void* FUN_1428db8d0(void* apArg1, int apArg2)
{
    FUN_1428dad50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428db8d0

// @f4 0x1428db930
namespace f4m_1428db930 {
struct Light_1428db930
{
    char pad[0x190];
    int mode;
};

bool FUN_1428db930(Light_1428db930* self)
{
    return self->mode == 2;
}
}   // namespace f4m_1428db930

// @f4 0x1428db940
namespace f4m_1428db940 {
struct Object_1428db940 {
    char pad00[0x190];
    uint32_t state;  // 190
};

// True when the state at +0x190 is 2.
bool FUN_1428db940(Object_1428db940* object)
{
    return object->state == 2;
}
}   // namespace f4m_1428db940

// @f4 0x1428db950
namespace f4m_1428db950 {
class BSShadowParabolicLight;

bool FUN_1428db950(const BSShadowParabolicLight*)
{
    return true;
}
}   // namespace f4m_1428db950

// @f4 0x1428db960
namespace f4m_1428db960 {
class BSShadowParabolicLight;

bool FUN_1428db960(const BSShadowParabolicLight*)
{
    return true;
}
}   // namespace f4m_1428db960

// @f4 0x1428db970
namespace f4m_1428db970 {
class BSShadowParabolicLight;

int FUN_1428db970(const BSShadowParabolicLight*)
{
    return 0;
}
}   // namespace f4m_1428db970

// @f4 0x1428db980
namespace f4m_1428db980 {
// 0 for 0, otherwise the bit 1 << (value + 18).
uint32_t FUN_1428db980(uint32_t value)
{
    if (!value) {
        return 0;
    }
    return 1 << (value + 18);
}
}   // namespace f4m_1428db980

// @f4 0x1428db9a0
namespace f4m_1428db9a0 {
// FUN_1428db9a0: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* FUN_1428db9a0(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "WorldViewProj";
    default:
        return "Add-your-constant-to-BSDFLightShaderVertexConstants::GetString()";
    }
}
}   // namespace f4m_1428db9a0

// @f4 0x1428db9c0
namespace f4m_1428db9c0 {
// 4 for zero, 0 otherwise.
uint32_t FUN_1428db9c0(int32_t value)
{
    return value ? 0 : 4;
}
}   // namespace f4m_1428db9c0

// @f4 0x1428db9e0
namespace f4m_1428db9e0 {
namespace BSDFLightShaderPixelConstants {
    const char* GetString(uint32_t index);
}

// Returns the shader constant name for a BSDF light pixel shader constant index.
// src: PC_PDB_2019 0x1428db9e0
const char* BSDFLightShaderPixelConstants::GetString(uint32_t index)
{
    switch (index) {
    case 1:
        return "LightVector";
    case 2:
        return "LightColor";
    case 3:
        return "LightAttenuation";
    case 4:
        return "ProjectedLightVector";
    case 5:
        return "SpotData";
    case 6:
        return "DirectionalAmbient";
    case 7:
        return "SplitDistances";
    case 8:
        return "FadeDistances";
    case 9:
        return "ShadowMapProj";
    case 10:
        return "ShadowSampleParam";
    case 11:
        return "ShadowWorldScale";
    case 12:
        return "ShadowFadeParam";
    case 13:
        return "ShadowLightParam";
    case 0:
        return "VPOSOffset";
    case 14:
        return "CharacterLightParams";
    case 15:
        return "DynamicResolutionParam";
    case 16:
        return "WorldRainLevel";
    default:
        return "Add-your-constant-to-BSDFLightShaderPixelConstants::GetString()";
    }
}
}   // namespace f4m_1428db9e0

// @f4 0x1428dbae0
namespace f4m_1428dbae0 {
// Maps a type code (with its flag byte) to a category: 9 depends on flag bit 1
uint32_t FUN_1428dbae0(uint32_t auiType, uint8_t aucFlags) {
    if (auiType == 9)
        return (aucFlags & 2) | 4;
    switch (auiType) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 7: case 8: case 10:
    case 12: case 13: case 14: case 15: case 16:
        return 1;
    case 6:
        return 4;
    case 9:
        return 6;
    case 11:
        return 2;
    default:
        return 0;
    }
}
}   // namespace f4m_1428dbae0

// @f4 0x1428dbb70
namespace f4m_1428dbb70 {
extern unsigned char DAT_14309e810[];
extern unsigned char DAT_1430941b8[];
extern unsigned char DAT_14309e830[];
extern unsigned char DAT_143094008[];
extern unsigned char DAT_14309e848[];
extern unsigned char DAT_14309e860[];
extern unsigned char DAT_14309e878[];
extern unsigned char DAT_14309e888[];
extern unsigned char DAT_14309e898[];
extern unsigned char DAT_14309e8a8[];

uint32_t FUN_1428dbb70(uint64_t arg1)
{
    switch (static_cast<uint32_t>(arg1)) {
    case 0: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e810));
    }
    case 1: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_1430941b8));
    }
    case 2: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e830));
    }
    case 3: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_143094008));
    }
    case 4: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e848));
    }
    case 5: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e860));
    }
    case 6: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e878));
    }
    case 7: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e888));
    }
    case 8: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e898));
    }
    default: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e8a8));
    }
    }
}
}   // namespace f4m_1428dbb70

// @f4 0x1428dbc10
namespace f4m_1428dbc10 {
// One keyword pair the light-keyword builder appends: a shader keyword and its
// value (the value is empty for boolean flags).  src: reasoned name from the
// keyword strings the builder emits.
struct LightKeyword {
    const char* keyword;
    const char* value;
};

extern unsigned char DAT_146721bc7;  // rgb specular keyword enabled

// Appends one keyword pair to the caller's list.  src: reasoned name.
inline void AddKeyword(LightKeyword* out, unsigned int& count, const char* keyword, const char* value)
{
    LightKeyword& slot = out[count++];
    slot.keyword = keyword;
    slot.value = value;
}

// Fills the caller's list with the shader keywords selected by a light's flag
// word and returns it.  src: reasoned name from the keyword strings it writes
// and the caller-supplied list it returns.
LightKeyword* BuildLightKeywordList(unsigned int flags, LightKeyword* out)
{
    unsigned int count = 0;

    if (flags & 0x00000001) {
        AddKeyword(out, count, "DIRECTIONAL", "");
    }
    if (flags & 0x00000002) {
        AddKeyword(out, count, "DIRECTIONAL", "");
        AddKeyword(out, count, "SHADOW", "");
    }
    if (flags & 0x00000004) {
        AddKeyword(out, count, "POINTOMNI", "");
    }
    if (flags & 0x00000008) {
        AddKeyword(out, count, "POINTOMNI", "");
        AddKeyword(out, count, "SHADOW", "");
    }
    if (flags & 0x00002000) {
        AddKeyword(out, count, "POINTOMNI", "");
        AddKeyword(out, count, "HALFOMNI", "");
    }
    if (flags & 0x00000010) {
        AddKeyword(out, count, "POINTOMNI", "");
        AddKeyword(out, count, "SHADOW", "");
        AddKeyword(out, count, "HALFOMNI", "");
    }
    if (flags & 0x00000020) {
        AddKeyword(out, count, "POINTSPOT", "");
        AddKeyword(out, count, "SHADOW", "");
    }
    if (flags & 0x00000140) {
        AddKeyword(out, count, "OVERDRAW", "");
    }
    if (flags & 0x00000800) {
        AddKeyword(out, count, "ATTENUATION_ONLY", "");
    } else if (flags & 0x00000200) {
        AddKeyword(out, count, "SPECULAR", "");
    }
    if (flags & 0x00000400) {
        AddKeyword(out, count, "SPOT", "");
    }
    if (flags & 0x00001000) {
        AddKeyword(out, count, "GOBOPROJECTION", "");
    }
    if (flags & 0x00004000) {
        AddKeyword(out, count, "IGNOREROUGHNESS", "");
    }
    if (flags & 0x00008000) {
        AddKeyword(out, count, "IGNORERIM", "");
    }
    if (flags & 0x00020000) {
        AddKeyword(out, count, "AMBIENT", "");
    }
    if (flags & 0x00040000) {
        AddKeyword(out, count, "SHADOW_ONLY", "");
    }
    if (flags & 0x01000000) {
        AddKeyword(out, count, "BLENDSPLIT", "");
    }
    if (flags & 0x00080000) {
        AddKeyword(out, count, "FILTER_PCF1", "");
    } else if (flags & 0x00100000) {
        AddKeyword(out, count, "FILTER_PCF9", "");
    } else if (flags & 0x00200000) {
        AddKeyword(out, count, "FILTER_POISSON", "");
    } else if (flags & 0x00400000) {
        AddKeyword(out, count, "FILTER_PCSS", "");
    } else if (flags & 0x00800000) {
        AddKeyword(out, count, "FILTER_PCSSPOISSON", "");
    }
    if (flags & 0x04000000) {
        AddKeyword(out, count, "CHARACTER_LIGHT", "");
    }
    if (DAT_146721bc7) {
        AddKeyword(out, count, "RGBSPEC", "");
    }

    if (flags & 0x00010000) {
        AddKeyword(out, count, "DIRSPLITS", "1");
    } else {
        AddKeyword(out, count, "DIRSPLITS", (flags & 0x08000000) ? "3" : "2");
    }

    out[count].keyword = 0;
    out[count].value = 0;
    return out;
}
}   // namespace f4m_1428dbc10

// @f4 0x1428dbfb0
namespace f4m_1428dbfb0 {
int FUN_1428dbfb0()
{
    return 0;
}
}   // namespace f4m_1428dbfb0

// @f4 0x1428dbfc0
namespace f4m_1428dbfc0 {
// name: caller BSDFLightShader::SetupTechnique

// src: reasoned name (clears the bits of a form's change flags that are not allowed to persist)
uint32_t BSDFLightShader_SanitizeTechniqueFlags(uint32_t flags)
{
    if (flags & 0x140)
        flags &= 0xf801257f;
    if (!(flags & 0x4003a))
        flags &= 0xfc07ff7f;
    return flags;
}
}   // namespace f4m_1428dbfc0

// @f4 0x1428dbff0
namespace f4m_1428dbff0 {
// Reports a zero result; the caller only reads the returned status.
int FUN_1428dbff0(int status)
{
    (void)status;
    return 0;
}
}   // namespace f4m_1428dbff0
