// src/f4staging/f4blk_1428d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df010
namespace f4m_1428df010 {
extern const char DAT_14309e7d0[];

const char* FUN_1428df010(uint32_t index)
{
    switch (index) {
    case 0:
        return "Params";
    case 1:
        return "TextureFlags";
    case 2:
        return "TintColors";
    case 3:
        return "BlendMult";
    case 4:
        return "MapIndex";
    default:
        return DAT_14309e7d0;
    }
}
}   // namespace f4m_1428df010

// @f4 0x1428df060
namespace f4m_1428df060 {
int FUN_1428df060(int type)
{
    switch (type) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_1428df060

// @f4 0x1428df080
namespace f4m_1428df080 {
extern const char DAT_14309fbc0[];

const char* FUN_1428df080(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "MaskSampler";
    case 1:
        return "DiffuseSampler";
    case 2:
        return "NormalSampler";
    case 3:
        return "SmoothSpecMaskSampler";
    case 4:
        return "ColorLookupSampler";
    default:
        return DAT_14309fbc0;
    }
}
}   // namespace f4m_1428df080

// @f4 0x1428df0d0
namespace f4m_1428df0d0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1428df0d0(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428df0d0

// @f4 0x1428df0f0
namespace f4m_1428df0f0 {
// Returns the value it was given unchanged.
int FUN_1428df0f0(int value)
{
    return value;
}
}   // namespace f4m_1428df0f0

// @f4 0x1428df100
namespace f4m_1428df100 {
// Returns the value it was given unchanged.
int FUN_1428df100(int value)
{
    return value;
}
}   // namespace f4m_1428df100

// @f4 0x1428df110
namespace f4m_1428df110 {
// Reports that no element was found.
int FUN_1428df110(int value)
{
    (void)value;
    return 0;
}
}   // namespace f4m_1428df110

// @f4 0x1428df120
namespace f4m_1428df120 {
extern uint8_t DAT_142d2b7e0[];
extern uint8_t DAT_1430959f0[];
extern uint8_t DAT_14309bdb4[];
extern uint8_t DAT_14309bdc0[];
extern uint8_t DAT_14309bde0[];
extern uint8_t DAT_14309f0d8[];
extern uint8_t DAT_14309f0f0[];
extern uint8_t DAT_14309f118[];
extern uint8_t DAT_14309fc08[];
extern uint8_t DAT_14309fc18[];
extern uint8_t DAT_14309fc30[];
extern uint8_t DAT_14309fc48[];
extern uint8_t DAT_14309fc58[];
extern uint8_t DAT_14309fc68[];
extern uint8_t DAT_14309fc70[];
extern uint8_t DAT_14309fc80[];
extern uint8_t DAT_14309fca8[];
extern uint8_t DAT_14309fcc8[];
extern uint8_t DAT_14309fcd8[];
extern uint8_t DAT_14309fce8[];
extern uint8_t DAT_14309fcf8[];
extern uint8_t DAT_14309fd08[];
extern uint8_t DAT_14309fd20[];

uint8_t * FUN_1428df120(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return DAT_1430959f0;
  case 1:
    return DAT_142d2b7e0;
  case 2:
    return DAT_14309bdb4;
  case 3:
    return DAT_14309f118;
  case 4:
    return DAT_14309bdc0;
  case 5:
    return DAT_14309fc08;
  case 6:
    return DAT_14309fc18;
  case 7:
    return DAT_14309bde0;
  case 8:
    return DAT_14309fc30;
  case 9:
    return DAT_14309fc48;
  case 10:
    return DAT_14309fc58;
  case 0xb:
    return DAT_14309fc68;
  case 0xc:
    return DAT_14309fc70;
  case 0xd:
    return DAT_14309fc80;
  case 0xe:
    return DAT_14309fca8;
  case 0xf:
    return DAT_14309fcc8;
  case 0x10:
    return DAT_14309fcd8;
  case 0x11:
    return DAT_14309fce8;
  case 0x12:
    return DAT_14309fcf8;
  case 0x13:
    return DAT_14309f0d8;
  case 0x14:
    return DAT_14309f0f0;
  case 0x15:
    return DAT_14309fd08;
  default:
    return DAT_14309fd20;
  }
}
}   // namespace f4m_1428df120

// @f4 0x1428df260
namespace f4m_1428df260 {
int FUN_1428df260(uint32_t type) {
    switch (type) {
    case 0: return 4;
    case 21: return 4;
    case 4: return 1;
    case 10: return 1;
    case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: return 1;
    case 1: return 3;
    case 11: return 3;
    default: return 0;
    }
}
}   // namespace f4m_1428df260

// @f4 0x1428df2f0
namespace f4m_1428df2f0 {
// src: PC_PDB_2019 0x1428df2f0
namespace BSEffectShaderPixelConstants
{
const char* GetString(unsigned int auiIndex)
{
    switch (auiIndex)
    {
    case 18:
        return "BaseColor";
    case 19:
        return "BaseColorScale";
    case 0:
        return "PropertyColor";
    case 1:
        return "AlphaTestRef";
    case 2:
        return "MembraneRimColor";
    case 3:
        return "MembraneVars";
    case 4:
        return "PLightPositionX";
    case 5:
        return "PLightPositionY";
    case 6:
        return "PLightPositionZ";
    case 7:
        return "PSpotDirX";
    case 8:
        return "PSpotDirY";
    case 9:
        return "PSpotDirZ";
    case 10:
        return "PSpotPower";
    case 11:
        return "PSpotAngle";
    case 12:
        return "PLightingRadiusInverseSquared";
    case 13:
        return "PLightColorR";
    case 14:
        return "PLightColorG";
    case 15:
        return "PLightColorB";
    case 16:
        return "DLightColor";
    case 17:
        return "CameraData";
    case 20:
        return "LightingInfluence";
    case 21:
        return "EnvmapScale";
    case 22:
        return "PipboyParams";
    case 23:
        return "UIMaskRectParams";
    case 24:
        return "UIMaskRects";
    case 25:
        return "UIMaskRectColors";
    case 26:
        return "OcclusionMapSize";
    default:
        return "Add-your-constant-to-BSXShaderPixelConstants::GetString()";
    }
}
}
}   // namespace f4m_1428df2f0

// @f4 0x1428df470
namespace f4m_1428df470 {
uint32_t FUN_1428df470(uint32_t index)
{
    switch (index)
    {
    case 0:  return 1;
    case 1:  return 1;
    case 2:  return 1;
    case 3:  return 1;
    case 4:  return 1;
    case 5:  return 1;
    case 6:  return 1;
    case 7:  return 1;
    case 8:  return 1;
    case 9:  return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    case 14: return 1;
    case 15: return 1;
    case 16: return 1;
    case 22: return 1;
    case 23: return 1;
    case 24: return 0x10;
    case 25: return 0x10;
    case 26: return 0;
    default: return 0;
    }
}
}   // namespace f4m_1428df470

// @f4 0x1428df510
namespace f4m_1428df510 {
extern const char DAT_14309ffd8[];

const char* FUN_1428df510(uint32_t index)
{
    switch (index)
    {
    case 0: return "BaseSampler";
    case 1: return "NormalSampler";
    case 2: return "NoiseSampler";
    case 3: return "DepthSampler";
    case 4: return "GrayscaleSampler";
    case 5: return "EnvmapSampler";
    case 6: return "PipboyScreenSampler";
    case 7: return "EnvmapMaskSampler";
    case 8: return "OcclusionSampler";
    default: return DAT_14309ffd8;
    }
}
}   // namespace f4m_1428df510

// @f4 0x1428df5b0
namespace f4m_1428df5b0 {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

ShaderMacro* FUN_1428df5b0(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKINNED";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "TEXTURE";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "INDEXED_TEXTURE";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "FALLOFF";
        macro.definition = "";
    }
    if (flags & 0x200000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "RGB_FALLOFF";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ADDBLEND";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTBLEND";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARTICLES";
        macro.definition = "";
    }
    if (flags & 0x100) {
        ShaderMacro& macro = macros[count++];
        macro.name = "STRIP_PARTICLES";
        macro.definition = "";
    }
    if (flags & 0x200) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MEMBRANE";
        macro.definition = "";
    }
    if (flags & 0x400) {
        ShaderMacro& macro = macros[count++];
        macro.name = "LIGHTING";
        macro.definition = "";
    }
    if (flags & 0x800) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PROJECTED_UV";
        macro.definition = "";
    }
    if (flags & 0x1000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SOFT";
        macro.definition = "";
    }
    if (flags & 0x2000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRAYSCALE_TO_COLOR";
        macro.definition = "";
    }
    if (flags & 0x4000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRAYSCALE_TO_ALPHA";
        macro.definition = "";
    }
    if (flags & 0x8000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "IGNORE_TEX_ALPHA";
        macro.definition = "";
    }
    if (flags & 0x10000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTBLEND_DECAL";
        macro.definition = "";
    }
    if (flags & 0x20000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ALPHA_TEST";
        macro.definition = "";
    }
    if (flags & 0x40000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKY_OBJECT";
        macro.definition = "";
    }
    if (flags & 0x80000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVMAP";
        macro.definition = "";
    }
    if (flags & 0x100000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PIPBOY_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x400000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARTICLE_DISTORTION";
        macro.definition = "";
    }
    if (flags & 0x800000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "NORMALS";
        macro.definition = "";
    }
    if (flags & 0x1000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVCUBE_RAIN";
        macro.definition = "";
    }
    if (flags & 0x2000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVCUBE_SNOW";
        macro.definition = "";
    }
    if (flags & 0x4000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "EYE";
        macro.definition = "";
    }
    if (flags & 0x8000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "UI_MASK_RECTS";
        macro.definition = "";
    }
    if (flags & 0x10000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "DECAL";
        macro.definition = "";
    }
    if (flags & 0x20000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MERGE_INSTANCED";
        macro.definition = "";
    }
    if (flags & 0x40000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PREMULTIPLY_ALPHA";
        macro.definition = "";
    }
    macros[count].name = 0;
    macros[count].definition = 0;
    return macros;
}
}   // namespace f4m_1428df5b0

