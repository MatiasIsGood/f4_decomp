// src/f4staging/f4blk_142800000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142803010
namespace f4m_142803010 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_14308e280[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803010(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308e280;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803010

// @f4 0x142803050
namespace f4m_142803050 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_14308db48[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803050(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308db48;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803050

// @f4 0x142803090
namespace f4m_142803090 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_14308df80[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803090(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308df80;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803090

// @f4 0x1428030d0
namespace f4m_1428030d0 {
struct ShaderMacro_1428030d0 {
    const char* name;
    const char* value;
    ShaderMacro_1428030d0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428030d0 {
    ShaderMacro_1428030d0 entries[4];
};

extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];
extern const char DAT_14308dca8[];

struct BSImagespaceShaderHDRDownSample4RGB2Lum {
    ShaderMacroTable_1428030d0 FUN_1428030d0();
};

ShaderMacroTable_1428030d0 BSImagespaceShaderHDRDownSample4RGB2Lum::FUN_1428030d0()
{
    ShaderMacroTable_1428030d0 defines = { {
        ShaderMacro_1428030d0(DAT_14308d9c8, DAT_142d01c20),
        ShaderMacro_1428030d0(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro_1428030d0(DAT_14308dca8, DAT_142c4bb83),
        ShaderMacro_1428030d0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428030d0

// @f4 0x142803120
namespace f4m_142803120 {
// src: PC_PDB_2019 0x142803120
// BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros (BSShader/ImageSpaceManager.cpp):
// fills the compute shader's preprocessor macros and ends the list with an empty entry.

namespace BSGraphics
{
    // src: PC_PDB_2019 (BSGraphics::ShaderMacro)
    struct ShaderMacro
    {
        const char* Name;          // 00
        const char* Definition;    // 08
    };
}

// src: PC_PDB_2019 (BSImagespaceShaderHDRDownSample64RGB2LumCS, reduced)
class BSImagespaceShaderHDRDownSample64RGB2LumCS
{
public:
    virtual BSGraphics::ShaderMacro* GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros);
};

BSGraphics::ShaderMacro* BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros)
{
    int i = 0;
    apMacros[i].Name = "DOWNSAMPLE";
    apMacros[i++].Definition = "64";
    apMacros[i].Name = "LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = "RGB2LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = 0;
    apMacros[i].Definition = 0;
    return apMacros;
}
}   // namespace f4m_142803120

// @f4 0x142803170
namespace f4m_142803170 {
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

// Describes the "BLEND" entry.  src: STRING "BLEND"
Descriptor* FUN_142803170(Describer* describer, Descriptor* out)
{
    out->name = "BLEND";
    out->table = &DAT_142d01c20;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803170

// @f4 0x1428031a0
namespace f4m_1428031a0 {
extern const char DAT_14308e588[];
extern const char DAT_142d01c20[];
extern const char DAT_14308e700[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428031a0(const void*, const char** fields) {
    fields[0] = DAT_14308e588;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308e700;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428031a0

// @f4 0x1428031e0
namespace f4m_1428031e0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1428031e0(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428031e0

// @f4 0x1428031f0
namespace f4m_1428031f0 {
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

// Describes the "BLURX" entry.  src: STRING "BLURX"
Descriptor* FUN_1428031f0(Describer* describer, Descriptor* out)
{
    out->name = "BLURX";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428031f0

// @f4 0x142803220
namespace f4m_142803220 {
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

// Describes the "BLURY" entry.  src: STRING "BLURY"
Descriptor* FUN_142803220(Describer* describer, Descriptor* out)
{
    out->name = "BLURY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803220

// @f4 0x142803250
namespace f4m_142803250 {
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

// Describes the "CLEAR" entry.  src: STRING "CLEAR"
Descriptor* FUN_142803250(Describer* describer, Descriptor* out)
{
    out->name = "CLEAR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803250

// @f4 0x142803280
namespace f4m_142803280 {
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

// Describes the "COPY" entry.  src: STRING "COPY"
Descriptor* FUN_142803280(Describer* describer, Descriptor* out)
{
    out->name = "COPY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803280

// @f4 0x1428032b0
namespace f4m_1428032b0 {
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

// Describes the "DROPSHADOW" entry.  src: STRING "DROPSHADOW"
Descriptor* FUN_1428032b0(Describer* describer, Descriptor* out)
{
    out->name = "DROPSHADOW";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428032b0

// @f4 0x1428032e0
namespace f4m_1428032e0 {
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

// Describes the "MARKERS" entry.  src: STRING "MARKERS"
Descriptor* FUN_1428032e0(Describer* describer, Descriptor* out)
{
    out->name = "MARKERS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428032e0

// @f4 0x142803310
namespace f4m_142803310 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803310(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803310

// @f4 0x142803320
namespace f4m_142803320 {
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

// Describes the "SINGLE_CHANNEL" entry.  src: STRING "SINGLE_CHANNEL"
Descriptor* FUN_142803320(Describer* describer, Descriptor* out)
{
    out->name = "SINGLE_CHANNEL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803320

// @f4 0x142803350
namespace f4m_142803350 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803350(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803350

// @f4 0x142803360
namespace f4m_142803360 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803360(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803360

// @f4 0x142803370
namespace f4m_142803370 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803370(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803370

// @f4 0x142803380
namespace f4m_142803380 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803380(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803380

// @f4 0x142803390
namespace f4m_142803390 {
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

// Describes the "NORMALMAP" entry.  src: STRING "NORMALMAP"
Descriptor* FUN_142803390(Describer* describer, Descriptor* out)
{
    out->name = "NORMALMAP";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803390

// @f4 0x1428033c0
namespace f4m_1428033c0 {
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

// Describes the "SCROLL_AND_BLEND" entry.  src: STRING "SCROLL_AND_BLEND"
Descriptor* FUN_1428033c0(Describer* describer, Descriptor* out)
{
    out->name = "SCROLL_AND_BLEND";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428033c0

// @f4 0x1428033f0
namespace f4m_1428033f0 {
struct Table;
extern const Table DAT_143087a08;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_1428033f0(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087a08;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428033f0

// @f4 0x142803420
namespace f4m_142803420 {
struct Table;
extern const Table DAT_143087b78;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142803420(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087b78;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803420

// @f4 0x142803450
namespace f4m_142803450 {
struct Table;
extern const Table DAT_143087ce8;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142803450(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087ce8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803450

// @f4 0x142803480
namespace f4m_142803480 {
struct Table;
extern const Table DAT_143087460;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142803480(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087460;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803480

// @f4 0x1428034b0
namespace f4m_1428034b0 {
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
Descriptor* FUN_1428034b0(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_1430875c8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428034b0

// @f4 0x1428034e0
namespace f4m_1428034e0 {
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
Descriptor* FUN_1428034e0(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087728;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428034e0

// @f4 0x142803510
namespace f4m_142803510 {
struct Table;
extern const Table DAT_143087888;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142803510(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087888;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803510

// @f4 0x142803540
namespace f4m_142803540 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803540(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803540

// @f4 0x142803550
namespace f4m_142803550 {
struct Table;
extern const Table DAT_14308ee08;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* FUN_142803550(Describer* describer, Descriptor* out)
{
    out->name = "NUM_STEPS";
    out->table = &DAT_14308ee08;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803550

// @f4 0x142803580
namespace f4m_142803580 {
struct Table;
extern const Table DAT_14308f994;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* FUN_142803580(Describer* describer, Descriptor* out)
{
    out->name = "NUM_STEPS";
    out->table = &DAT_14308f994;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803580

// @f4 0x1428035b0
namespace f4m_1428035b0 {
struct Table;
extern const Table DAT_14308f834;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* FUN_1428035b0(Describer* describer, Descriptor* out)
{
    out->name = "NUM_STEPS";
    out->table = &DAT_14308f834;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428035b0

// @f4 0x1428035e0
namespace f4m_1428035e0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1428035e0(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428035e0

// @f4 0x1428035f0
namespace f4m_1428035f0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1428035f0(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428035f0

// @f4 0x142803600
namespace f4m_142803600 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803600(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803600

// @f4 0x142803610
namespace f4m_142803610 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803610(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803610

// @f4 0x142803620
namespace f4m_142803620 {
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

// Describes the "AXIS_H" entry.  src: STRING "AXIS_H"
Descriptor* FUN_142803620(Describer* describer, Descriptor* out)
{
    out->name = "AXIS_H";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803620

// @f4 0x142803650
namespace f4m_142803650 {
extern const char DAT_143092fc4[];
extern const char DAT_142c4bb83[];
extern const char DAT_143093918[];
extern const char DAT_143093914[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803650(const void*, const char** fields) {
    fields[0] = DAT_143092fc4;
    fields[1] = DAT_142c4bb83;
    fields[2] = DAT_143093918;
    fields[3] = DAT_143093914;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803650

// @f4 0x142803690
namespace f4m_142803690 {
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

// Describes the "AXIS_V" entry.  src: STRING "AXIS_V"
Descriptor* FUN_142803690(Describer* describer, Descriptor* out)
{
    out->name = "AXIS_V";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803690

// @f4 0x1428036c0
namespace f4m_1428036c0 {
extern const char DAT_143093114[];
extern const char DAT_142c4bb83[];
extern const char DAT_143093918[];
extern const char DAT_143093a78[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428036c0(const void*, const char** fields) {
    fields[0] = DAT_143093114;
    fields[1] = DAT_142c4bb83;
    fields[2] = DAT_143093918;
    fields[3] = DAT_143093a78;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428036c0

// @f4 0x142803700
namespace f4m_142803700 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803700(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803700

// @f4 0x142803710
namespace f4m_142803710 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803710(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803710

// @f4 0x142803720
namespace f4m_142803720 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803720(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803720

// @f4 0x142803730
namespace f4m_142803730 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803730(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803730

// @f4 0x142803740
namespace f4m_142803740 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803740(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803740

// @f4 0x142803750
namespace f4m_142803750 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803750(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803750

// @f4 0x142803760
namespace f4m_142803760 {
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

// Describes the "MOTION_VECTORS" entry.  src: STRING "MOTION_VECTORS"
Descriptor* FUN_142803760(Describer* describer, Descriptor* out)
{
    out->name = "MOTION_VECTORS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803760

// @f4 0x142803790
namespace f4m_142803790 {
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

// Describes the "MOTION_VECTORS" entry.  src: STRING "MOTION_VECTORS"
Descriptor* FUN_142803790(Describer* describer, Descriptor* out)
{
    out->name = "MOTION_VECTORS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803790

// @f4 0x1428037c0
namespace f4m_1428037c0 {
struct ShaderMacro_1428037c0 {
    const char* name;
    const char* value;
    ShaderMacro_1428037c0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428037c0 {
    ShaderMacro_1428037c0 entries[3];
};

extern const char DAT_143092e58[];   // "MOTION_VECTORS"
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142e0aebc[];   // "EDITOR"

struct BSImagespaceShaderSAORawAOEditor {
    ShaderMacroTable_1428037c0 FUN_1428037c0();
};

ShaderMacroTable_1428037c0 BSImagespaceShaderSAORawAOEditor::FUN_1428037c0()
{
    ShaderMacroTable_1428037c0 defines = { {
        ShaderMacro_1428037c0(DAT_143092e58, DAT_142c4bb83),
        ShaderMacro_1428037c0(DAT_142e0aebc, DAT_142c4bb83),
        ShaderMacro_1428037c0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428037c0

// @f4 0x142803800
namespace f4m_142803800 {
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

// Describes the "HORIZONTAL" entry.  src: STRING "HORIZONTAL"
Descriptor* FUN_142803800(Describer* describer, Descriptor* out)
{
    out->name = "HORIZONTAL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803800

// @f4 0x142803830
namespace f4m_142803830 {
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

// Describes the "VERTICAL" entry.  src: STRING "VERTICAL"
Descriptor* FUN_142803830(Describer* describer, Descriptor* out)
{
    out->name = "VERTICAL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803830

// @f4 0x142803860
namespace f4m_142803860 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803860(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803860

// @f4 0x142803870
namespace f4m_142803870 {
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

// Describes the "POWERARMOR_PIPBOY" entry.  src: STRING "POWERARMOR_PIPBOY"
Descriptor* FUN_142803870(Describer* describer, Descriptor* out)
{
    out->name = "POWERARMOR_PIPBOY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803870

// @f4 0x1428038a0
namespace f4m_1428038a0 {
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

// Describes the "MASK" entry.  src: STRING "MASK"
Descriptor* FUN_1428038a0(Describer* describer, Descriptor* out)
{
    out->name = "MASK";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428038a0

// @f4 0x1428038d0
namespace f4m_1428038d0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1428038d0(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428038d0

// @f4 0x1428038e0
namespace f4m_1428038e0 {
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

// Describes the "APPLICATION" entry.  src: STRING "APPLICATION"
Descriptor* FUN_1428038e0(Describer* describer, Descriptor* out)
{
    out->name = "APPLICATION";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428038e0

// @f4 0x142803910
namespace f4m_142803910 {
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
Descriptor* FUN_142803910(Describer* describer, Descriptor* out)
{
    out->name = "COMPOSITE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803910

// @f4 0x142803940
namespace f4m_142803940 {
struct ShaderVariant
{
    const char* name;
    const char* options;
    const void* vertexShader;
    const void* pixelShader;
};

struct Shader;

ShaderVariant* FUN_142803940(const Shader*, ShaderVariant* variant)
{
    variant->name = "VLS_SCATTER_ACCUM";
    variant->options = "";
    variant->vertexShader = 0;
    variant->pixelShader = 0;
    return variant;
}
}   // namespace f4m_142803940

// @f4 0x142803970
namespace f4m_142803970 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803970(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803970

// @f4 0x142803980
namespace f4m_142803980 {
struct ShaderDefines_142803980 {
    const char* defineName;
    const char* defineValue;
    const char* terminatorName;
    const char* terminatorValue;
};

extern const char DAT_142c4bb83[];
extern const char DAT_143091680[];

struct BSImagespaceShaderVLSSliceInterp {
    ShaderDefines_142803980 FUN_142803980();
};

ShaderDefines_142803980 BSImagespaceShaderVLSSliceInterp::FUN_142803980()
{
    ShaderDefines_142803980 defines = {
        DAT_143091680, DAT_142c4bb83, 0, 0
    };
    return defines;
}
}   // namespace f4m_142803980

// @f4 0x1428039b0
namespace f4m_1428039b0 {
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

// Describes the "VLS_SLICE_SCATTER_INTERP" entry.  src: STRING "VLS_SLICE_SCATTER_INTERP"
Descriptor* FUN_1428039b0(Describer* describer, Descriptor* out)
{
    out->name = "VLS_SLICE_SCATTER_INTERP";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428039b0

// @f4 0x1428039e0
namespace f4m_1428039e0 {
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

// Describes the "VLS_SLICE_SCATTER_RAY" entry.  src: STRING "VLS_SLICE_SCATTER_RAY"
Descriptor* FUN_1428039e0(Describer* describer, Descriptor* out)
{
    out->name = "VLS_SLICE_SCATTER_RAY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428039e0

// @f4 0x142803a10
namespace f4m_142803a10 {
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

// Describes the "SLICE_STENCIL" entry.  src: STRING "SLICE_STENCIL"
Descriptor* FUN_142803a10(Describer* describer, Descriptor* out)
{
    out->name = "SLICE_STENCIL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803a10

// @f4 0x142803a40
namespace f4m_142803a40 {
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

// Describes the "VLS_LIGHT" entry.  src: STRING "VLS_LIGHT"
Descriptor* FUN_142803a40(Describer* describer, Descriptor* out)
{
    out->name = "VLS_LIGHT";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803a40

// @f4 0x142803a70
namespace f4m_142803a70 {
struct Obj {
    char m_pad[1];
};
void* FUN_142803a70(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803a70

// @f4 0x142803a80
namespace f4m_142803a80 {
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

// Describes the "VATS_DEBUG_COLOR" entry.  src: STRING "VATS_DEBUG_COLOR"
Descriptor* FUN_142803a80(Describer* describer, Descriptor* out)
{
    out->name = "VATS_DEBUG_COLOR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803a80

// @f4 0x142803ab0
namespace f4m_142803ab0 {
struct ShaderTechnique
{
    const char* name;
    const char* defines;
    const char* vertexEntry;
    const char* pixelEntry;
};

struct BSImagespaceShaderWaterBlendHeightmaps
{
    ShaderTechnique FUN_142803ab0() const;
};

ShaderTechnique BSImagespaceShaderWaterBlendHeightmaps::FUN_142803ab0() const
{
    ShaderTechnique technique = { "BLEND_HEIGHTMAPS", "", 0, 0 };
    return technique;
}
}   // namespace f4m_142803ab0

// @f4 0x142803ae0
namespace f4m_142803ae0 {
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

// Describes the "CLEAR_SIMULATION" entry.  src: STRING "CLEAR_SIMULATION"
Descriptor* FUN_142803ae0(Describer* describer, Descriptor* out)
{
    out->name = "CLEAR_SIMULATION";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803ae0

// @f4 0x142803b10
namespace f4m_142803b10 {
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

// Describes the "NORMALS" entry.  src: STRING "NORMALS"
Descriptor* FUN_142803b10(Describer* describer, Descriptor* out)
{
    out->name = "NORMALS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803b10

// @f4 0x142803b40
namespace f4m_142803b40 {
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

// Describes the "RIPPLE_MAKER_RAIN" entry.  src: STRING "RIPPLE_MAKER_RAIN"
Descriptor* FUN_142803b40(Describer* describer, Descriptor* out)
{
    out->name = "RIPPLE_MAKER_RAIN";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803b40

// @f4 0x142803b70
namespace f4m_142803b70 {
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

// Describes the "TEXCOORD_OFFSET" entry.  src: STRING "TEXCOORD_OFFSET"
Descriptor* FUN_142803b70(Describer* describer, Descriptor* out)
{
    out->name = "TEXCOORD_OFFSET";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803b70

// @f4 0x142803ba0
namespace f4m_142803ba0 {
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

// Describes the "RIPPLE_MAKER_WADING" entry.  src: STRING "RIPPLE_MAKER_WADING"
Descriptor* FUN_142803ba0(Describer* describer, Descriptor* out)
{
    out->name = "RIPPLE_MAKER_WADING";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803ba0

// @f4 0x142803bd0
namespace f4m_142803bd0 {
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

// Describes the "HEIGHTMAP_RAIN" entry.  src: STRING "HEIGHTMAP_RAIN"
Descriptor* FUN_142803bd0(Describer* describer, Descriptor* out)
{
    out->name = "HEIGHTMAP_RAIN";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803bd0

// @f4 0x142803c00
namespace f4m_142803c00 {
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

// Describes the "HEIGHTMAP_SMOOTH" entry.  src: STRING "HEIGHTMAP_SMOOTH"
Descriptor* FUN_142803c00(Describer* describer, Descriptor* out)
{
    out->name = "HEIGHTMAP_SMOOTH";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803c00

// @f4 0x142803c30
namespace f4m_142803c30 {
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

// Describes the "HEIGHTMAP_WADING" entry.  src: STRING "HEIGHTMAP_WADING"
Descriptor* FUN_142803c30(Describer* describer, Descriptor* out)
{
    out->name = "HEIGHTMAP_WADING";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803c30

// @f4 0x142803c60
namespace f4m_142803c60 {
struct Object_142803c60 {
    char pad00[0x130];
    char inlineData[0x70];  // 130
    void* data;             // 1A0
};

// The data pointer at +0x1a0, or the inline storage at +0x130 when it is null.
void* FUN_142803c60(Object_142803c60* object)
{
    void* data = object->data;
    if (!data) {
        data = object->inlineData;
    }
    return data;
}
}   // namespace f4m_142803c60

// @f4 0x142803c80
namespace f4m_142803c80 {
// The lookup result.  src: reasoned name
struct LookupResult {
    void* source;   // +0x00
    void* value;    // +0x08
};

// The per-thread context objects, at TLS offsets 0xB18 and 0xB20.  src: reasoned name
extern "C" __declspec(thread) void* DAT_146a8cb18;
extern "C" __declspec(thread) void* DAT_146a8cb20;

// The context's virtual table; slot 0x70 builds a value.  src: reasoned name
struct ContextVtable {
    void* unknown00[0x0E];
    void (*build)(void* self, void* source, uint32_t first, uint32_t second,
                  uint32_t reserved, void** out);  // +0x70
};

// The value the context writes; the first word is what the caller keeps.
// src: reasoned name
struct ValueSlot {
    void* value;   // +0x00
    void* unused;  // +0x08
};

struct Context {
    ContextVtable* vtable;  // +0x00
};

// Initialises the request's base part.  src: reasoned name
extern "C" void FUN_141d1ebb0(void* self);

// Looks the request up in the thread's context.  src: reasoned name
extern "C" LookupResult* FUN_141d09a70(void* context, void* key, uint32_t flags);

// Resolves the request and fills in the value the context builds for it.
// src: reasoned name
LookupResult* FUN_142803c80(void* self, void* key, uint32_t flags)
{
    FUN_141d1ebb0(self);

    LookupResult* result = FUN_141d09a70(DAT_146a8cb20, key, flags);

    if (result->source != NULL)
    {
        Context* context = static_cast<Context*>(DAT_146a8cb18);
        ValueSlot slot;
        context->vtable->build(context, result->source, 0, 4, 0, &slot.value);
        result->value = slot.value;
    }

    return result;
}
}   // namespace f4m_142803c80

// @f4 0x142803d20
namespace f4m_142803d20 {
struct Result1;
struct Localm18;
class Type_146a8cb18;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

extern __declspec(thread) unsigned __int64 DAT_146a8cb20;
extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
void FUN_141d1ebb0();
Result1* FUN_141d099e0(unsigned __int64, unsigned __int64, unsigned int);

Result1* FUN_142803d20(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	FUN_141d1ebb0();
	Result1* r1 = FUN_141d099e0(DAT_146a8cb20, auiArg1, (unsigned int)auiArg2);
	unsigned __int64 v0 = r1->u0;
	if (v0)
	{
	DAT_146a8cb18->V14(v0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace f4m_142803d20

// @f4 0x142803e60
namespace f4m_142803e60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_142803e60(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142803e60

// @f4 0x142803e70
namespace f4m_142803e70 {
class BSImagespaceShaderVatsTargetDebug;

void FUN_142803e70(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142803e70

// @f4 0x142803e80
namespace f4m_142803e80 {
class BSImagespaceShaderAlphaBlend;

void FUN_142803e80(BSImagespaceShaderAlphaBlend*)
{
}
}   // namespace f4m_142803e80

// @f4 0x142803e90
namespace f4m_142803e90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern unsigned DAT_1467347b4;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb18;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb20;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* DAT_1461ddc68;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
struct BSImagespaceShaderMap
{
    void PostRender();
};

// src: PC_PDB_2019 0x142803e90
void BSImagespaceShaderMap::PostRender()
{
    BSGraphicsRendererShadowState* shadowState;
    if (DAT_146a8cb20 != nullptr)
        shadowState = &((BSGraphicsRenderer*)DAT_146a8cb20)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)DAT_1461ddc68)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace f4m_142803e90

// @f4 0x142803ee0
namespace f4m_142803ee0 {
extern unsigned DAT_1467347b4;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb18;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb20;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* DAT_1461ddc68;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
void FUN_142803ee0(void* thisPtr)
{
    BSGraphicsRendererShadowState* shadowState;
    if (DAT_146a8cb20 != nullptr)
        shadowState = &((BSGraphicsRenderer*)DAT_146a8cb20)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)DAT_1461ddc68)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace f4m_142803ee0

// @f4 0x142803f30
namespace f4m_142803f30 {
struct ShaderSamplerState_142803f30 {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext_142803f30 {
    char unknown[0x1b70];
    ShaderSamplerState_142803f30 samplerState;
};

extern __declspec(thread) ShaderRenderContext_142803f30* DAT_146a8cb20;
extern ShaderRenderContext_142803f30* DAT_1461ddc68;

struct BSImagespaceShaderNoiseScrollAndBlend {
    void FUN_142803f30();
};

void BSImagespaceShaderNoiseScrollAndBlend::FUN_142803f30()
{
    ShaderRenderContext_142803f30* local = DAT_146a8cb20;
    ShaderSamplerState_142803f30& state = local ? local->samplerState : DAT_1461ddc68->samplerState;
    state.SetSamplerMode(1);
}
}   // namespace f4m_142803f30

// @f4 0x142803f80
namespace f4m_142803f80 {
class BSImagespaceShaderVatsTargetDebug;

void FUN_142803f80(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142803f80

// @f4 0x142803f90
namespace f4m_142803f90 {
class BSImagespaceShaderAlphaBlend;

void FUN_142803f90(BSImagespaceShaderAlphaBlend*)
{
}
}   // namespace f4m_142803f90

// @f4 0x142803fa0
namespace f4m_142803fa0 {
extern "C" void FUN_1428cdac0(void* rcx, uint32_t edx);

void FUN_142803fa0(void* rcx) {
    void* ptr_160 = *(void**)((uint8_t*)rcx + 0x160);
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    FUN_1428cdac0(ptr_8, edx);
}
}   // namespace f4m_142803fa0

// @f4 0x142803fc0
namespace f4m_142803fc0 {
extern "C" void FUN_1428cdac0(void* rcx, uint32_t edx);

void FUN_142803fc0(void* rcx) {
    void* ptr_160 = *(void**)((uint8_t*)rcx + 0x160);
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    FUN_1428cdac0(ptr_8, edx);
}
}   // namespace f4m_142803fc0

// @f4 0x142803fe0
namespace f4m_142803fe0 {
struct ShaderSamplerState_142803fe0 {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext_142803fe0 {
    char unknown[0x1b70];
    ShaderSamplerState_142803fe0 samplerState;
};

extern __declspec(thread) ShaderRenderContext_142803fe0* DAT_146a8cb20;
extern ShaderRenderContext_142803fe0* DAT_1461ddc68;

struct BSImagespaceShaderMap {
    void FUN_142803fe0();
};

void BSImagespaceShaderMap::FUN_142803fe0()
{
    ShaderRenderContext_142803fe0* local = DAT_146a8cb20;
    ShaderSamplerState_142803fe0& state = local ? local->samplerState : DAT_1461ddc68->samplerState;
    state.SetSamplerMode(2);
}
}   // namespace f4m_142803fe0
