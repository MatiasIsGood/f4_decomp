// src/f4staging/f4blk_142800000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142802010
namespace f4m_142802010 {
struct Table;
extern const Table DAT_1430875c8;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142802010(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_1430875c8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802010

// @f4 0x142802040
namespace f4m_142802040 {
struct Table;
extern const Table DAT_143087728;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142802040(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087728;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802040

// @f4 0x142802070
namespace f4m_142802070 {
struct Descriptor
{
    const char* unknown000;
    unsigned char* unknown008;
    const char* unknown010;
    unsigned char* unknown018;
    void* unknown020;
    void* unknown028;
};

extern unsigned char DAT_143087888[];
extern unsigned char DAT_142c4bb83[];

Descriptor* FUN_142802070(void* object, Descriptor* descriptor)
{
    descriptor->unknown000 = "TEXTAP";
    descriptor->unknown008 = DAT_143087888;
    descriptor->unknown010 = "COLORRANGE";
    descriptor->unknown018 = DAT_142c4bb83;
    descriptor->unknown020 = nullptr;
    descriptor->unknown028 = nullptr;
    return descriptor;
}
}   // namespace f4m_142802070

// @f4 0x1428020b0
namespace f4m_1428020b0 {
extern const char DAT_143087464[];
extern const char DAT_143087a08[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087a08;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428020b0

// @f4 0x1428020f0
namespace f4m_1428020f0 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428020f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428020f0

// @f4 0x142802130
namespace f4m_142802130 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802130(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802130

// @f4 0x142802170
namespace f4m_142802170 {
extern const char DAT_143087464[];
extern const char DAT_143087460[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802170(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087460;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802170

// @f4 0x1428021b0
namespace f4m_1428021b0 {
extern const char DAT_143087464[];
extern const char DAT_1430875c8[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428021b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_1430875c8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428021b0

// @f4 0x1428021f0
namespace f4m_1428021f0 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428021f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428021f0

// @f4 0x142802230
namespace f4m_142802230 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802230(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802230

// @f4 0x142802270
namespace f4m_142802270 {
extern const char DAT_143087464[];
extern const char DAT_143087a08[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802270(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087a08;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802270

// @f4 0x1428022b0
namespace f4m_1428022b0 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428022b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428022b0

// @f4 0x1428022f0
namespace f4m_1428022f0 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428022f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428022f0

// @f4 0x142802330
namespace f4m_142802330 {
extern const char DAT_143087464[];
extern const char DAT_143087460[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802330(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087460;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802330

// @f4 0x142802370
namespace f4m_142802370 {
extern const char DAT_143087464[];
extern const char DAT_1430875c8[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802370(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_1430875c8;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802370

// @f4 0x1428023b0
namespace f4m_1428023b0 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428023b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428023b0

// @f4 0x1428023f0
namespace f4m_1428023f0 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428023f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428023f0

// @f4 0x142802430
namespace f4m_142802430 {
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_143094680[];  // "COC_GENERATION"

struct ShaderMacro
{
    const char* Name;
    const char* Definition;
};

// BSImagespaceShaderBokehDepthOfFieldPass1::GetImagespaceFXMacros  // src: PDB 1.10.155
ShaderMacro* FUN_142802430(void* aSelf, ShaderMacro* apMacros)
{
    apMacros[0].Name = DAT_143094680;
    apMacros[0].Definition = (const char*)DAT_142c4bb83;
    apMacros[1].Name = nullptr;
    apMacros[1].Definition = nullptr;
    return apMacros;
}
}   // namespace f4m_142802430

// @f4 0x142802460
namespace f4m_142802460 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HORIZONTAL_BLUR" entry.  src: STRING "HORIZONTAL_BLUR"
Descriptor* FUN_142802460(Describer* describer, Descriptor* out)
{
    out->name = "HORIZONTAL_BLUR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802460

// @f4 0x142802490
namespace f4m_142802490 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VERTICAL_BLUR" entry.  src: STRING "VERTICAL_BLUR"
Descriptor* FUN_142802490(Describer* describer, Descriptor* out)
{
    out->name = "VERTICAL_BLUR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802490

// @f4 0x1428024c0
namespace f4m_1428024c0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COMPOSITE" entry.  src: STRING "COMPOSITE"
Descriptor* FUN_1428024c0(Describer* describer, Descriptor* out)
{
    out->name = "COMPOSITE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428024c0

// @f4 0x1428024f0
namespace f4m_1428024f0 {
struct ShaderMacro_1428024f0 {
    const char* name;
    const char* value;
    ShaderMacro_1428024f0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428024f0 {
    ShaderMacro_1428024f0 entries[3];
};

extern const char DAT_142dc68f0[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308c508[];

struct BSImagespaceShaderBokehDepthOfFieldPass4Fogged {
    ShaderMacroTable_1428024f0 FUN_1428024f0();
};

ShaderMacroTable_1428024f0 BSImagespaceShaderBokehDepthOfFieldPass4Fogged::FUN_1428024f0()
{
    ShaderMacroTable_1428024f0 defines = { {
        ShaderMacro_1428024f0(DAT_142dc68f0, DAT_142c4bb83),
        ShaderMacro_1428024f0(DAT_14308c508, DAT_142c4bb83),
        ShaderMacro_1428024f0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428024f0

// @f4 0x142802530
namespace f4m_142802530 {
extern const char DAT_143087464[];
extern const char DAT_143087a08[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** FUN_142802530(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087a08;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802530

// @f4 0x142802570
namespace f4m_142802570 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802570(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802570

// @f4 0x1428025b0
namespace f4m_1428025b0 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428025b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428025b0

// @f4 0x1428025f0
namespace f4m_1428025f0 {
// A shader preprocessor define (D3D_SHADER_MACRO layout).
struct ShaderMacro1428025f0 {
    const char* name;
    const char* definition;
};

// Stand-in for BSImagespaceShaderBrightPassBlur3.
struct BrightPassBlur3Shader1428025f0 {
    ShaderMacro1428025f0* FUN_1428025f0(ShaderMacro1428025f0* defines);
};

// src: RTTI - BSImagespaceShaderBrightPassBlur3, virtual function slot 17: the shader's defines, null-terminated.
ShaderMacro1428025f0* BrightPassBlur3Shader1428025f0::FUN_1428025f0(ShaderMacro1428025f0* defines)
{
    defines[0].name = "TEXTAP";
    defines[0].definition = "3";
    defines[1].name = "BRIGHTPASS";
    defines[1].definition = "";
    defines[2].name = NULL;
    defines[2].definition = NULL;
    return defines;
}
}   // namespace f4m_1428025f0

// @f4 0x142802630
namespace f4m_142802630 {
struct ShaderDefine
{
    const char* name;
    const char* definition;
};

extern const char DAT_1430875c8[];
extern const char DAT_142c4bb83[];

struct ImageSpaceShaderTechnique
{
    ShaderDefine* GetDefines(ShaderDefine* defines);
};

// src: reasoned name (fills the shader define list ending in a null entry)
ShaderDefine* ImageSpaceShaderTechnique::GetDefines(ShaderDefine* defines)
{
    defines[0].name = "TEXTAP";
    defines[0].definition = DAT_1430875c8;
    defines[1].name = "BRIGHTPASS";
    defines[1].definition = DAT_142c4bb83;
    defines[2].name = 0;
    defines[2].definition = 0;
    return defines;
}
}   // namespace f4m_142802630

// @f4 0x142802670
namespace f4m_142802670 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802670(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802670

// @f4 0x1428026b0
namespace f4m_1428026b0 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428026b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428026b0

// @f4 0x1428026f0
namespace f4m_1428026f0 {
struct Descriptor
{
    const char* unknown000;
    unsigned char* unknown008;
    const char* unknown010;
    unsigned char* unknown018;
    const char* unknown020;
    unsigned char* unknown028;
    void* unknown030;
    void* unknown038;
};

extern unsigned char DAT_143087a08[];
extern unsigned char DAT_143089ef4[];
extern unsigned char DAT_142c4bb83[];

Descriptor* FUN_1428026f0(void* object, Descriptor* descriptor)
{
    descriptor->unknown000 = "TEXTAP";
    descriptor->unknown008 = DAT_143087a08;
    descriptor->unknown010 = "GRIDSIZE_Y";
    descriptor->unknown018 = DAT_143089ef4;
    descriptor->unknown020 = "BRIGHTPASS";
    descriptor->unknown028 = DAT_142c4bb83;
    descriptor->unknown030 = nullptr;
    descriptor->unknown038 = nullptr;
    return descriptor;
}
}   // namespace f4m_1428026f0

// @f4 0x142802740
namespace f4m_142802740 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802740(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802740

// @f4 0x142802790
namespace f4m_142802790 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802790(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802790

// @f4 0x1428027e0
namespace f4m_1428027e0 {
extern const char DAT_143087464[];
extern const char DAT_143087460[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428027e0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087460;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_1428027e0

// @f4 0x142802830
namespace f4m_142802830 {
extern const char DAT_143087464[];
extern const char DAT_1430875c8[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802830(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_1430875c8;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802830

// @f4 0x142802880
namespace f4m_142802880 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802880(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802880

// @f4 0x1428028d0
namespace f4m_1428028d0 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428028d0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428028d0

// @f4 0x142802910
namespace f4m_142802910 {
struct ShaderMacro_142802910 {
    const char* name;
    const char* value;

    ShaderMacro_142802910(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802910 {
    ShaderMacro_142802910 entries[5];
};

extern const char DAT_143087464[];   // "TEXTAP"
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_143088790[];   // "BRIGHTPASS"
extern const char DAT_143089ef8[];   // "GRIDSIZE_Y"
extern const char DAT_1430893f8[];   // "1010"
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS {
    ShaderMacroTable_142802910 FUN_142802910();
};

ShaderMacroTable_142802910 BSImagespaceShaderBrightPassHDRBlurY15_1024CS::FUN_142802910()
{
    ShaderMacroTable_142802910 defines = { {
        ShaderMacro_142802910(DAT_143087464, DAT_143087ce8),
        ShaderMacro_142802910(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_142802910(DAT_143089ef8, DAT_1430893f8),
        ShaderMacro_142802910(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_142802910(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802910

// @f4 0x142802970
namespace f4m_142802970 {
struct ShaderMacro_142802970 {
    const char* name;
    const char* value;

    ShaderMacro_142802970(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802970 {
    ShaderMacro_142802970 entries[5];
};

extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];
extern const char DAT_143088790[];
extern const char DAT_143089ef8[];
extern const char DAT_14308a8a4[];
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_180CS {
    ShaderMacroTable_142802970 FUN_142802970();
};

ShaderMacroTable_142802970 BSImagespaceShaderBrightPassHDRBlurY15_180CS::FUN_142802970()
{
    ShaderMacroTable_142802970 defines = { {
        ShaderMacro_142802970(DAT_143087464, DAT_143087ce8),
        ShaderMacro_142802970(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_142802970(DAT_143089ef8, DAT_14308a8a4),
        ShaderMacro_142802970(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_142802970(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802970

// @f4 0x1428029d0
namespace f4m_1428029d0 {
struct ShaderMacro_1428029d0 {
    const char* name;
    const char* value;

    ShaderMacro_1428029d0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428029d0 {
    ShaderMacro_1428029d0 entries[5];
};

extern const char DAT_143087464[];   // "TEXTAP"
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];
extern const char DAT_143088790[];   // "BRIGHTPASS"
extern const char DAT_143089ef8[];   // "GRIDSIZE_Y"
extern const char DAT_143089ef4[];
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_270CS {
    ShaderMacroTable_1428029d0 FUN_1428029d0();
};

ShaderMacroTable_1428029d0 BSImagespaceShaderBrightPassHDRBlurY15_270CS::FUN_1428029d0()
{
    ShaderMacroTable_1428029d0 defines = { {
        ShaderMacro_1428029d0(DAT_143087464, DAT_143087ce8),
        ShaderMacro_1428029d0(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_1428029d0(DAT_143089ef8, DAT_143089ef4),
        ShaderMacro_1428029d0(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_1428029d0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428029d0

// @f4 0x142802a30
namespace f4m_142802a30 {
struct Pair142802a30 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142802a30* FUN_142802a30(void* self, Pair142802a30* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802a30

// @f4 0x142802a40
namespace f4m_142802a40 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SCALE_BIAS" entry.  src: STRING "SCALE_BIAS"
Descriptor* FUN_142802a40(Describer* describer, Descriptor* out)
{
    out->name = "SCALE_BIAS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802a40

// @f4 0x142802a70
namespace f4m_142802a70 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_DEPTH" entry.  src: STRING "COPY_DEPTH"
Descriptor* FUN_142802a70(Describer* describer, Descriptor* out)
{
    out->name = "COPY_DEPTH";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802a70

// @f4 0x142802aa0
namespace f4m_142802aa0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_STENCIL" entry.  src: STRING "COPY_STENCIL"
Descriptor* FUN_142802aa0(Describer* describer, Descriptor* out)
{
    out->name = "COPY_STENCIL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802aa0

// @f4 0x142802ad0
namespace f4m_142802ad0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VIS_ALPHA" entry.  src: STRING "VIS_ALPHA"
Descriptor* FUN_142802ad0(Describer* describer, Descriptor* out)
{
    out->name = "VIS_ALPHA";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802ad0

// @f4 0x142802b00
namespace f4m_142802b00 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_STENCIL_AND_WATER_MAT_ID" entry.  src: STRING "COPY_STENCIL_AND_WATER_MAT_ID"
Descriptor* FUN_142802b00(Describer* describer, Descriptor* out)
{
    out->name = "COPY_STENCIL_AND_WATER_MAT_ID";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b00

// @f4 0x142802b30
namespace f4m_142802b30 {
struct Pair142802b30 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142802b30* FUN_142802b30(void* self, Pair142802b30* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b30

// @f4 0x142802b40
namespace f4m_142802b40 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "FOGGED" entry.  src: STRING "FOGGED"
Descriptor* FUN_142802b40(Describer* describer, Descriptor* out)
{
    out->name = "FOGGED";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b40

// @f4 0x142802b70
namespace f4m_142802b70 {
struct Obj {
    char m_pad[1];
};
void* FUN_142802b70(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802b70

// @f4 0x142802b80
namespace f4m_142802b80 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DISTANT" entry.  src: STRING "DISTANT"
Descriptor* FUN_142802b80(Describer* describer, Descriptor* out)
{
    out->name = "DISTANT";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b80

// @f4 0x142802bb0
namespace f4m_142802bb0 {
// D3D_SHADER_MACRO-style entry: define name and value.
struct ShaderMacro_142802bb0 {
    const char* name;
    const char* value;
    ShaderMacro_142802bb0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802bb0 {
    ShaderMacro_142802bb0 entries[3];
};

extern const char DAT_14308c7c8[];  // "DISTANT"
extern const char DAT_14308c508[];  // "FOGGED"
extern const char DAT_142c4bb83[];  // ""

// src: RTTI owner, virtual function slot 17 (returns the shader's define table)
struct BSImagespaceShaderDistantBlurFogged {
    ShaderMacroTable_142802bb0 FUN_142802bb0();
};

ShaderMacroTable_142802bb0 BSImagespaceShaderDistantBlurFogged::FUN_142802bb0()
{
    ShaderMacroTable_142802bb0 defines = { {
        ShaderMacro_142802bb0(DAT_14308c7c8, DAT_142c4bb83),
        ShaderMacro_142802bb0(DAT_14308c508, DAT_142c4bb83),
        ShaderMacro_142802bb0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802bb0

// @f4 0x142802bf0
namespace f4m_142802bf0 {
struct Obj {
    char m_pad[1];
};
void* FUN_142802bf0(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802bf0

// @f4 0x142802c00
namespace f4m_142802c00 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE_DEPTH" entry.  src: STRING "DOWNSAMPLE_DEPTH"
Descriptor* FUN_142802c00(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE_DEPTH";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802c00

// @f4 0x142802c30
namespace f4m_142802c30 {
struct Obj {
    char m_pad[1];
};
void* FUN_142802c30(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802c30

// @f4 0x142802c40
namespace f4m_142802c40 {
struct Obj {
    char m_pad[1];
};
void* FUN_142802c40(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802c40

// @f4 0x142802c50
namespace f4m_142802c50 {
struct Obj {
    char m_pad[1];
};
void* FUN_142802c50(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802c50

// @f4 0x142802c60
namespace f4m_142802c60 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "LUT" entry.  src: STRING "LUT"
Descriptor* FUN_142802c60(Describer* describer, Descriptor* out)
{
    out->name = "LUT";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802c60

// @f4 0x142802c90
namespace f4m_142802c90 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "RESIZE" entry.  src: STRING "RESIZE"
Descriptor* FUN_142802c90(Describer* describer, Descriptor* out)
{
    out->name = "RESIZE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802c90

// @f4 0x142802cc0
namespace f4m_142802cc0 {
typedef void (*Callback)();
struct CallbackDescriptor142802cc0 { const void* first; const void* second; void* firstValue; void* secondValue; };
extern const char DAT_14308d6d8[];
extern const char DAT_142c4bb83[];

CallbackDescriptor142802cc0* FUN_142802cc0(void*, CallbackDescriptor142802cc0* out)
{
    out->first = DAT_14308d6d8;
    out->second = DAT_142c4bb83;
    out->firstValue = nullptr;
    out->secondValue = nullptr;
    return out;
}
}   // namespace f4m_142802cc0

// @f4 0x142802cf0
namespace f4m_142802cf0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "GREYSCALE" entry.  src: STRING "GREYSCALE"
Descriptor* FUN_142802cf0(Describer* describer, Descriptor* out)
{
    out->name = "GREYSCALE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802cf0

// @f4 0x142802d20
namespace f4m_142802d20 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_1430893f8[];
extern const char DAT_143089154[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802d20(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430893f8;
    fields[4] = DAT_143089154;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802d20

// @f4 0x142802d70
namespace f4m_142802d70 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_143089144[];
extern const char DAT_143089154[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802d70(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_143089144;
    fields[4] = DAT_143089154;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802d70

// @f4 0x142802dc0
namespace f4m_142802dc0 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];
extern const char DAT_143089154[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802dc0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = DAT_143089154;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802dc0

// @f4 0x142802e10
namespace f4m_142802e10 {
struct Table;
extern const Table DAT_142d01c28;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* FUN_142802e10(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE";
    out->table = &DAT_142d01c28;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802e10

// @f4 0x142802e40
namespace f4m_142802e40 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_142d01c28[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class BSImagespaceShaderHDRDownSample16LightAdapt {
public:
    ShaderDefines FUN_142802e40();
};
ShaderDefines BSImagespaceShaderHDRDownSample16LightAdapt::FUN_142802e40()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_142d01c28),
        ShaderMacro("DOWNADAPT", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802e40

// @f4 0x142802e90
namespace f4m_142802e90 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c28[];
extern const char DAT_14308db48[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802e90(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c28;
    fields[2] = DAT_14308db48;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802e90

// @f4 0x142802ed0
namespace f4m_142802ed0 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c28[];
extern const char DAT_14308db48[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802ed0(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c28;
    fields[2] = DAT_14308db48;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802ed0

// @f4 0x142802f10
namespace f4m_142802f10 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_142d01c28[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class ImageSpaceShader {
public:
    ShaderDefines FUN_142802f10();
};
ShaderDefines ImageSpaceShader::FUN_142802f10()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_142d01c28),
        ShaderMacro("LUMCLAMP", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802f10

// @f4 0x142802f60
namespace f4m_142802f60 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_14308ee08[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class BSImagespaceShaderHDRDownSample2LightAdaptCS {
public:
    ShaderDefines FUN_142802f60();
};
ShaderDefines BSImagespaceShaderHDRDownSample2LightAdaptCS::FUN_142802f60()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_14308ee08),
        ShaderMacro("DOWNADAPT", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802f60

// @f4 0x142802fb0
namespace f4m_142802fb0 {
struct Table;
extern const Table DAT_142d01c20;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* FUN_142802fb0(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE";
    out->table = &DAT_142d01c20;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802fb0

// @f4 0x142802fe0
namespace f4m_142802fe0 {
struct Table;
extern const Table DAT_142d01c20;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* FUN_142802fe0(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE";
    out->table = &DAT_142d01c20;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802fe0
