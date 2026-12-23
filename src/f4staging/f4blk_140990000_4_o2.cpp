// src/f4staging/f4blk_140990000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140994010
namespace f4m_140994010 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[13];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408db970(ShapeBound* a, BoundTarget* b);
bool FUN_1409946d0(ShapeBound* a, float* b);

bool FUN_140994010(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409946d0(&local, other->body);
    }
    return FUN_1408db970(self, other);
}
}   // namespace f4m_140994010

// @f4 0x140994130
namespace f4m_140994130 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[12];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dbce0(ShapeBound* a, BoundTarget* b);
bool FUN_140994910(ShapeBound* a, float* b);

bool FUN_140994130(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140994910(&local, other->body);
    }
    return FUN_1408dbce0(self, other);
}
}   // namespace f4m_140994130

// @f4 0x140994250
namespace f4m_140994250 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dc050(ShapeBound* a, BoundTarget* b);
bool FUN_140994a30(ShapeBound* a, float* b);

bool FUN_140994250(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140994a30(&local, other->body);
    }
    return FUN_1408dc050(self, other);
}
}   // namespace f4m_140994250

// @f4 0x140994370
namespace f4m_140994370 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dc3c0(ShapeBound* a, BoundTarget* b);
bool FUN_140994b50(ShapeBound* a, float* b);

bool FUN_140994370(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140994b50(&local, other->body);
    }
    return FUN_1408dc3c0(self, other);
}
}   // namespace f4m_140994370

// @f4 0x140994490
namespace f4m_140994490 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[7];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dc730(ShapeBound* a, BoundTarget* b);
bool FUN_1408ddbd0(ShapeBound* a, float* b);

bool FUN_140994490(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408ddbd0(&local, other->body);
    }
    return FUN_1408dc730(self, other);
}
}   // namespace f4m_140994490

// @f4 0x1409945b0
namespace f4m_1409945b0 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float head[3];
    float body[24];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dcaa0(ShapeBound* a, BoundTarget* b);
bool FUN_1408ddf40(ShapeBound* a, float* b);

bool FUN_1409945b0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408ddf40(&local, other->body);
    }
    return FUN_1408dcaa0(self, other);
}
}   // namespace f4m_1409945b0

// @f4 0x1409946d0
namespace f4m_1409946d0 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dce10(ShapeBound* a, BoundTarget* b);
bool FUN_1408de2b0(ShapeBound* a, float* b);

bool FUN_1409946d0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408de2b0(&local, other->body);
    }
    return FUN_1408dce10(self, other);
}
}   // namespace f4m_1409946d0

// @f4 0x1409947f0
namespace f4m_1409947f0 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[10];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dd180(ShapeBound* a, BoundTarget* b);
bool FUN_1408de620(ShapeBound* a, float* b);

bool FUN_1409947f0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408de620(&local, other->body);
    }
    return FUN_1408dd180(self, other);
}
}   // namespace f4m_1409947f0

// @f4 0x140994910
namespace f4m_140994910 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dd4f0(ShapeBound* a, BoundTarget* b);
bool FUN_1408de990(ShapeBound* a, float* b);

bool FUN_140994910(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408de990(&local, other->body);
    }
    return FUN_1408dd4f0(self, other);
}
}   // namespace f4m_140994910

// @f4 0x140994a30
namespace f4m_140994a30 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[4];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408dd860(ShapeBound* a, BoundTarget* b);
bool FUN_1408ded00(ShapeBound* a, float* b);

bool FUN_140994a30(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408ded00(&local, other->body);
    }
    return FUN_1408dd860(self, other);
}
}   // namespace f4m_140994a30

// @f4 0x140994b50
namespace f4m_140994b50 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[5];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14098d9b0(ShapeBound* a, BoundTarget* b);
bool FUN_14098a2d0(ShapeBound* a, float* b);

bool FUN_140994b50(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14098a2d0(&local, other->body);
    }
    return FUN_14098d9b0(self, other);
}
}   // namespace f4m_140994b50

// @f4 0x140994c70
namespace f4m_140994c70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ddbd0();

void FUN_140994c70(void)
{
    FUN_1408ddbd0();
    return;
}
}   // namespace f4m_140994c70

// @f4 0x140994c80
namespace f4m_140994c80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ddf40();

void FUN_140994c80(void)
{
    FUN_1408ddf40();
    return;
}
}   // namespace f4m_140994c80

// @f4 0x140994c90
namespace f4m_140994c90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408de2b0();

void FUN_140994c90(void)
{
    FUN_1408de2b0();
    return;
}
}   // namespace f4m_140994c90

// @f4 0x140994ca0
namespace f4m_140994ca0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408de620();

void FUN_140994ca0(void)
{
    FUN_1408de620();
    return;
}
}   // namespace f4m_140994ca0

// @f4 0x140994cb0
namespace f4m_140994cb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408de990();

void FUN_140994cb0(void)
{
    FUN_1408de990();
    return;
}
}   // namespace f4m_140994cb0

// @f4 0x140994cc0
namespace f4m_140994cc0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ded00();

void FUN_140994cc0(void)
{
    FUN_1408ded00();
    return;
}
}   // namespace f4m_140994cc0

// @f4 0x140994cd0
namespace f4m_140994cd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098a2d0();

