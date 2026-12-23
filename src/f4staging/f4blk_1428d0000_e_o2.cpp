// src/f4staging/f4blk_1428d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428de4c0
namespace f4m_1428de4c0 {
uint32_t FUN_1428de4c0(uint32_t flags)
{
    flags &= 0xffff2fff;
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    return flags;
}
}   // namespace f4m_1428de4c0

// @f4 0x1428de4f0
namespace f4m_1428de4f0 {
uint32_t FUN_1428de4f0(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}
}   // namespace f4m_1428de4f0

// @f4 0x1428de520
namespace f4m_1428de520 {
uint32_t FUN_1428de520(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}
}   // namespace f4m_1428de520

// @f4 0x1428de550
namespace f4m_1428de550 {
uint32_t FUN_1428de550(uint32_t value)
{
    return value & 0xffffefe7;
}
}   // namespace f4m_1428de550

// @f4 0x1428de560
namespace f4m_1428de560 {
// Reports a zero result for a lookup that found nothing.
int FUN_1428de560(int handle)
{
    (void)handle;
    return 0;
}
}   // namespace f4m_1428de560

// @f4 0x1428de570
namespace f4m_1428de570 {
extern unsigned char DAT_1467336c8[];
void FUN_1428de600(void*, int, const char*, int);

void* FUN_1428de570()
{
    FUN_1428de600(DAT_1467336c8, 0x14, "%u", 0x1c7);
    return DAT_1467336c8;
}
}   // namespace f4m_1428de570

// @f4 0x1428de5b0
namespace f4m_1428de5b0 {
extern unsigned char DAT_1467336c8[];
void FUN_1428de600(void*, int, const char*, int);

void* FUN_1428de5b0()
{
    FUN_1428de600(DAT_1467336c8, 0x14, "%u", 0x1c7);
    return DAT_1467336c8;
}
}   // namespace f4m_1428de5b0

// @f4 0x1428de600
namespace f4m_1428de600 {
// Formats into a 20-character buffer.
int FUN_1428de600(char* buffer, size_t count, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return _vsnprintf_s(buffer, 0x14, count, format, args);
}
}   // namespace f4m_1428de600

// @f4 0x1428de770
namespace f4m_1428de770 {
// src: PC_PDB_2019 0x1428de770 (BSDFCompositeShaderPixelConstants::GetSize)
//
// A namespace-scope function (the mangled name is
// ?GetSize@BSDFCompositeShaderPixelConstants@@YAIII@Z — namespace, not class).
// The cases are written as separate `return 1;` statements: that is what keeps
// cl's dense-switch jump table (13 identical entries into one block), while a
// grouped `case 0: … case 12:` falls to a `cmp/setbe` range test.
namespace BSDFCompositeShaderPixelConstants {

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique)
{
    switch (auiIndex)
    {
    case 0: return 1;
    case 1: return 1;
    case 2: return 1;
    case 3: return 1;
    case 4: return 1;
    case 5: return 1;
    case 6: return 1;
    case 7: return 1;
    case 8: return 1;
    case 9: return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    default: return 0;
    }
}

}
}   // namespace f4m_1428de770

// @f4 0x1428de7d0
namespace f4m_1428de7d0 {
extern uint8_t DAT_143094008[];
extern uint8_t DAT_1430941b8[];
extern uint8_t DAT_143095af0[];
extern uint8_t DAT_14309e810[];
extern uint8_t DAT_14309e830[];
extern uint8_t DAT_14309e8a8[];
extern uint8_t DAT_14309f708[];
extern uint8_t DAT_14309f718[];
extern uint8_t DAT_14309f728[];
extern uint8_t DAT_14309f738[];
extern uint8_t DAT_14309f748[];
extern uint8_t DAT_14309f758[];
extern uint8_t DAT_14309f768[];
extern uint8_t DAT_14309f780[];
extern uint8_t DAT_14309f798[];
extern uint8_t DAT_14309f7a8[];

uint8_t * FUN_1428de7d0(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return DAT_14309e810;
  case 1:
    return DAT_1430941b8;
  case 2:
    return DAT_14309f708;
  case 3:
    return DAT_14309e830;
  case 4:
    return DAT_14309f718;
  case 5:
    return DAT_14309f728;
  case 6:
    return DAT_14309f738;
  case 7:
    return DAT_143094008;
  case 8:
    return DAT_14309f748;
  case 9:
    return DAT_143095af0;
  case 10:
    return DAT_14309f758;
  case 0xb:
    return DAT_14309f768;
  case 0xc:
    return DAT_14309f780;
  case 0xd:
    return DAT_14309f798;
  case 0xe:
    return DAT_14309f7a8;
  default:
    return DAT_14309e8a8;
  }
}
}   // namespace f4m_1428de7d0