// @f4 0x1428df990
namespace f4m_1428df990 {
uint32_t FUN_1428df990(uint32_t value)
{
    return value & 0xb7ff1fff;
}
}   // namespace f4m_1428df990

// @f4 0x1428df9a0
namespace f4m_1428df9a0 {
uint32_t FUN_1428df9a0(uint32_t flags)
{
    if ((flags & 0x200) == 0)
        flags &= 0xfffffffd;
    return flags & 0xdffbffff;
}
}   // namespace f4m_1428df9a0

// @f4 0x1428df9c0
namespace f4m_1428df9c0 {
int FUN_1428df9c0(void* self) { return 27; }
}   // namespace f4m_1428df9c0

// @f4 0x1428df9d0
namespace f4m_1428df9d0 {
extern const char DAT_1430a0180[];

// The name of slot index (0 "DistantTreeBlock", 1 "Depth").
const char* FUN_1428df9d0(uint32_t index)
{
    switch (index) {
    case 0:
        return "DistantTreeBlock";
    case 1:
        return "Depth";
    }
    return DAT_1430a0180;
}
}   // namespace f4m_1428df9d0

// @f4 0x1428dfa00
namespace f4m_1428dfa00 {
extern const char DAT_1430a01d0[];

const char* FUN_1428dfa00(uint32_t index)
{
    switch (index)
    {
    case 0: return "InstanceData";
    case 1: return "WorldViewProj";
    case 2: return "FogParam";
    case 3: return "FogNearColor";
    case 4: return "FogFarColor";
    case 5: return "DiffuseDir";
    case 6: return "IndexScale";
    }
    return DAT_1430a01d0;
}
}   // namespace f4m_1428dfa00