void FUN_140994cd0(void)
{
    FUN_14098a2d0();
    return;
}
}   // namespace f4m_140994cd0

// @f4 0x140994ce0
namespace f4m_140994ce0 {
extern "C" uint8_t DAT_145a5d000;

struct _140994ce0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140994ce0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    _140994ce0_Vec3 pos;
};

struct _140994ce0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _140994ce0_Vec3 pos;
};

struct _140994ce0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140994ce0_InnerA inner;
};

struct _140994ce0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140994ce0_InnerB inner;
};

struct _140994ce0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    _140994ce0_Vec3 pos;
};

extern "C" uint64_t FUN_1409957f0(_140994ce0_Query* q, const _140994ce0_InnerB* bInner);
extern "C" uint64_t FUN_1408df1c0(const _140994ce0_ShapeA* a, const _140994ce0_ShapeB* b);

inline bool IsPairFlagSet_140994ce0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140994ce0(const _140994ce0_ShapeA* a, const _140994ce0_ShapeB* b) {
    if (IsPairFlagSet_140994ce0(a->flags) && IsPairFlagSet_140994ce0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140994ce0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140994ce0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409957f0(&q, &b->inner);
    }
    return FUN_1408df1c0(a, b);
}
}   // namespace f4m_140994ce0

// @f4 0x140994de0
namespace f4m_140994de0 {
extern uint8_t DAT_145a5d000;

struct Point
{
    float x, y, z;

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }
};

struct ShapeHeader
{
    uint16_t shapeType;
    uint8_t collisionGroup;
    int8_t flags;

    ShapeHeader() : shapeType(0), collisionGroup(DAT_145a5d000), flags(0) {}

    bool HasFastDistance() const
    {
        return (static_cast<uint32_t>(flags) >> 1) & 1;
    }
};

struct CylinderGeometry
{
    float radius;
    float halfHeight;
    float basis[3][3];
    Point center;
};

struct CylinderShape
{
    ShapeHeader header;
    CylinderGeometry geometry;
};

struct BoxGeometry
{
    Point extents;
    float basis[3][3];
    Point center;

    BoxGeometry(const BoxGeometry& box, const CylinderGeometry& origin)
    {
        Point relativeCenter = box.center - origin.center;
        memcpy(&extents.x, &box.extents.x, sizeof(float));
        memcpy(&extents.y, &box.extents.y, sizeof(float));
        extents.z = box.extents.z;
        basis[0][0] = box.basis[0][0];
        basis[0][1] = box.basis[0][1];
        basis[0][2] = box.basis[0][2];
        basis[1][0] = box.basis[1][0];
        basis[1][1] = box.basis[1][1];
        basis[1][2] = box.basis[1][2];
        basis[2][0] = box.basis[2][0];
        basis[2][1] = box.basis[2][1];
        basis[2][2] = box.basis[2][2];
        center = relativeCenter;
    }
};

struct BoxShape
{
    ShapeHeader header;
    BoxGeometry geometry;

    BoxShape(const BoxGeometry& box, const CylinderGeometry& origin) : geometry(box, origin) {}
};

float FUN_1408df530(const BoxShape& left, const CylinderShape& right);
float FUN_1409953f0(const BoxShape& relativeLeft, const CylinderGeometry& right);

float FUN_140994de0(const BoxShape& left, const CylinderShape& right)
{
    if (left.header.HasFastDistance() && right.header.HasFastDistance())
    {
        const CylinderGeometry& rightGeometry = right.geometry;
        BoxShape relativeLeft(left.geometry, rightGeometry);
        return FUN_1409953f0(relativeLeft, rightGeometry);
    }
    return FUN_1408df530(left, right);
}
}   // namespace f4m_140994de0

// @f4 0x140994ee0
namespace f4m_140994ee0 {
extern "C" uint8_t DAT_145a5d000;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5d000) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[10];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408df8a0(ShapeBound* a, BoundTarget* b);
bool FUN_1409954f0(ShapeBound* a, float* b);

bool FUN_140994ee0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409954f0(&local, other->body);
    }
    return FUN_1408df8a0(self, other);
}
}   // namespace f4m_140994ee0

// @f4 0x140994ff0
namespace f4m_140994ff0 {
extern "C" uint8_t DAT_145a5d000;

struct _140994ff0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140994ff0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    _140994ff0_Vec3 pos;
};

struct _140994ff0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _140994ff0_Vec3 pos;
};

struct _140994ff0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140994ff0_InnerA inner;
};

struct _140994ff0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140994ff0_InnerB inner;
};

struct _140994ff0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    _140994ff0_Vec3 pos;
};

extern "C" uint64_t FUN_1409955f0(_140994ff0_Query* q, const _140994ff0_InnerB* bInner);
extern "C" uint64_t FUN_1408dfc10(const _140994ff0_ShapeA* a, const _140994ff0_ShapeB* b);

inline bool IsPairFlagSet_140994ff0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140994ff0(const _140994ff0_ShapeA* a, const _140994ff0_ShapeB* b) {
    if (IsPairFlagSet_140994ff0(a->flags) && IsPairFlagSet_140994ff0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140994ff0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140994ff0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409955f0(&q, &b->inner);
    }
    return FUN_1408dfc10(a, b);
}
}   // namespace f4m_140994ff0