// @f4 0x1428de8c0
namespace f4m_1428de8c0 {
// One preprocessor define handed to the shader compiler: a name and its value, the list ending with an
// all-null entry.
struct ShaderDefine_1428de8c0
{
    const char* name;        // 0x00
    const char* definition;  // 0x08
};

extern bool DAT_146721bc6;   // emissive output goes to its own render target
extern bool DAT_146721bc7;   // specular output goes to its own render target

// Fills the define list for a deferred lighting shader technique from its flag bits and the output settings, and returns the list.
ShaderDefine_1428de8c0* FUN_1428de8c0(uint32_t technique, ShaderDefine_1428de8c0* defines)
{
    uint32_t count = 0;

    if (technique & 0x1)
    {
        count = 1;
        defines[0].name = "TEXTURE";
        defines[0].definition = "";
    }
    if (technique & 0x8)
    {
        defines[count].name = "BASE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x10)
    {
        defines[count].name = "GEOMETRY";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20)
    {
        defines[count].name = "ENVMAP";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40)
    {
        defines[count].name = "FOG";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x800)
    {
        defines[count].name = "SSLR";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80)
    {
        defines[count].name = "SSSSS_FIRST_PASS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x100)
    {
        defines[count].name = "SSSSS_SECOND_PASS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x10000)
    {
        defines[count].name = "TILED_LIGHTS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x1000)
    {
        defines[count].name = "DECAL";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x2000)
    {
        defines[count].name = "DECALPROJ_NORMAL";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x4000)
    {
        defines[count].name = "DEBUG_SIMPLELIGHTING";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20000)
    {
        defines[count].name = "WETNESS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40000)
    {
        defines[count].name = "PARALLAX_OCCLUSION_MAPPING";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80000)
    {
        defines[count].name = "PARALLAX_OCCLUSION_MAPPING_SHADOWS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x100000)
    {
        defines[count].name = "WRITE_ALPHA_MASK";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8000)
    {
        defines[count].name = "UNDERWATER";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x200)
    {
        defines[count].name = "APPLY_AO";
        defines[count].definition = "";
        ++count;
    }
    if (DAT_146721bc6)
    {
        defines[count].name = "RGBEMIT";
        defines[count].definition = "";
        ++count;
    }
    if (DAT_146721bc7)
    {
        defines[count].name = "RGBSPEC";
        defines[count].definition = "";
        ++count;
    }
    defines[count].name = NULL;
    defines[count].definition = NULL;
    return defines;
}
}   // namespace f4m_1428de8c0

// @f4 0x1428deb50
namespace f4m_1428deb50 {
uint32_t FUN_1428deb50(uint32_t value)
{
    return value & 0xffe07011;
}
}   // namespace f4m_1428deb50

// @f4 0x1428deb60
namespace f4m_1428deb60 {
bool FUN_142857c30(uint32_t flags);

uint32_t FUN_1428deb60(uint32_t flags)
{
    uint32_t result = flags & 0xfffffbe9;
    if (FUN_142857c30(flags))
        result |= 0x10000;
    else
        result &= ~0x10000;
    return result;
}
}   // namespace f4m_1428deb60

// @f4 0x1428def90
namespace f4m_1428def90 {
// Returns the index it was given unchanged.
int FUN_1428def90(int index)
{
    return index;
}
}   // namespace f4m_1428def90

// @f4 0x1428defa0
namespace f4m_1428defa0 {
// Returns the identifier it was given unchanged.
int FUN_1428defa0(int id)
{
    return id;
}
}   // namespace f4m_1428defa0

// @f4 0x1428defb0
namespace f4m_1428defb0 {
int FUN_1428defb0(void* self) { return 15; }
}   // namespace f4m_1428defb0

// @f4 0x1428defc0
namespace f4m_1428defc0 {
extern const char DAT_14309fae0[];

// The name of constant index (0 "World", 1 "QuadTransform").
const char* FUN_1428defc0(uint32_t index)
{
    switch (index) {
    case 0:
        return "World";
    case 1:
        return "QuadTransform";
    }
    return DAT_14309fae0;
}
}   // namespace f4m_1428defc0

// @f4 0x1428deff0
namespace f4m_1428deff0 {
// 4 for 0, 1 for 1, 0 otherwise.
uint32_t FUN_1428deff0(uint32_t value)
{
    switch (value) {
    case 0:
        return 4;
    case 1:
        return 1;
    }
    return 0;
}
}   // namespace f4m_1428deff0