// @f4 0x1428dfa80
namespace f4m_1428dfa80 {
// src: reasoned name (maps a small type code to its value; unknown codes give 0)
int FUN_1428dfa80(uint32_t type)
{
    switch (type) {
    case 1:
        return 4;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 0:
        return 0x96;
    }
    return 0;
}
}   // namespace f4m_1428dfa80

// @f4 0x1428dfad0
namespace f4m_1428dfad0 {
extern const char DAT_1430a0230[];

// The name of constant index (0 "DiffuseColor", 1 "AmbientColor").
const char* FUN_1428dfad0(uint32_t index)
{
    switch (index) {
    case 0:
        return "DiffuseColor";
    case 1:
        return "AmbientColor";
    }
    return DAT_1430a0230;
}
}   // namespace f4m_1428dfad0

// @f4 0x1428dfb00
namespace f4m_1428dfb00 {
// 1 for the values 0 and 1, 0 otherwise.
uint32_t FUN_1428dfb00(uint32_t value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 1;
    }
    return 0;
}
}   // namespace f4m_1428dfb00

// @f4 0x1428dfb20
namespace f4m_1428dfb20 {
// src: an error string in the executable names BSDistantTreeShaderSamplers::GetString().
class BSDistantTreeShaderSamplers
{
public:
    static const char* GetString(uint32_t index);
};

const char* BSDistantTreeShaderSamplers::GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "Diffuse";
    default:
        return "Add-your-constant-to-BSDistantTreeShaderSamplers::GetString()";
    }
}
}   // namespace f4m_1428dfb20

// @f4 0x1428dfb40
namespace f4m_1428dfb40 {
struct ShaderMacro
{
    const char* name;
    const char* value;
};

ShaderMacro* FUN_1428dfb40(uint32_t mode, ShaderMacro* macros)
{
    uint32_t count = 0;
    if (mode == 1)
    {
        count = mode;
        macros[0].name = "RENDER_DEPTH";
        macros[0].value = "";
    }
    macros[count].name = 0;
    macros[count].value = 0;
    return macros;
}
}   // namespace f4m_1428dfb40

// @f4 0x1428dfb80
namespace f4m_1428dfb80 {
// Returns the value it was given unchanged.
int FUN_1428dfb80(int value)
{
    return value;
}
}   // namespace f4m_1428dfb80

// @f4 0x1428dfb90
namespace f4m_1428dfb90 {
// Returns the value it was given unchanged.
int FUN_1428dfb90(int value)
{
    return value;
}
}   // namespace f4m_1428dfb90

// @f4 0x1428dfba0
namespace f4m_1428dfba0 {
int FUN_1428dfba0(void* self) { return 7; }
}   // namespace f4m_1428dfba0

// @f4 0x1428dfbb0
namespace f4m_1428dfbb0 {
// Returns the name of a water shader vertex constant by index.  src: a string in the executable (the default case
// names the function)

namespace BSWaterShaderVertexConstants
{
	const char* GetString(uint32_t a_index)
	{
		switch (a_index) {
		case 0:
			return "WorldViewProj";
		case 1:
			return "World";
		case 2:
			return "QPosAdjust";
		case 3:
			return "ObjectUV";
		case 4:
			return "NormalsScroll0";
		case 5:
			return "NormalsScroll1";
		case 6:
			return "NormalsScale";
		case 7:
			return "ClipVolume";
		default:
			return "Add-your-constant-to-BSWaterShaderVertexConstants::GetString()";
		}
	}
}
}   // namespace f4m_1428dfbb0

// @f4 0x1428dfc40
namespace f4m_1428dfc40 {
int FUN_1428dfc40(unsigned int code)
{
    switch (code)
    {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_1428dfc40

// @f4 0x1428dfca0
namespace f4m_1428dfca0 {
extern uint8_t DAT_143094048[];
extern uint8_t DAT_143094058[];
extern uint8_t DAT_143095aa0[];
extern uint8_t DAT_14309be20[];
extern uint8_t DAT_14309e708[];
extern uint8_t DAT_14309f678[];
extern uint8_t DAT_14309fc58[];
extern uint8_t DAT_1430a0348[];
extern uint8_t DAT_1430a0358[];
extern uint8_t DAT_1430a0368[];
extern uint8_t DAT_1430a0380[];
extern uint8_t DAT_1430a0390[];
extern uint8_t DAT_1430a03a0[];
extern uint8_t DAT_1430a03b0[];
extern uint8_t DAT_1430a03c0[];
extern uint8_t DAT_1430a03d0[];
extern uint8_t DAT_1430a03e0[];
extern uint8_t DAT_1430a03f0[];
extern uint8_t DAT_1430a03fc[];
extern uint8_t DAT_1430a0408[];
extern uint8_t DAT_1430a0418[];
extern uint8_t DAT_1430a0428[];
extern uint8_t DAT_1430a0438[];
extern uint8_t DAT_1430a0448[];
extern uint8_t DAT_1430a0458[];
extern uint8_t DAT_1430a0468[];
extern uint8_t DAT_1430a0480[];

uint8_t * FUN_1428dfca0(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return DAT_14309be20;
  case 1:
    return DAT_1430a0348;
  case 2:
    return DAT_1430a0358;
  case 3:
    return DAT_1430a0368;
  case 4:
    return DAT_1430a0380;
  case 5:
    return DAT_1430a0390;
  case 6:
    return DAT_1430a03a0;
  case 7:
    return DAT_1430a03b0;
  case 8:
    return DAT_1430a03c0;
  case 9:
    return DAT_14309fc58;
  case 10:
    return DAT_1430a03d0;
  case 0xb:
    return DAT_1430a03e0;
  case 0xc:
    return DAT_1430a03f0;
  case 0xd:
    return DAT_1430a03fc;
  case 0xe:
    return DAT_14309f678;
  case 0xf:
    return DAT_1430a0408;
  case 0x10:
    return DAT_1430a0418;
  case 0x11:
    return DAT_14309e708;
  case 0x12:
    return DAT_1430a0428;
  case 0x13:
    return DAT_1430a0438;
  case 0x14:
    return DAT_1430a0448;
  case 0x15:
    return DAT_1430a0458;
  case 0x16:
    return DAT_1430a0468;
  case 0x17:
    return DAT_143095aa0;
  case 0x18:
    return DAT_143094048;
  case 0x19:
    return DAT_143094058;
  default:
    return DAT_1430a0480;
  }
}
}   // namespace f4m_1428dfca0

// @f4 0x1428dfe10
namespace f4m_1428dfe10 {
// FUN_1428dfe10 (src: reasoned from jump-table dispatch in the executable).
// Returns a small category code for an unsigned selector.
int FUN_1428dfe10(unsigned int x)
{
    switch (x)
    {
    case 0:  return 4;
    case 1:  return 1;
    case 2:  return 1;
    case 3:  return 1;
    case 4:  return 1;
    case 5:  return 1;
    case 6:  return 1;
    case 7:  return 1;
    case 8:  return 1;
    case 9:  return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    case 14: return 1;
    case 15: return 1;
    case 16: return 8;
    case 17: return 8;
    case 18: return 1;
    case 19: return 1;
    case 20: return 1;
    case 21: return 1;
    case 22: return 1;
    case 23: return 1;
    case 24: return 1;
    case 25: return 1;
    default: return 0;
    }
}
}   // namespace f4m_1428dfe10

// @f4 0x1428dfeb0
namespace f4m_1428dfeb0 {
extern "C" char DAT_1430a0578[];

// FUN_1428dfeb0 (src: reasoned from the sampler-name jump table in the executable).
char const* FUN_1428dfeb0(unsigned int x)
{
    switch (x)
    {
    case 0:  return "ReflectionSampler";
    case 1:  return "RefractionSampler";
    case 2:  return "DisplacementSampler";
    case 3:  return "CubeMapSampler";
    case 4:  return "Normals01Sampler";
    case 5:  return "Normals02Sampler";
    case 6:  return "Normals03Sampler";
    case 7:  return "DepthSampler";
    case 8:  return "HalfResDepthSampler";
    case 9:  return "SSRSampler";
    case 10: return "SSRBlendSampler";
    case 11: return "MaterialIdSampler";
    default: return (char const*)DAT_1430a0578;
    }
}
}   // namespace f4m_1428dfeb0

// @f4 0x1428dff70
namespace f4m_1428dff70 {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

extern const char* DAT_1438cbd50[];

ShaderMacro* FUN_1428dff70(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    {
        ShaderMacro& macro = macros[count++];
        macro.name = "WATER";
        macro.definition = "";
    }
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "NORMAL_TEXCOORD";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "REFLECTIONS";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "REFRACTIONS";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "DEPTH";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "WADING";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "INTERIOR";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VERTEX_ALPHA_DEPTH";
        macro.definition = "";
    }
    if (flags & 0x100) {
        ShaderMacro& macro = macros[count++];
        macro.name = "CUBEMAP";
        macro.definition = "";
    }
    if (flags & 0x200) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SSLR";
        macro.definition = "";
    }
    if (flags & 0x400) {
        ShaderMacro& macro = macros[count++];
        macro.name = "CLIP_VOLUME";
        macro.definition = "";
    }
    if (flags & 0x1000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "UNDERWATER";
        macro.definition = "";
    }

    unsigned technique = (flags >> 13) & 15;
    switch (technique) {
    case 8: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LOD";
        macro.definition = "";
        break;
    }
    case 9: {
        ShaderMacro& macro = macros[count++];
        macro.name = "STENCIL";
        macro.definition = "";
        break;
    }
    case 10: {
        ShaderMacro& macro = macros[count++];
        macro.name = "STENCIL_DISPLACEMENT";
        macro.definition = "";
        break;
    }
    case 11: {
        ShaderMacro& macro = macros[count++];
        macro.name = "SIMPLE";
        macro.definition = "";
        break;
    }
    case 12: {
        ShaderMacro& macro = macros[count++];
        macro.name = "FOG";
        macro.definition = "";
        break;
    }
    }

    unsigned lightCount = technique < 8 ? technique : 0;
    if (lightCount) {
        ShaderMacro& specular = macros[count++];
        ShaderMacro& lights = macros[count++];
        specular.name = "SPECULAR";
        specular.definition = "";
        const char* lightCountText = DAT_1438cbd50[lightCount];
        lights.name = "NUM_SPECULAR_LIGHTS";
        lights.definition = lightCountText;
    }
    macros[count].name = 0;
    macros[count].definition = 0;
    return macros;
}
}   // namespace f4m_1428dff70
